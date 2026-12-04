#include "pbt/transport/TcpSender.hpp"
#include "pbt/payload/PayloadSource.hpp"
#include "pbt/serialization/Serializer.hpp"
#include "pbt/compression/Compressor.hpp"
#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <format>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/uio.h>
#include <sys/socket.h>
#include <unistd.h>

namespace pbt {

TcpSender::TcpSender(const BenchmarkConfig& cfg,
                     std::unique_ptr<PayloadSource> src,
                     std::unique_ptr<Serializer>    ser,
                     std::unique_ptr<Compressor>    cmp,
                     NtpInfo ntp_info)
    : Sender(cfg, std::move(src), std::move(ser), std::move(cmp), ntp_info) {}

TcpSender::~TcpSender() {
    if (fd_ >= 0) { ::close(fd_); fd_ = -1; }
}

std::expected<void, Error> TcpSender::connect() {
    addrinfo hints{}, *res;
    hints.ai_family   = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    auto port_str = std::to_string(config_.port);
    int rc = getaddrinfo(config_.host.c_str(), port_str.c_str(), &hints, &res);
    if (rc != 0)
        return std::unexpected(Error{std::format("getaddrinfo: {}", gai_strerror(rc))});
    fd_ = ::socket(res->ai_family, res->ai_socktype, 0);
    if (fd_ < 0) {
        freeaddrinfo(res);
        return std::unexpected(Error{std::format("socket: {}", strerror(errno))});
    }
    rc = ::connect(fd_, res->ai_addr, res->ai_addrlen);
    freeaddrinfo(res);
    if (rc != 0)
        return std::unexpected(Error{std::format("connect: {}", strerror(errno))});
    // Disable Nagle: otherwise small messages wait for delayed ACKs (tens of ms of fake latency)
    int one = 1;
    if (::setsockopt(fd_, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one)) != 0)
        return std::unexpected(Error{std::format("TCP_NODELAY: {}", strerror(errno))});
    return {};
}

std::expected<void, Error> TcpSender::disconnect() {
    if (fd_ >= 0) { ::close(fd_); fd_ = -1; }
    return {};
}

// Length prefix + body in one gather write (one segment, no copy).
std::expected<void, Error> TcpSender::do_send(std::span<const uint8_t> wire) {
    uint32_t len_ne = htonl(static_cast<uint32_t>(wire.size()));
    iovec iov[2]{{&len_ne, sizeof(len_ne)},
                 {const_cast<uint8_t*>(wire.data()), wire.size()}};
    msghdr msg{};
    msg.msg_iov    = iov;
    msg.msg_iovlen = 2;
    while (msg.msg_iovlen > 0) {
        ssize_t n = ::sendmsg(fd_, &msg, MSG_NOSIGNAL);
        if (n < 0) {
            if (errno == EINTR) continue;
            return std::unexpected(Error{std::format("send: {}", strerror(errno))});
        }
        auto left = static_cast<std::size_t>(n);
        while (msg.msg_iovlen > 0 && left >= msg.msg_iov[0].iov_len) {
            left -= msg.msg_iov[0].iov_len;
            ++msg.msg_iov;
            --msg.msg_iovlen;
        }
        if (msg.msg_iovlen > 0) {
            msg.msg_iov[0].iov_base = static_cast<uint8_t*>(msg.msg_iov[0].iov_base) + left;
            msg.msg_iov[0].iov_len -= left;
        }
    }
    return {};
}

}  // namespace pbt

#include "pbt/transport/TcpReceiver.hpp"
#include "SocketUtil.hpp"
#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <format>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

namespace pbt {

TcpReceiver::TcpReceiver(const BenchmarkConfig& cfg,
                         BoundedBlockingQueue<InboundPacket>& queue,
                         NtpInfo ntp_info)
    : Receiver(cfg, queue, ntp_info) {}

TcpReceiver::~TcpReceiver() { stop(); }

std::expected<void, Error> TcpReceiver::bind() {
    server_fd_ = ::socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd_ < 0)
        return std::unexpected(Error{std::format("socket: {}", strerror(errno))});
    int opt = 1;
    setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port        = htons(config_.port);
    if (::bind(server_fd_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) != 0)
        return std::unexpected(Error{std::format("bind: {}", strerror(errno))});
    if (::listen(server_fd_, 5) != 0)
        return std::unexpected(Error{std::format("listen: {}", strerror(errno))});
    return {};
}

std::expected<void, Error> TcpReceiver::start() {
    accept_thread_ = std::jthread([this](std::stop_token st) {
        accept_loop(st);
    });
    return {};
}

// Join accept thread first (it owns clients_), then stop+join every client, then close.
std::expected<void, Error> TcpReceiver::stop() {
    accept_thread_.request_stop();
    if (accept_thread_.joinable()) accept_thread_.join();
    clients_.clear();
    if (server_fd_ >= 0) { ::close(server_fd_); server_fd_ = -1; }
    return {};
}

void TcpReceiver::accept_loop(std::stop_token st) {
    pollfd pfd{server_fd_, POLLIN, 0};
    while (!st.stop_requested()) {
        const int rc = ::poll(&pfd, 1, detail::kStopPollMs);
        if (rc < 0 && errno != EINTR) break;
        if (rc <= 0) continue;
        const int client_fd = ::accept(server_fd_, nullptr, nullptr);
        if (client_fd < 0) continue;
        detail::set_rcv_timeout(client_fd);
        clients_.emplace_back([this, client_fd](std::stop_token cst) {
            client_loop(client_fd, cst);
        });
    }
}

namespace {
// Reads exactly len bytes; false on EOF, error or stop.
bool recv_exact(int fd, uint8_t* buf, std::size_t len, std::stop_token st) {
    std::size_t got = 0;
    while (got < len) {
        const ssize_t n = ::recv(fd, buf + got, len - got, 0);
        if (n > 0) got += static_cast<std::size_t>(n);
        else if (n == 0 || !detail::recv_retryable(st)) return false;
    }
    return true;
}
}  // namespace

void TcpReceiver::client_loop(int client_fd, std::stop_token st) {
    Bytes    buf;  // reused across messages
    uint32_t len_ne{};
    while (recv_exact(client_fd, reinterpret_cast<uint8_t*>(&len_ne), sizeof(len_ne), st)) {
        const uint32_t len = ntohl(len_ne);
        if (len > kMaxWireSize) break;  // corrupt / hostile length prefix
        buf.resize(len);
        if (!recv_exact(client_fd, buf.data(), buf.size(), st)) break;
        on_wire_bytes(buf);
    }
    ::close(client_fd);
}

}  // namespace pbt

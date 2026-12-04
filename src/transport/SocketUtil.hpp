#pragma once
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <stop_token>
#include <sys/socket.h>
#include <sys/time.h>

namespace pbt::detail {

// Blocking socket reads wake at least this often to observe a stop request.
inline constexpr int kStopPollMs = 100;

inline void set_rcv_timeout(int fd) noexcept {
    timeval tv{0, kStopPollMs * 1000};
    ::setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
}

// True if a failed recv() should simply be retried (timeout/interrupt, no stop requested).
[[nodiscard]] inline bool recv_retryable(std::stop_token st) noexcept {
    return (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR) && !st.stop_requested();
}

}  // namespace pbt::detail

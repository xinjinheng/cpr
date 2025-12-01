#ifndef CPR_TIMEOUT_H
#define CPR_TIMEOUT_H

#include <chrono>
#include <cstdint>

namespace cpr {

class Timeout {
  public:
    // Template constructor to accept any chrono duration type and convert it to milliseconds
    // NOLINTNEXTLINE(google-explicit-constructor, hicpp-explicit-conversions)
    template <typename Rep, typename Period>
    Timeout(const std::chrono::duration<Rep, Period>& duration) 
        : connect_ms{std::chrono::duration_cast<std::chrono::milliseconds>(duration)}, 
          read_ms{std::chrono::duration_cast<std::chrono::milliseconds>(duration)}, 
          write_ms{std::chrono::duration_cast<std::chrono::milliseconds>(duration)} {}

    // NOLINTNEXTLINE(google-explicit-constructor, hicpp-explicit-conversions)
    Timeout(const std::int32_t& milliseconds) 
        : Timeout{std::chrono::milliseconds(milliseconds)} {}

    // Constructor with separate connect, read and write timeouts
    Timeout(const std::chrono::milliseconds& connect_duration, 
            const std::chrono::milliseconds& read_duration, 
            const std::chrono::milliseconds& write_duration)
        : connect_ms{connect_duration}, read_ms{read_duration}, write_ms{write_duration} {}

    // No way around since curl uses a long here.
    // NOLINTNEXTLINE(google-runtime-int)
    long ConnectMilliseconds() const;

    // No way around since curl uses a long here.
    // NOLINTNEXTLINE(google-runtime-int)
    long ReadMilliseconds() const;

    // No way around since curl uses a long here.
    // NOLINTNEXTLINE(google-runtime-int)
    long WriteMilliseconds() const;

    std::chrono::milliseconds connect_ms;
    std::chrono::milliseconds read_ms;
    std::chrono::milliseconds write_ms;
};

} // namespace cpr

#endif

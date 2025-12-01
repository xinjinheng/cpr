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
        : connect_ms{duration}, read_ms{duration}, write_ms{duration} {}

    // NOLINTNEXTLINE(google-explicit-constructor, hicpp-explicit-conversions)
    Timeout(const std::int32_t& milliseconds) 
        : Timeout{std::chrono::milliseconds(milliseconds)} {}

    // Constructor to set individual timeouts
    Timeout(const std::chrono::milliseconds& connect, 
            const std::chrono::milliseconds& read, 
            const std::chrono::milliseconds& write) 
        : connect_ms{connect}, read_ms{read}, write_ms{write} {}

    // No way around since curl uses a long here.
    // NOLINTNEXTLINE(google-runtime-int)
    long ConnectMilliseconds() const;
    long ReadMilliseconds() const;
    long WriteMilliseconds() const;

    std::chrono::milliseconds connect_ms; // Connection timeout in milliseconds
    std::chrono::milliseconds read_ms;     // Read timeout in milliseconds
    std::chrono::milliseconds write_ms;    // Write timeout in milliseconds
};

} // namespace cpr

#endif

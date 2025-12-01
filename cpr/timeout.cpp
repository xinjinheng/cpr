#include "cpr/timeout.h"

#include <chrono>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace cpr {

// No way around since curl uses a long here.
// NOLINTNEXTLINE(google-runtime-int)
long Timeout::ConnectMilliseconds() const {
    static_assert(std::is_same_v<std::chrono::milliseconds, decltype(connect_ms)>, "Following casting expects milliseconds.");

    // No way around since curl uses a long here.
    // NOLINTNEXTLINE(google-runtime-int)
    if (connect_ms.count() > static_cast<std::chrono::milliseconds::rep>(std::numeric_limits<long>::max())) {
        throw std::overflow_error("cpr::Timeout: connect timeout value overflow: " + std::to_string(connect_ms.count()) + " ms.");
    }
    // No way around since curl uses a long here.
    // NOLINTNEXTLINE(google-runtime-int)
    if (connect_ms.count() < static_cast<std::chrono::milliseconds::rep>(std::numeric_limits<long>::min())) {
        throw std::underflow_error("cpr::Timeout: connect timeout value underflow: " + std::to_string(connect_ms.count()) + " ms.");
    }

    // No way around since curl uses a long here.
    // NOLINTNEXTLINE(google-runtime-int)
    return static_cast<long>(connect_ms.count());
}

// No way around since curl uses a long here.
// NOLINTNEXTLINE(google-runtime-int)
long Timeout::ReadMilliseconds() const {
    static_assert(std::is_same_v<std::chrono::milliseconds, decltype(read_ms)>, "Following casting expects milliseconds.");

    // No way around since curl uses a long here.
    // NOLINTNEXTLINE(google-runtime-int)
    if (read_ms.count() > static_cast<std::chrono::milliseconds::rep>(std::numeric_limits<long>::max())) {
        throw std::overflow_error("cpr::Timeout: read timeout value overflow: " + std::to_string(read_ms.count()) + " ms.");
    }
    // No way around since curl uses a long here.
    // NOLINTNEXTLINE(google-runtime-int)
    if (read_ms.count() < static_cast<std::chrono::milliseconds::rep>(std::numeric_limits<long>::min())) {
        throw std::underflow_error("cpr::Timeout: read timeout value underflow: " + std::to_string(read_ms.count()) + " ms.");
    }

    // No way around since curl uses a long here.
    // NOLINTNEXTLINE(google-runtime-int)
    return static_cast<long>(read_ms.count());
}

// No way around since curl uses a long here.
// NOLINTNEXTLINE(google-runtime-int)
long Timeout::WriteMilliseconds() const {
    static_assert(std::is_same_v<std::chrono::milliseconds, decltype(write_ms)>, "Following casting expects milliseconds.");

    // No way around since curl uses a long here.
    // NOLINTNEXTLINE(google-runtime-int)
    if (write_ms.count() > static_cast<std::chrono::milliseconds::rep>(std::numeric_limits<long>::max())) {
        throw std::overflow_error("cpr::Timeout: write timeout value overflow: " + std::to_string(write_ms.count()) + " ms.");
    }
    // No way around since curl uses a long here.
    // NOLINTNEXTLINE(google-runtime-int)
    if (write_ms.count() < static_cast<std::chrono::milliseconds::rep>(std::numeric_limits<long>::min())) {
        throw std::underflow_error("cpr::Timeout: write timeout value underflow: " + std::to_string(write_ms.count()) + " ms.");
    }

    // No way around since curl uses a long here.
    // NOLINTNEXTLINE(google-runtime-int)
    return static_cast<long>(write_ms.count());
}

} // namespace cpr

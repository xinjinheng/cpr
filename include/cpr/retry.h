#ifndef CPR_RETRY_H
#define CPR_RETRY_H

#include <chrono>
#include <functional>
#include <vector>
#include <fstream>
#include "cpr/response.h"
#include "cpr/callback.h"

namespace cpr {

enum class RetryIntervalStrategy {
    FIXED,
    EXPONENTIAL,
    RANDOM
};

enum class RetryErrorType {
    CONNECTION_TIMEOUT,
    CONNECTION_REFUSED,
    SSL_HANDSHAKE_FAILED,
    // Add more error types as needed
};

struct RetryConfig {
    int max_retry_count = 3;
    std::chrono::milliseconds retry_interval = std::chrono::milliseconds(1000);
    RetryIntervalStrategy interval_strategy = RetryIntervalStrategy::FIXED;
    std::vector<int> retry_status_codes = {500, 502, 503, 504};
    std::vector<RetryErrorType> retry_error_types;
    std::function<bool(const Response&)> custom_retry_condition = nullptr;
    std::function<void(const Response&)> failure_callback = nullptr;
    std::chrono::milliseconds max_retry_duration = std::chrono::milliseconds(30000);
};

struct RetryHistoryEntry {
    std::chrono::steady_clock::time_point timestamp;
    int status_code;
    std::string error_message;
};

class RetrySession : public Session {
public:
    RetrySession();
    explicit RetrySession(const RetryConfig& config);
    
    void SetRetryConfig(const RetryConfig& config);
    const RetryConfig& GetRetryConfig() const;
    const std::vector<RetryHistoryEntry>& GetRetryHistory() const;
    
    Response Get() override;
    Response Post() override;
    Response Put() override;
    Response Patch() override;
    Response Delete() override;
    Response Head() override;
    Response Options() override;
    Response Download(const WriteCallback& write) override;
    Response Download(std::ofstream& file) override;
    
private:
    RetryConfig retry_config_;
    std::vector<RetryHistoryEntry> retry_history_;
    
    bool ShouldRetry(const Response& response) const;
    std::chrono::milliseconds CalculateRetryInterval(int attempt) const;
    Response RetryWrapper(std::function<Response()> request_function);
};

} // namespace cpr

#endif // CPR_RETRY_H
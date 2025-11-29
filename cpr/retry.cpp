#include "cpr/retry.h"
#include <random>
#include <algorithm>
#include <thread>
#include "cpr/response.h"
#include "cpr/error.h"

namespace cpr {

RetrySession::RetrySession() : Session() {
    // Default retry configuration
}

RetrySession::RetrySession(const RetryConfig& config) : Session(), retry_config_(config) {
}

void RetrySession::SetRetryConfig(const RetryConfig& config) {
    retry_config_ = config;
}

const RetryConfig& RetrySession::GetRetryConfig() const {
    return retry_config_;
}

const std::vector<RetryHistoryEntry>& RetrySession::GetRetryHistory() const {
    return retry_history_;
}

bool RetrySession::ShouldRetry(const Response& response) const {
    // Check if status code should be retried
    if (std::find(retry_config_.retry_status_codes.begin(), retry_config_.retry_status_codes.end(), response.status_code) != retry_config_.retry_status_codes.end()) {
        return true;
    }
    
    // Check if error type should be retried
    if (response.error.code != ErrorCode::OK) {
        RetryErrorType error_type;
        switch (response.error.code) {
            case ErrorCode::OPERATION_TIMEDOUT:
                error_type = RetryErrorType::CONNECTION_TIMEOUT;
                break;
            case ErrorCode::COULDNT_CONNECT:
                error_type = RetryErrorType::CONNECTION_REFUSED;
                break;
            case ErrorCode::SSL_CONNECT_ERROR:
                error_type = RetryErrorType::SSL_HANDSHAKE_FAILED;
                break;
            default:
                // Don't retry other error types
                error_type = static_cast<RetryErrorType>(-1);
                break;
        }
        
        if (error_type != static_cast<RetryErrorType>(-1) && std::find(retry_config_.retry_error_types.begin(), retry_config_.retry_error_types.end(), error_type) != retry_config_.retry_error_types.end()) {
            return true;
        }
    }
    
    // Check if custom retry condition is satisfied
    if (retry_config_.custom_retry_condition) {
        return retry_config_.custom_retry_condition(response);
    }
    
    return false;
}

std::chrono::milliseconds RetrySession::CalculateRetryInterval(int attempt) const {
    switch (retry_config_.interval_strategy) {
        case RetryIntervalStrategy::FIXED:
            return retry_config_.retry_interval;
        
        case RetryIntervalStrategy::EXPONENTIAL: {
            double multiplier = std::pow(2, attempt);
            return std::chrono::milliseconds(static_cast<int>(retry_config_.retry_interval.count() * multiplier));
        }
        
        case RetryIntervalStrategy::RANDOM: {
            static std::random_device rd;
            static std::mt19937 gen(rd());
            std::uniform_int_distribution<int> dist(0, retry_config_.retry_interval.count() * 2);
            return std::chrono::milliseconds(dist(gen));
        }
    }
    
    return retry_config_.retry_interval;
}

Response RetrySession::Get() {
    return RetryWrapper([this]() { return Session::Get(); });
}

Response RetrySession::Post() {
    return RetryWrapper([this]() { return Session::Post(); });
}

Response RetrySession::Put() {
    return RetryWrapper([this]() { return Session::Put(); });
}

Response RetrySession::Patch() {
    return RetryWrapper([this]() { return Session::Patch(); });
}

Response RetrySession::Delete() {
    return RetryWrapper([this]() { return Session::Delete(); });
}

Response RetrySession::Head() {
    return RetryWrapper([this]() { return Session::Head(); });
}

Response RetrySession::Options() {
    return RetryWrapper([this]() { return Session::Options(); });
}

Response RetrySession::Download(const WriteCallback& write) {
    return RetryWrapper([this, write]() { return Session::Download(write); });
}

Response RetrySession::Download(std::ofstream& file) {
    return RetryWrapper([this, &file]() { return Session::Download(file); });
}

Response RetrySession::RetryWrapper(std::function<Response()> request_function) {
    int attempt = 0;
    auto start_time = std::chrono::steady_clock::now();
    Response last_response;
    
    while (attempt < retry_config_.max_retry_count) {
        Response response = request_function();
        last_response = response;
        
        // Record retry history
        RetryHistoryEntry entry;
        entry.timestamp = std::chrono::steady_clock::now();
        entry.status_code = response.status_code;
        entry.error_message = response.error.message;
        retry_history_.push_back(entry);
        
        // Check if request was successful
        if (response.error.code == ErrorCode::OK && (response.status_code >= 200 && response.status_code < 300)) {
            return response;
        }
        
        // Check if we should retry
        if (!ShouldRetry(response)) {
            break;
        }
        
        // Check if we've exceeded the maximum retry duration
        auto current_time = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(current_time - start_time);
        if (elapsed >= retry_config_.max_retry_duration) {
            break;
        }
        
        // Calculate retry interval and wait
        std::chrono::milliseconds interval = CalculateRetryInterval(attempt);
        std::this_thread::sleep_for(interval);
        
        attempt++;
    }
    
    // Execute failure callback if provided
    if (retry_config_.failure_callback) {
        retry_config_.failure_callback(last_response);
    }
    
    return last_response;
}



} // namespace cpr
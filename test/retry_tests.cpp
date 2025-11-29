#include <chrono>
#include <iostream>
#include "cpr/retry.h"

int main() {
    // Test 1: Fixed interval retry
    cpr::RetryConfig config;
    config.max_retry_count = 3;
    config.retry_interval = std::chrono::milliseconds(1000);
    config.interval_strategy = cpr::RetryIntervalStrategy::FIXED;
    config.retry_status_codes = {500, 502, 503, 504};
    
    cpr::RetrySession session(config);
    session.SetUrl(cpr::Url{"http://example.com"});
    
    // Test 2: Exponential backoff retry
    config.interval_strategy = cpr::RetryIntervalStrategy::EXPONENTIAL;
    cpr::RetrySession session2(config);
    session2.SetUrl(cpr::Url{"http://example.com"});
    
    // Test 3: Random delay retry
    config.interval_strategy = cpr::RetryIntervalStrategy::RANDOM;
    cpr::RetrySession session3(config);
    session3.SetUrl(cpr::Url{"http://example.com"});
    
    // Test 4: Custom retry condition
    config.custom_retry_condition = [](const cpr::Response& response) {
        return response.status_code == 429; // Too Many Requests
    };
    cpr::RetrySession session4(config);
    session4.SetUrl(cpr::Url{"http://example.com"});
    
    std::cout << "Retry functionality tests created." << std::endl;
    return 0;
}
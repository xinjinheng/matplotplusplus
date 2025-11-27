//
// Created by [Your Name] on [Date].
//

#include <matplot/util/exception_handler.h>
#include <fstream>
#include <iostream>
#include <mutex>

namespace matplot {

    ///////////////////////////////////////////////////////////////////////////
    // matplot_exception implementation
    ///////////////////////////////////////////////////////////////////////////

    matplot_exception::matplot_exception(const std::string& message)
        : message_(message), timestamp_(generate_timestamp()) {
    }

    matplot_exception::matplot_exception(const std::string& message, int error_code)
        : message_(message), error_code_(error_code), timestamp_(generate_timestamp()) {
    }

    const char* matplot_exception::what() const noexcept {
        return message_.c_str();
    }

    int matplot_exception::error_code() const noexcept {
        return error_code_;
    }

    const std::string& matplot_exception::timestamp() const noexcept {
        return timestamp_;
    }

    const std::string& matplot_exception::module() const noexcept {
        return module_;
    }

    const std::string& matplot_exception::function() const noexcept {
        return function_;
    }

    void matplot_exception::module(const std::string& module_name) noexcept {
        module_ = module_name;
    }

    void matplot_exception::function(const std::string& function_name) noexcept {
        function_ = function_name;
    }

    std::string matplot_exception::formatted_message() const noexcept {
        std::ostringstream oss;
        oss << "[" << timestamp_ << "] "
            << "Module: " << module_ << ", "
            << "Function: " << function_ << ", "
            << "Error Code: " << error_code_ << ", "
            << "Message: " << message_;
        return oss.str();
    }

    std::string matplot_exception::generate_timestamp() noexcept {
        auto now = std::chrono::system_clock::now();
        auto time_t_now = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;
        
        std::ostringstream oss;
        oss << std::put_time(std::localtime(&time_t_now), "%Y-%m-%d %H:%M:%S")
            << "." << std::setfill('0') << std::setw(3) << ms.count();
        return oss.str();
    }

    ///////////////////////////////////////////////////////////////////////////
    // nullptr_exception implementation
    ///////////////////////////////////////////////////////////////////////////

    nullptr_exception::nullptr_exception(const std::string& message)
        : matplot_exception(message, 1) {
    }

    nullptr_exception::nullptr_exception(const std::string& message, const std::string& pointer_type)
        : matplot_exception(message, 1), pointer_type_(pointer_type) {
    }

    const std::string& nullptr_exception::pointer_type() const noexcept {
        return pointer_type_;
    }

    ///////////////////////////////////////////////////////////////////////////
    // network_timeout_exception implementation
    ///////////////////////////////////////////////////////////////////////////

    network_timeout_exception::network_timeout_exception(const std::string& message)
        : matplot_exception(message, 2) {
    }

    network_timeout_exception::network_timeout_exception(const std::string& message, const std::string& operation, const std::string& address)
        : matplot_exception(message, 2), operation_(operation), address_(address) {
    }

    const std::string& network_timeout_exception::operation() const noexcept {
        return operation_;
    }

    const std::string& network_timeout_exception::address() const noexcept {
        return address_;
    }

    ///////////////////////////////////////////////////////////////////////////
    // network_connection_exception implementation
    ///////////////////////////////////////////////////////////////////////////

    network_connection_exception::network_connection_exception(const std::string& message)
        : matplot_exception(message, 3) {
    }

    network_connection_exception::network_connection_exception(const std::string& message, const std::string& address)
        : matplot_exception(message, 3), address_(address) {
    }

    const std::string& network_connection_exception::address() const noexcept {
        return address_;
    }

    ///////////////////////////////////////////////////////////////////////////
    // network_data_exception implementation
    ///////////////////////////////////////////////////////////////////////////

    network_data_exception::network_data_exception(const std::string& message)
        : matplot_exception(message, 4) {
    }

    network_data_exception::network_data_exception(const std::string& message, size_t expected_size, size_t received_size)
        : matplot_exception(message, 4), expected_size_(expected_size), received_size_(received_size) {
    }

    size_t network_data_exception::expected_size() const noexcept {
        return expected_size_;
    }

    size_t network_data_exception::received_size() const noexcept {
        return received_size_;
    }

    ///////////////////////////////////////////////////////////////////////////
    // exception_handler implementation
    ///////////////////////////////////////////////////////////////////////////

    // Define static mutex for thread safety
    std::mutex exception_handler::mutex_;

    exception_handler& exception_handler::instance() noexcept {
        static exception_handler instance;
        return instance;
    }

    exception_handler::exception_handler() noexcept {
        // Enable global exception handling by default
        enable_global_handler(true);
    }

    void exception_handler::register_callback(exception_callback callback) {
        std::lock_guard<std::mutex> lock(mutex_);
        callbacks_.push_back(std::move(callback));
    }

    void exception_handler::unregister_all_callbacks() {
        std::lock_guard<std::mutex> lock(mutex_);
        callbacks_.clear();
    }

    void exception_handler::handle_exception(const matplot_exception& exception) noexcept {
        // Log the exception
        if (logging_enabled_) {
            log_exception(exception);
        }

        // Call all registered callbacks
        std::lock_guard<std::mutex> lock(mutex_);
        for (const auto& callback : callbacks_) {
            try {
                callback(exception);
            } catch (...) {
                // Ignore exceptions from callbacks to prevent infinite loops
            }
        }
    }

    void exception_handler::enable_logging(bool enable) noexcept {
        logging_enabled_ = enable;
    }

    bool exception_handler::is_logging_enabled() const noexcept {
        return logging_enabled_;
    }

    void exception_handler::log_file_path(const std::string& path) noexcept {
        log_file_path_ = path;
    }

    const std::string& exception_handler::log_file_path() const noexcept {
        return log_file_path_;
    }

    void exception_handler::enable_global_handler(bool enable) noexcept {
        if (enable && !global_handler_enabled_) {
            // Set up global exception handler
            std::set_terminate([]() {
                try {
                    auto ex = std::current_exception();
                    if (ex) {
                        std::rethrow_exception(ex);
                    } else {
                        std::cerr << "Unknown exception caught by global handler" << std::endl;
                    }
                } catch (const matplot_exception& e) {
                    std::cerr << "Matplot++ Exception: " << e.formatted_message() << std::endl;
                } catch (const std::exception& e) {
                    std::cerr << "Standard Exception: " << e.what() << std::endl;
                } catch (...) {
                    std::cerr << "Unknown exception caught by global handler" << std::endl;
                }
                std::abort();
            });
        }
        global_handler_enabled_ = enable;
    }

    bool exception_handler::is_global_handler_enabled() const noexcept {
        return global_handler_enabled_;
    }

    void exception_handler::enable_nullptr_checks(bool enable) noexcept {
        nullptr_checks_enabled_ = enable;
    }

    bool exception_handler::is_nullptr_checks_enabled() const noexcept {
        return nullptr_checks_enabled_;
    }

    void exception_handler::enable_network_checks(bool enable) noexcept {
        network_checks_enabled_ = enable;
    }

    bool exception_handler::is_network_checks_enabled() const noexcept {
        return network_checks_enabled_;
    }

    void exception_handler::default_network_timeout(int seconds) noexcept {
        if (seconds > 0) {
            default_network_timeout_ = seconds;
        }
    }

    int exception_handler::default_network_timeout() const noexcept {
        return default_network_timeout_;
    }

    void exception_handler::default_network_retries(int retries) noexcept {
        if (retries >= 0) {
            default_network_retries_ = retries;
        }
    }

    int exception_handler::default_network_retries() const noexcept {
        return default_network_retries_;
    }

    void exception_handler::log_exception(const matplot_exception& exception) noexcept {
        try {
            std::ofstream log_file(log_file_path_, std::ios::app);
            if (log_file.is_open()) {
                log_file << exception.formatted_message() << std::endl;
                log_file.close();
            } else {
                std::cerr << "Failed to open log file: " << log_file_path_ << std::endl;
            }
        } catch (...) {
            // Ignore exceptions when logging to prevent infinite loops
        }
    }

} // namespace matplot

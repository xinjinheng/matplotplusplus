//
// Created by [Your Name] on [Current Date].
//

#include <matplot/util/exception.h>
#include <iomanip>
#include <sstream>
#include <iostream>

namespace matplot {

    // matplot_exception implementation
    matplot_exception::matplot_exception(const std::string& message,
                                         const std::source_location& location)
        : message_(message),
          file_(location.file_name()),
          function_(location.function_name()),
          line_(location.line()) {
        // Generate timestamp
        auto now = std::chrono::system_clock::now();
        auto time_t_now = std::chrono::system_clock::to_time_t(now);
        auto tm_now = std::localtime(&time_t_now);
        
        std::ostringstream oss;
        oss << std::put_time(tm_now, "%Y-%m-%d %H:%M:%S");
        timestamp_ = oss.str();
        
        // Extract module name from file path
        size_t last_slash = file_.find_last_of("/\\");
        size_t last_dot = file_.find_last_of('.');
        if (last_slash != std::string::npos && last_dot != std::string::npos && last_dot > last_slash) {
            module_ = file_.substr(last_slash + 1, last_dot - last_slash - 1);
        } else {
            module_ = "unknown";
        }
    }

    const char* matplot_exception::what() const noexcept {
        return message_.c_str();
    }

    const std::string& matplot_exception::message() const noexcept {
        return message_;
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

    const std::string& matplot_exception::file() const noexcept {
        return file_;
    }

    int matplot_exception::line() const noexcept {
        return line_;
    }

    std::string matplot_exception::formatted_message() const {
        std::ostringstream oss;
        oss << "[" << timestamp_ << "] [" << module_ << "] [ERROR] " << message_ << std::endl;
        oss << "  Location: " << file_ << ":" << line_ << " (" << function_ << ")" << std::endl;
        return oss.str();
    }

    // nullptr_exception implementation
    nullptr_exception::nullptr_exception(const std::string& pointer_type,
                                         const std::string& error_location,
                                         const std::source_location& location)
        : matplot_exception("Null pointer exception: " + pointer_type + " is null at " + error_location, location),
          pointer_type_(pointer_type),
          error_location_(error_location) {
    }

    const std::string& nullptr_exception::pointer_type() const noexcept {
        return pointer_type_;
    }

    const std::string& nullptr_exception::error_location() const noexcept {
        return error_location_;
    }

    // network_timeout_exception implementation
    network_timeout_exception::network_timeout_exception(const std::string& operation,
                                                       const std::string& network_address,
                                                       int timeout_seconds,
                                                       const std::source_location& location)
        : matplot_exception("Network timeout: " + operation + " timed out after " + std::to_string(timeout_seconds) + " seconds while accessing " + network_address, location),
          operation_(operation),
          network_address_(network_address),
          timeout_seconds_(timeout_seconds) {
    }

    const std::string& network_timeout_exception::operation() const noexcept {
        return operation_;
    }

    const std::string& network_timeout_exception::network_address() const noexcept {
        return network_address_;
    }

    int network_timeout_exception::timeout_seconds() const noexcept {
        return timeout_seconds_;
    }

    // network_connection_exception implementation
    network_connection_exception::network_connection_exception(const std::string& network_address,
                                                             const std::source_location& location)
        : matplot_exception("Network connection failed: Could not connect to " + network_address, location),
          network_address_(network_address) {
    }

    const std::string& network_connection_exception::network_address() const noexcept {
        return network_address_;
    }

    // invalid_data_exception implementation
    invalid_data_exception::invalid_data_exception(const std::string& data_description,
                                                 const std::string& error_reason,
                                                 const std::source_location& location)
        : matplot_exception("Invalid data: " + data_description + " - " + error_reason, location),
          data_description_(data_description),
          error_reason_(error_reason) {
    }

    const std::string& invalid_data_exception::data_description() const noexcept {
        return data_description_;
    }

    const std::string& invalid_data_exception::error_reason() const noexcept {
        return error_reason_;
    }

    // exception_handler implementation
    exception_handler::exception_callback exception_handler::custom_handler_ = nullptr;
    bool exception_handler::logging_enabled_ = true;

    void exception_handler::set_custom_handler(exception_callback handler) {
        custom_handler_ = handler;
    }

    void exception_handler::handle(const matplot_exception& e) {
        if (logging_enabled_) {
            if (custom_handler_) {
                custom_handler_(e);
            } else {
                default_handler(e);
            }
        }
    }

    void exception_handler::default_handler(const matplot_exception& e) {
        std::cerr << e.formatted_message() << std::endl;
    }

    void exception_handler::enable_logging(bool enable) {
        logging_enabled_ = enable;
    }

    bool exception_handler::is_logging_enabled() noexcept {
        return logging_enabled_;
    }

} // namespace matplot

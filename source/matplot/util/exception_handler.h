//
// Created by [Your Name] on [Date].
//

#ifndef MATPLOTPLUSPLUS_EXCEPTION_HANDLER_H
#define MATPLOTPLUSPLUS_EXCEPTION_HANDLER_H

#include <matplot/detail/config.h>
#include <exception>
#include <string>
#include <vector>
#include <functional>
#include <chrono>
#include <sstream>
#include <iomanip>

namespace matplot {

    /// Base class for all Matplot++ exceptions
    class MATPLOT_EXPORTS matplot_exception : public std::exception {
    public:
        /// Constructor with error message
        explicit matplot_exception(const std::string& message);
        
        /// Constructor with error message and error code
        matplot_exception(const std::string& message, int error_code);
        
        /// Destructor
        ~matplot_exception() override = default;
        
        /// Get error message
        const char* what() const noexcept override;
        
        /// Get error code
        int error_code() const noexcept;
        
        /// Get timestamp when the exception was thrown
        const std::string& timestamp() const noexcept;
        
        /// Get module name where the exception was thrown
        const std::string& module() const noexcept;
        
        /// Get function name where the exception was thrown
        const std::string& function() const noexcept;
        
        /// Set module name
        void module(const std::string& module_name) noexcept;
        
        /// Set function name
        void function(const std::string& function_name) noexcept;
        
        /// Get formatted error message with all details
        std::string formatted_message() const noexcept;
        
    private:
        std::string message_;
        int error_code_ = 0;
        std::string timestamp_;
        std::string module_;
        std::string function_;
        
        /// Generate timestamp string
        static std::string generate_timestamp() noexcept;
    };

    /// Exception thrown when a null pointer is encountered
    class MATPLOT_EXPORTS nullptr_exception : public matplot_exception {
    public:
        /// Constructor with error message
        explicit nullptr_exception(const std::string& message);
        
        /// Constructor with error message and pointer type
        nullptr_exception(const std::string& message, const std::string& pointer_type);
        
        /// Destructor
        ~nullptr_exception() override = default;
        
        /// Get pointer type
        const std::string& pointer_type() const noexcept;
        
    private:
        std::string pointer_type_;
    };

    /// Exception thrown when a network operation times out
    class MATPLOT_EXPORTS network_timeout_exception : public matplot_exception {
    public:
        /// Constructor with error message
        explicit network_timeout_exception(const std::string& message);
        
        /// Constructor with error message, operation name, and network address
        network_timeout_exception(const std::string& message, const std::string& operation, const std::string& address);
        
        /// Destructor
        ~network_timeout_exception() override = default;
        
        /// Get operation name
        const std::string& operation() const noexcept;
        
        /// Get network address
        const std::string& address() const noexcept;
        
    private:
        std::string operation_;
        std::string address_;
    };

    /// Exception thrown when a network connection fails
    class MATPLOT_EXPORTS network_connection_exception : public matplot_exception {
    public:
        /// Constructor with error message
        explicit network_connection_exception(const std::string& message);
        
        /// Constructor with error message and network address
        network_connection_exception(const std::string& message, const std::string& address);
        
        /// Destructor
        ~network_connection_exception() override = default;
        
        /// Get network address
        const std::string& address() const noexcept;
        
    private:
        std::string address_;
    };

    /// Exception thrown when network data is incomplete or corrupted
    class MATPLOT_EXPORTS network_data_exception : public matplot_exception {
    public:
        /// Constructor with error message
        explicit network_data_exception(const std::string& message);
        
        /// Constructor with error message and expected/received data size
        network_data_exception(const std::string& message, size_t expected_size, size_t received_size);
        
        /// Destructor
        ~network_data_exception() override = default;
        
        /// Get expected data size
        size_t expected_size() const noexcept;
        
        /// Get received data size
        size_t received_size() const noexcept;
        
    private:
        size_t expected_size_ = 0;
        size_t received_size_ = 0;
    };

    /// Exception handling utility class
    class MATPLOT_EXPORTS exception_handler {
    public:
        /// Exception callback function type
        using exception_callback = std::function<void(const matplot_exception&)>;
        
        /// Get singleton instance
        static exception_handler& instance() noexcept;
        
        /// Disable copy constructor
        exception_handler(const exception_handler&) = delete;
        
        /// Disable assignment operator
        exception_handler& operator=(const exception_handler&) = delete;
        
        /// Register a custom exception callback
        void register_callback(exception_callback callback);
        
        /// Unregister all custom exception callbacks
        void unregister_all_callbacks();
        
        /// Handle an exception (log and call callbacks)
        void handle_exception(const matplot_exception& exception) noexcept;
        
        /// Enable/disable exception logging
        void enable_logging(bool enable) noexcept;
        
        /// Check if logging is enabled
        bool is_logging_enabled() const noexcept;
        
        /// Set log file path
        void log_file_path(const std::string& path) noexcept;
        
        /// Get log file path
        const std::string& log_file_path() const noexcept;
        
        /// Enable/disable global exception handling
        void enable_global_handler(bool enable) noexcept;
        
        /// Check if global exception handling is enabled
        bool is_global_handler_enabled() const noexcept;
        
        /// Enable/disable null pointer checks
        void enable_nullptr_checks(bool enable) noexcept;
        
        /// Check if null pointer checks are enabled
        bool is_nullptr_checks_enabled() const noexcept;
        
        /// Enable/disable network exception checks
        void enable_network_checks(bool enable) noexcept;
        
        /// Check if network exception checks are enabled
        bool is_network_checks_enabled() const noexcept;
        
        /// Set default network timeout in seconds
        void default_network_timeout(int seconds) noexcept;
        
        /// Get default network timeout in seconds
        int default_network_timeout() const noexcept;
        
        /// Set default network retry count
        void default_network_retries(int retries) noexcept;
        
        /// Get default network retry count
        int default_network_retries() const noexcept;
        
    private:
        /// Constructor
        exception_handler() noexcept;
        
        /// Destructor
        ~exception_handler() = default;
        
        /// Log exception to file
        void log_exception(const matplot_exception& exception) noexcept;
        
        static std::mutex mutex_; ///< Mutex for thread safety
        std::vector<exception_callback> callbacks_; ///< Registered exception callbacks
        bool logging_enabled_ = true; ///< Flag to enable/disable logging
        std::string log_file_path_ = "matplot_exception.log"; ///< Path to log file
        bool global_handler_enabled_ = true; ///< Flag to enable/disable global exception handler
        bool nullptr_checks_enabled_ = true; ///< Flag to enable/disable null pointer checks
        bool network_checks_enabled_ = true; ///< Flag to enable/disable network exception checks
        int default_network_timeout_ = 10; ///< Default network timeout in seconds
        int default_network_retries_ = 3; ///< Default number of network retries
    };

    /// Helper macro to check for null pointers and throw exception if enabled
    #define MATPLOT_CHECK_NULLPTR(ptr, ptr_type, message) \
        do { \
            if (matplot::exception_handler::instance().is_nullptr_checks_enabled() && !(ptr)) { \
                matplot::nullptr_exception e(message, ptr_type); \
                e.module(__FILE__); \
                e.function(__FUNCTION__); \
                matplot::exception_handler::instance().handle_exception(e); \
                throw e; \
            } \
        } while (false)

    /// Helper macro to check for network exceptions if enabled
    #define MATPLOT_CHECK_NETWORK(condition, exception_type, ...) \
        do { \
            if (matplot::exception_handler::instance().is_network_checks_enabled() && !(condition)) { \
                matplot::exception_type e(__VA_ARGS__); \
                e.module(__FILE__); \
                e.function(__FUNCTION__); \
                matplot::exception_handler::instance().handle_exception(e); \
                throw e; \
            } \
        } while (false)

    /// Helper function to get current exception handler
    inline exception_handler& get_exception_handler() noexcept {
        return exception_handler::instance();
    }

} // namespace matplot

#endif // MATPLOTPLUSPLUS_EXCEPTION_HANDLER_H

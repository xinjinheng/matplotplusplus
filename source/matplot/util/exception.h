//
// Created by [Your Name] on [Current Date].
//

#ifndef MATPLOTPLUSPLUS_EXCEPTION_H
#define MATPLOTPLUSPLUS_EXCEPTION_H

#include <exception>
#include <string>
#include <chrono>
#include <source_location>
#include <vector>

namespace matplot {

    // Base exception class for all Matplot++ exceptions
    class matplot_exception : public std::exception {
    public:
        matplot_exception(const std::string& message,
                          const std::source_location& location = std::source_location::current());
        
        ~matplot_exception() override = default;
        
        const char* what() const noexcept override;
        
        // Getters
        const std::string& message() const noexcept;
        const std::string& timestamp() const noexcept;
        const std::string& module() const noexcept;
        const std::string& function() const noexcept;
        const std::string& file() const noexcept;
        int line() const noexcept;
        
        // Format exception information for logging
        std::string formatted_message() const;
        
    protected:
        std::string message_;
        std::string timestamp_;
        std::string module_;
        std::string function_;
        std::string file_;
        int line_;
    };

    // Null pointer exception
    class nullptr_exception : public matplot_exception {
    public:
        nullptr_exception(const std::string& pointer_type,
                         const std::string& error_location,
                         const std::source_location& location = std::source_location::current());
        
        const std::string& pointer_type() const noexcept;
        const std::string& error_location() const noexcept;
        
    private:
        std::string pointer_type_;
        std::string error_location_;
    };

    // Network timeout exception
    class network_timeout_exception : public matplot_exception {
    public:
        network_timeout_exception(const std::string& operation,
                                 const std::string& network_address,
                                 int timeout_seconds,
                                 const std::source_location& location = std::source_location::current());
        
        const std::string& operation() const noexcept;
        const std::string& network_address() const noexcept;
        int timeout_seconds() const noexcept;
        
    private:
        std::string operation_;
        std::string network_address_;
        int timeout_seconds_;
    };

    // Network connection exception
    class network_connection_exception : public matplot_exception {
    public:
        network_connection_exception(const std::string& network_address,
                                    const std::source_location& location = std::source_location::current());
        
        const std::string& network_address() const noexcept;
        
    private:
        std::string network_address_;
    };

    // Invalid data exception
    class invalid_data_exception : public matplot_exception {
    public:
        invalid_data_exception(const std::string& data_description,
                              const std::string& error_reason,
                              const std::source_location& location = std::source_location::current());
        
        const std::string& data_description() const noexcept;
        const std::string& error_reason() const noexcept;
        
    private:
        std::string data_description_;
        std::string error_reason_;
    };

    // Exception handler class
    class exception_handler {
    public:
        // Function type for custom exception handlers
        using exception_callback = void(*)(const matplot_exception&);
        
        // Set custom exception handler
        static void set_custom_handler(exception_callback handler);
        
        // Handle an exception (uses custom handler if set, otherwise default)
        static void handle(const matplot_exception& e);
        
        // Log exception to console (default handler)
        static void default_handler(const matplot_exception& e);
        
        // Enable/disable exception logging
        static void enable_logging(bool enable);
        
        // Check if logging is enabled
        static bool is_logging_enabled() noexcept;
        
    private:
        static exception_callback custom_handler_;
        static bool logging_enabled_;
    };

    // Helper function to check for null pointers and throw exception if found
    template<typename T>
    void check_nullptr(const T* ptr, const std::string& pointer_type, const std::string& error_location) {
        if (ptr == nullptr) {
            throw nullptr_exception(pointer_type, error_location);
        }
    }

    // Helper function to check for null smart pointers and throw exception if found
    template<typename T>
    void check_nullptr(const std::shared_ptr<T>& ptr, const std::string& pointer_type, const std::string& error_location) {
        if (!ptr) {
            throw nullptr_exception(pointer_type, error_location);
        }
    }

    // Helper function to check for null unique pointers and throw exception if found
    template<typename T>
    void check_nullptr(const std::unique_ptr<T>& ptr, const std::string& pointer_type, const std::string& error_location) {
        if (!ptr) {
            throw nullptr_exception(pointer_type, error_location);
        }
    }

} // namespace matplot

#endif // MATPLOTPLUSPLUS_EXCEPTION_H

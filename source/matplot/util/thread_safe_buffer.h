//
// Created by Alan Freitas on 26/08/20.
//

#ifndef MATPLOTPLUSPLUS_THREAD_SAFE_BUFFER_H
#define MATPLOTPLUSPLUS_THREAD_SAFE_BUFFER_H

#include <matplot/detail/config.h>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <optional>
#include <vector>

namespace matplot {
    namespace util {
        /// Thread-safe buffer for real-time data visualization
        /// This class provides a thread-safe way to pass data between
        /// a data acquisition thread and a rendering thread
        template<typename T>
        class MATPLOT_EXPORTS thread_safe_buffer {
        public:
            thread_safe_buffer() = default;
            explicit thread_safe_buffer(size_t max_size)
                : max_size_(max_size) {}

            /// Push data to the buffer
            /// If the buffer is full, the oldest data will be removed
            void push(const T &data) {
                std::lock_guard<std::mutex> lock(mutex_);
                if (buffer_.size() >= max_size_) {
                    buffer_.pop_front();
                }
                buffer_.push_back(data);
                condition_variable_.notify_one();
            }

            /// Push data to the buffer
            /// If the buffer is full, the oldest data will be removed
            void push(T &&data) {
                std::lock_guard<std::mutex> lock(mutex_);
                if (buffer_.size() >= max_size_) {
                    buffer_.pop_front();
                }
                buffer_.push_back(std::move(data));
                condition_variable_.notify_one();
            }

            /// Pop data from the buffer
            /// This function will block until data is available
            T pop() {
                std::unique_lock<std::mutex> lock(mutex_);
                condition_variable_.wait(lock, [this] { return !buffer_.empty(); });
                T data = std::move(buffer_.front());
                buffer_.pop_front();
                return data;
            }

            /// Try to pop data from the buffer
            /// If no data is available, returns an empty optional
            std::optional<T> try_pop() {
                std::lock_guard<std::mutex> lock(mutex_);
                if (buffer_.empty()) {
                    return std::nullopt;
                }
                T data = std::move(buffer_.front());
                buffer_.pop_front();
                return data;
            }

            /// Get all data from the buffer
            /// This will clear the buffer
            std::vector<T> get_all() {
                std::lock_guard<std::mutex> lock(mutex_);
                std::vector<T> data(std::make_move_iterator(buffer_.begin()),
                                    std::make_move_iterator(buffer_.end()));
                buffer_.clear();
                return data;
            }

            /// Get the current size of the buffer
            size_t size() const {
                std::lock_guard<std::mutex> lock(mutex_);
                return buffer_.size();
            }

            /// Check if the buffer is empty
            bool empty() const {
                std::lock_guard<std::mutex> lock(mutex_);
                return buffer_.empty();
            }

            /// Set the maximum size of the buffer
            void max_size(size_t max_size) {
                std::lock_guard<std::mutex> lock(mutex_);
                max_size_ = max_size;
                // If the buffer is now larger than the maximum size,
                // remove the oldest data
                while (buffer_.size() > max_size_) {
                    buffer_.pop_front();
                }
            }

            /// Get the maximum size of the buffer
            size_t max_size() const {
                std::lock_guard<std::mutex> lock(mutex_);
                return max_size_;
            }

            /// Clear the buffer
            void clear() {
                std::lock_guard<std::mutex> lock(mutex_);
                buffer_.clear();
            }

        private:
            std::deque<T> buffer_;
            mutable std::mutex mutex_;
            std::condition_variable condition_variable_;
            size_t max_size_ = 1000;
        };
    }
}

#endif // MATPLOTPLUSPLUS_THREAD_SAFE_BUFFER_H
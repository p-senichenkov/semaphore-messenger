#include <atomic>
#include <chrono>
#include <exception>
#include <functional>
#include <future>
#include <initializer_list>
#include <stop_token>
#include <thread>
#include <vector>

namespace messenger::util {
/// @brief Run multiple threads without losing exceptions from them
/// Also provides convenient cancellation
class AsyncThreads {
public:
    using Task = std::function<void(std::stop_token)>;
    using Tasks = std::initializer_list<Task>;

    explicit AsyncThreads(Tasks&& tasks);

    AsyncThreads(AsyncThreads const&) = delete;
    AsyncThreads& operator=(AsyncThreads const&) = delete;
    AsyncThreads(AsyncThreads&&) = delete;
    AsyncThreads& operator=(AsyncThreads&&) = delete;

    ~AsyncThreads() {
        Stop();
    }

    void Stop() {
        StopWorkers();
        checking_thread_.request_stop();

        if (!promise_is_set_.test_and_set()) {
            promise_.set_value();
        }
    }

    // NOTE: Can be called only once
    std::future<void> GetFuture() {
        return promise_.get_future();
    }

private:
    std::exception_ptr CheckThreads();
    void StopWorkers() noexcept;

    constexpr static auto kCheckPeriod = std::chrono::milliseconds{500};

    std::vector<std::jthread> threads_;
    std::vector<std::future<void>> futures_;

    std::promise<void> promise_;
    std::atomic_flag promise_is_set_ = ATOMIC_FLAG_INIT;

    // Should be destroyed first
    std::jthread checking_thread_;
};
}  // namespace messenger::util

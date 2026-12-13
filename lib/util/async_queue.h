#pragma once

#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <optional>
#include <queue>
#include <type_traits>
#include <utility>

namespace messenger::util {
template <typename Val>
    requires std::is_nothrow_move_constructible_v<Val>
class AsyncQueue {
public:
    Val WaitPop() {
        std::unique_lock lk{mutex_};
        not_empty_cv_.wait(lk, [this]() { return !queue_.empty(); });
        Val val = std::move(queue_.front());
        queue_.pop();
        return val;
    }

    template <typename Rep, typename Period>
    std::optional<Val> WaitPop(std::chrono::duration<Rep, Period> timeout) {
        std::unique_lock lk{mutex_};
        not_empty_cv_.wait_for(lk, timeout, [this]() { return !queue_.empty(); });
        if (queue_.empty()) {
            return std::nullopt;
        }
        Val val = std::move(queue_.front());
        queue_.pop();
        return val;
    }

    void Push(Val&& val) {
        {
            std::lock_guard guard{mutex_};
            queue_.push(std::forward<Val>(val));
        }
        not_empty_cv_.notify_one();
    }

    std::size_t Size() const {
        std::lock_guard guard{mutex_};
        return queue_.size();
    }

private:
    std::queue<Val> queue_;

    mutable std::mutex mutex_;
    std::condition_variable not_empty_cv_;
};
}  // namespace messenger::util

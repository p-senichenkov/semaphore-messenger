#include "lib/util/async_threads.h"

#include <exception>
#include <stop_token>
#include <utility>

#include "lib/util/ensure.h"
#include "lib/util/log.h"

using namespace messenger::util;

AsyncThreads::AsyncThreads(Tasks&& tasks) {
    ENSURE(tasks.size() > 0);

    threads_.reserve(tasks.size());
    futures_.reserve(tasks.size());
    for (auto& task : tasks) {
        std::packaged_task pt{task};
        futures_.push_back(pt.get_future());
        threads_.push_back(std::jthread{std::move(pt)});
    }

    checking_thread_ = std::jthread{[this](std::stop_token token) {
        while (!token.stop_requested()) {
            std::this_thread::sleep_for(kCheckPeriod);
            if (auto exc = CheckThreads()) {
                promise_.set_exception(std::move(exc));
                promise_is_set_.test_and_set();
                Stop();
            }
        }
    }};
}

void AsyncThreads::Stop() noexcept {
    for (auto& thread : threads_) {
        thread.request_stop();
    }
    checking_thread_.request_stop();

    if (!promise_is_set_.test_and_set()) {
        LOG(Debug) << "Setting value of promise, since there was no exception";
        promise_.set_value();
    }
    stopped_.test_and_set();
}

std::exception_ptr AsyncThreads::CheckThreads() {
    for (auto& future : futures_) {
        if (!future.valid()) {
            continue;
        }
        if (future.wait_for(kCheckTimeout) == std::future_status::ready) {
            try {
                future.get();
            } catch (std::exception const& exc) {
                LOG(Debug) << "Exception in thread: " << exc.what();
                return std::current_exception();
            }
        }
    }
    return nullptr;
}

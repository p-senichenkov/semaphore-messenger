#include <cstddef>
#include <format>
#include <stdexcept>
#include <stop_token>
#include <string>
#include <thread>
#include <utility>

#include "lib/util/async_threads.h"
#include "lib/util/log.h"
#include "tests/assert.h"
#include "tests/util.h"

using namespace tests;
using namespace std::chrono_literals;

struct ExceptionFromThread : public std::runtime_error {
    ExceptionFromThread() : std::runtime_error("Exception from thread") {}
};

void Work(unsigned short thread_id, unsigned short steps_before_throw, bool exit_expected,
          std::stop_token token) {
    auto debug = [thread_id](std::string&& msg) {
        LOG(Debug) << "[Thread " << thread_id << "] " << std::move(msg);
    };
    for (unsigned i = 0; i < steps_before_throw; ++i) {
        if (token.stop_requested()) {
            debug("Stopped gracefully");
            return;
        }
        debug("Tick");
        std::this_thread::sleep_for(200ms);
    }
    if (exit_expected) {
        throw ExceptionFromThread{};
    }
    throw std::runtime_error{std::format("Thread {} unexpectedly made to the end", thread_id)};
}

auto MakeWork(unsigned short thread_id, unsigned short steps_before_throw, bool exit_expected) {
    return [thread_id, steps_before_throw, exit_expected](std::stop_token token) {
        Work(thread_id, steps_before_throw, exit_expected, token);
    };
}

MSG_TEST(AsyncThreads) {
    messenger::util::AsyncThreads threads{MakeWork(1, 2, true), MakeWork(2, 6, false),
                                          MakeWork(3, 10, false), MakeWork(4, 14, false)};

    auto future = threads.GetFuture();
    ExtractException<ExceptionFromThread>(future, 3s);
}

MSG_TEST(AsyncThreadsCancel) {
    messenger::util::AsyncThreads threads{MakeWork(1, 15, false), MakeWork(2, 15, false)};

    std::this_thread::sleep_for(500ms);
    threads.Stop();
    std::this_thread::sleep_for(500ms);
    auto future = threads.GetFuture();
    ExtractValue(future, 500ms);
}

int main() {
    MSG_RUN_TEST(AsyncThreads);
    MSG_RUN_TEST(AsyncThreadsCancel);
}

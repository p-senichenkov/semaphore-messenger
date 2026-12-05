#pragma once

#include <cerrno>
#include <chrono>
#include <concepts>
#include <exception>
#include <format>
#include <functional>
#include <future>
#include <memory>
#include <string>
#include <thread>
#include <unistd.h>

#include <sys/wait.h>

#include "lib/resources/holder.h"
#include "lib/system/semaphore_set.h"
#include "lib/system/shared_memory.h"
#include "tests/assert.h"

namespace tests {
namespace detail {
template <typename T>
concept KnowsIpcResourcesIDs = requires(T const& t) {
    { t.IpcResourcesIDs() } -> std::same_as<messenger::IpcResourcesPublicIDs>;
};
}  // namespace detail

void ForkTest(std::function<void()> parent_work, std::function<void(pid_t)> child_work) {
    ASSERT(parent_work);
    ASSERT(child_work);

    int pid = fork();
    ASSERT(pid >= 0);
    if (pid > 0) {
        parent_work();

        int status;
        pid_t result;
        do {
            result = waitpid(pid, &status, 0);
        } while (result == -1 && errno == EINTR);
        ASSERT(result == pid);
        ASSERT(WIFEXITED(status));
        ASSERT(WEXITSTATUS(status) == 0);
    } else {
        child_work(getppid());
        _exit(0);
    }
}

template <typename T, typename Rep, typename Period>
T ExtractValue(std::future<T>& future, std::chrono::duration<Rep, Period> const& timeout) {
    if (future.wait_for(timeout) != std::future_status::ready) {
        Fail(std::format("Future did not become ready after {}", timeout));
    }
    try {
        return future.get();
    } catch (std::exception const& exc) {
        Fail(std::format("Error from future: {}", exc.what()));
    }
}

template <typename Exc, typename T, typename Rep, typename Period>
void ExtractException(std::future<T>& future, std::chrono::duration<Rep, Period> const& timeout) {
    if (future.wait_for(timeout) != std::future_status::ready) {
        Fail(std::format("Future did not become ready after {}", timeout));
    }
    try {
        future.get();
        Fail("Future got ready without exceptions");
    } catch (Exc const&) {
        return;
    } catch (std::exception const& exc) {
        Fail(std::format("Error from future: {}", exc.what()));
    }
}

template <detail::KnowsIpcResourcesIDs T>
void TestWithIPCResources(std::unique_ptr<T>&& resources,
                          std::function<void(std::unique_ptr<T>&)> body) {
    using namespace std::chrono_literals;
    constexpr static auto kWaitTime = 200ms;

    ASSERT(resources);
    auto ipc_ids = resources->IpcResourcesIDs();

    body(resources);

    resources.reset();
    std::this_thread::sleep_for(kWaitTime);
    ASSERT(!messenger::system::DoSharedMemoryExist(ipc_ids.shared_memory_id));
    ASSERT(!messenger::system::DoSemaphoreSetExist(ipc_ids.semaphore_set_id));
}
}  // namespace tests

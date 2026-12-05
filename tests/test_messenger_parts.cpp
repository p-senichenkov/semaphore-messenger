#include <cstddef>
#include <functional>
#include <memory>
#include <stop_token>
#include <unistd.h>
#include <utility>
#include <vector>

#include <sys/shm.h>

#include "lib/handshake/handshake.h"
#include "lib/messenger/message_io.h"
#include "lib/messenger/message_queue.h"
#include "lib/resources/holder.h"
#include "tests/assert.h"
#include "tests/util.h"

using namespace tests;
using namespace std::chrono_literals;
using namespace messenger;

namespace {
void TestWithHandshakeMaster(pid_t pid, std::function<void(std::unique_ptr<IIpcResources>&)> body) {
    TestWithIPCResources<IIpcResources>(handshake::DoMasterHandshake(pid), body);
}

void TestWithHandshakeSlave(pid_t pid, std::function<void(std::unique_ptr<IIpcResources>&)> body) {
    TestWithIPCResources<IIpcResources>(handshake::DoSlaveHandshake(pid), body);
}
}  // namespace

constexpr static auto kSemopTimeout = 10ms;

MSG_TEST(MessageIOSimpleMessagePassing) {
    ForkTest(
            []() {
                TestWithHandshakeMaster(getpid(), [](std::unique_ptr<IIpcResources>& resources) {
                    MessageIO io{std::move(resources), kSemopTimeout};
                    std::stop_token token;
                    io.Write("A to B", token);
                    ASSERT(io.Read(token) == "B to A");
                });
            },
            [](pid_t parent_pid) {
                TestWithHandshakeSlave(parent_pid, [](std::unique_ptr<IIpcResources>& resources) {
                    MessageIO io{std::move(resources), kSemopTimeout};
                    std::stop_token token;
                    ASSERT(io.Read(token) == "A to B");
                    io.Write("B to A", token);
                });
            });
}

namespace {
template <typename T>
class Iter {
public:
    explicit Iter(std::vector<T>&& values) : values_(values) {}

    T Next() {
        ASSERT(current_ < values_.size());
        return values_[current_++];
    }

    std::function<void(T)> GetChecker() {
        return [this](T t) { ASSERT(t == Next()); };
    }

private:
    std::vector<T> values_;
    std::size_t current_ = 0;
};
}  // namespace

MSG_TEST(MessageQueueSimpleMessagePassing) {
    ForkTest(
            []() {
                Iter<std::size_t> read_queue_sizes{{1, 0}};
                Iter<std::size_t> write_queue_sizes{{1, 0}};

                TestWithHandshakeMaster(
                        getpid(), [&read_queue_sizes,
                                   &write_queue_sizes](std::unique_ptr<IIpcResources>& resources) {
                            MessageQueue queue{std::move(resources), kSemopTimeout,
                                               read_queue_sizes.GetChecker(),
                                               write_queue_sizes.GetChecker()};
                            queue.Write("A to B");
                            // ASSERT(queue.WaitRead() == "B to A");
                        });
            },
            [](pid_t parent_pid) {
                Iter<std::size_t> read_queue_sizes{{1, 0}};
                Iter<std::size_t> write_queue_sizes{{1, 0}};

                TestWithHandshakeSlave(parent_pid,
                                       [&read_queue_sizes, &write_queue_sizes](
                                               std::unique_ptr<IIpcResources>& resources) {
                                           MessageQueue queue{std::move(resources), kSemopTimeout,
                                                              read_queue_sizes.GetChecker(),
                                                              write_queue_sizes.GetChecker()};
                                           ASSERT(queue.WaitRead() == "A to B");
                                           // queue.Write("B to A");
                                       });
            });
}

int main() {
    MSG_RUN_TEST(MessageIOSimpleMessagePassing);
    // TODO: Determine the fate of message queue (likely, it's not needed)
    // MSG_RUN_TEST(MessageQueueSimpleMessagePassing);
}

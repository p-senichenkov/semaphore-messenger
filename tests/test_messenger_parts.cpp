#include <cstddef>
#include <functional>
#include <memory>
#include <stop_token>
#include <unistd.h>
#include <utility>

#include <sys/shm.h>

#include "lib/handshake/handshake.h"
#include "lib/messenger/message_io.h"
#include "lib/resources/holder.h"
#include "tests/assert.h"
#include "tests/util.h"

using namespace tests;
using namespace std::chrono_literals;
using namespace messenger;
using namespace messenger::handshake;

constexpr static auto kSemopTimeout = 10ms;

MSG_TEST(MessageIOSimpleMessagePassing) {
    ForkTest(
            []() {
                TestWithIPCResources<IIpcResources>(
                        DoMasterHandshake(getpid()), [](std::unique_ptr<IIpcResources>& resources) {
                            MessageIO io{std::move(resources), kSemopTimeout};
                            std::stop_token token;
                            io.Write("A to B", token);
                            ASSERT(io.Read(token) == "B to A");
                        });
            },
            [](pid_t parent_pid) {
                TestWithIPCResources<IIpcResources>(DoSlaveHandshake(parent_pid),
                                                    [](std::unique_ptr<IIpcResources>& resources) {
                                                        MessageIO io{std::move(resources),
                                                                     kSemopTimeout};
                                                        std::stop_token token;
                                                        ASSERT(io.Read(token) == "A to B");
                                                        io.Write("B to A", token);
                                                    });
            });
}

int main() {
    MSG_RUN_TEST(MessageIOSimpleMessagePassing);
}

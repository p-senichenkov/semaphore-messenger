#include <chrono>
#include <functional>
#include <memory>
#include <utility>

#include <sys/shm.h>

#include "lib/messenger/message_io.h"
#include "tests/assert.h"
#include "tests/mocks.h"
#include "tests/util.h"

using namespace tests;
using namespace std::chrono_literals;

namespace {
auto MessengerRunner(std::function<void(MockedMessengerBase&)> body) {
    return [body](std::unique_ptr<MockedMessengerBase>& messenger) {
        try {
            body(*messenger);
        } catch (messenger::GracefulShutdown const& exc) {
            LOG(DEBUG) << "Graceful shutdown in test: " << exc.what();
        }
    };
}

void TestWithMasterMessenger(std::function<void(MockedMessengerBase&)> body) {
    TestWithIPCResources<MockedMessengerBase>(std::make_unique<MasterMockedMessenger>(),
                                              MessengerRunner(std::move(body)));
}

void TestWithSlaveMessenger(pid_t master_pid, std::function<void(MockedMessengerBase&)> body) {
    TestWithIPCResources<MockedMessengerBase>(std::make_unique<SlaveMockedMessenger>(master_pid),
                                              MessengerRunner(std::move(body)));
}
}  // namespace

MSG_TEST(SimpleMessagePassing) {
    ForkTest(
            []() {
                TestWithMasterMessenger([](MockedMessengerBase& messenger) {
                    messenger.Send("Master -> Slave")
                            .Receive("Slave -> Master")
                            .RunSynchronously(2s);
                });
            },
            [](pid_t parent_pid) {
                TestWithSlaveMessenger(parent_pid, [](MockedMessengerBase& messenger) {
                    messenger.Receive("Master -> Slave")
                            .Send("Slave -> Master")
                            .RunSynchronously(2s);
                });
            });
}

MSG_TEST(ReceiveBlocks) {
    ForkTest(
            []() {
                TestWithMasterMessenger([](MockedMessengerBase& messenger) {
                    messenger.Sleep(1s).Send("A").Send("B").Send("C").RunSynchronously(3s);
                });
            },
            [](pid_t parent_pid) {
                TestWithSlaveMessenger(parent_pid, [](MockedMessengerBase& messenger) {
                    auto start = std::chrono::steady_clock::now();
                    messenger.Receive("A")
                            .Assert([&start]() {
                                return std::chrono::steady_clock::now() >= start + 1s;
                            })
                            .Receive("B")
                            .Receive("C")
                            .RunSynchronously(3s);
                });
            });
}

MSG_TEST(SendBlocks) {
    ForkTest(
            []() {
                TestWithMasterMessenger([](MockedMessengerBase& messenger) {
                    messenger.Sleep(1s).Receive("A").Receive("B").Receive("C").RunSynchronously(3s);
                });
            },
            [](pid_t parent_pid) {
                TestWithSlaveMessenger(parent_pid, [](MockedMessengerBase& messenger) {
                    auto start = std::chrono::steady_clock::now();
                    messenger.Send("A")
                            .Send("B")
                            // At the beginning, there is a single place for message, so first
                            // Send doesn't block
                            .Assert([&start]() {
                                return std::chrono::steady_clock::now() >= start + 1s;
                            })
                            .Send("C")
                            .RunSynchronously(3s);
                });
            });
}

MSG_TEST(GracefulShutdown) {
    ForkTest(
            []() {
                TestWithIPCResources<MockedMessengerBase>(
                        std::make_unique<MasterMockedMessenger>(),
                        [](std::unique_ptr<MockedMessengerBase>& messenger) {
                            messenger->Sleep(200ms).RunSynchronously(500ms);
                        });
            },
            [](pid_t parent_pid) {
                TestWithIPCResources<MockedMessengerBase>(
                        std::make_unique<SlaveMockedMessenger>(parent_pid),
                        [](std::unique_ptr<MockedMessengerBase>& messenger) {
                            AssertThrows<messenger::GracefulShutdown>([&messenger]() {
                                messenger->Receive("Wait...").RunSynchronously(3s);
                            });
                        });
            });
}

int main() {
    MSG_RUN_TEST(SimpleMessagePassing);
    MSG_RUN_TEST(ReceiveBlocks);
    MSG_RUN_TEST(SendBlocks);
    MSG_RUN_TEST(GracefulShutdown);
}

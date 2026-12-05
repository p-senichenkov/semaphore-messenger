#include <memory>
#include <unistd.h>

#include <sys/types.h>

#include "lib/handshake/handshake.h"
#include "lib/resources/holder.h"
#include "tests/assert.h"
#include "tests/util.h"

using namespace tests;

MSG_TEST(HandshakeSucceeds) {
    tests::ForkTest(
            []() {
                TestWithIPCResources<messenger::IIpcResources>(
                        messenger::handshake::DoMasterHandshake(getpid()),
                        [](std::unique_ptr<messenger::IIpcResources>&) {});
            },
            [](pid_t parent_pid) {
                TestWithIPCResources<messenger::IIpcResources>(
                        messenger::handshake::DoSlaveHandshake(parent_pid),
                        [](std::unique_ptr<messenger::IIpcResources>&) {});
            });
}

int main() {
    MSG_RUN_TEST(HandshakeSucceeds);
}

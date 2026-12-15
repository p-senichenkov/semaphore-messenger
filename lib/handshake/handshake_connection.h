#pragma once

#include <stdexcept>
#include <utility>

#include "lib/messages/handshake.h"
#include "lib/system/abstract_socket.h"

namespace messenger::handshake {
class HandshakeConnection {
public:
    struct ConnectionReset : public std::runtime_error {
        ConnectionReset() : std::runtime_error("Connection reset by peer") {}
    };

    struct InvalidControlMessageKind : public std::runtime_error {
        InvalidControlMessageKind(EControlMsgKind expected, EControlMsgKind actual)
            : std::runtime_error("Got unexpected Control message kind: expected " +
                                 ControlMsgKindToString(expected) + ", got " +
                                 ControlMsgKindToString(actual)) {}
    };

    HandshakeConnection(system::AbstractSocket&& socket) : socket_(std::move(socket)) {}

    void SendRequestConnection() {
        ControlMsg msg = KindOnly(EControlMsgKind::kReq);
        socket_.Send(msg);
    }

    void SendIpcIDs(IpcIDs const& ids) {
        ControlMsg msg{.kind = EControlMsgKind::kIpcIDs, .payload = {.ipc_ids = ids}};
        socket_.Send(msg);
    }

    void SendAcceptConnection() {
        ControlMsg msg = KindOnly(EControlMsgKind::kAck);
        socket_.Send(msg);
    }

    void SendResetConnection() {
        ControlMsg msg = KindOnly(EControlMsgKind::kRst);
        socket_.Send(msg);
    }

    ControlMsg Recieve(EControlMsgKind expected_kind) {
        ControlMsg msg = socket_.Receive<ControlMsg>();
        if (msg.kind == expected_kind) {
            return msg;
        }
        if (msg.kind == EControlMsgKind::kRst) {
            throw ConnectionReset{};
        }
        throw InvalidControlMessageKind{expected_kind, msg.kind};
    }

private:
    system::AbstractSocket socket_;
};
}  // namespace messenger::handshake

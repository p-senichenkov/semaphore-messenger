#pragma once

#include <memory>
#include <optional>
#include <string_view>
#include <unistd.h>
#include <utility>

#include "lib/messenger/messenger.h"
#include "tui/graphic/terminal.h"
#include "tui/messenger_widgets/messenger_holder.h"

namespace tui {
namespace detail {
struct TuiParams {
    std::string_view executable_name;
    std::optional<pid_t> master_pid = std::nullopt;
};

class TuiBase {
public:
    explicit TuiBase(TuiParams&& params) : params_(std::move(params)) {}

    virtual ~TuiBase() = default;
    void Run();

protected:
    virtual std::unique_ptr<messenger::IMessenger> Handshake(Terminal& terminal) = 0;

    TuiParams const& Params() const noexcept {
        return params_;
    }

private:
    TuiParams params_;
    Terminal terminal_;
    std::unique_ptr<MessengerHolder> messenger_holder_;
};

class MasterTui : public TuiBase {
public:
    explicit MasterTui(TuiParams&& params) : TuiBase(std::move(params)) {}

private:
    std::unique_ptr<messenger::IMessenger> Handshake(Terminal& terminal) override;
};

class SlaveTui : public TuiBase {
public:
    explicit SlaveTui(TuiParams&& params) : TuiBase(std::move(params)) {}

private:
    std::unique_ptr<messenger::IMessenger> Handshake(Terminal& terminal) override;
};
}  // namespace detail

void RunTui(int argc, char const* const* argv);
}  // namespace tui

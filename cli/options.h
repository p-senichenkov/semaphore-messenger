#pragma once

#include <string>

#include <sys/types.h>

namespace cli {
class Options {
public:
    pid_t GetMasterPid() const noexcept {
        return master_pid_;
    }

    std::string GetLogFilename() const noexcept {
        return log_filename_;
    }

    // @return true -- continue, false -- exit immediately
    bool Parse(int argc, char const* const* argv);

private:
    pid_t master_pid_ = -1;
    std::string log_filename_ = "";
};
}  // namespace cli

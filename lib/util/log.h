#pragma once

#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <unistd.h>
#include <variant>

#include "lib/util/ensure.h"
#include "lib/util/misc.h"

namespace messenger::log::detail {
enum class ELogLevel {
    kDebug = 0,
    kInfo = 1,
};
}  // namespace messenger::log::detail

// Kinda dirty, but more C++-ish than macros with same names and values
constexpr static auto DEBUG =  // NOLINT(readability-identifier-naming)
        messenger::log::detail::ELogLevel::kDebug;
constexpr static auto INFO =  // NOLINT(readability-identifier-naming)
        messenger::log::detail::ELogLevel::kInfo;

namespace messenger::log {
class GlobalLogConfig {
public:
    static std::ostream& Stream() {
        return std::visit(
                util::Overloaded{[](std::ostream* p) -> std::ostream& {
                                     ENSURE_MSG(p, "Logging is not initialized");
                                     return *p;
                                 },
                                 [](std::ofstream& stream) -> std::ostream& { return stream; }},
                stream_);
    }

    constexpr static bool IsEnabledForLevel(detail::ELogLevel level) noexcept {
        return static_cast<LogLevelNumType>(level) >= static_cast<LogLevelNumType>(kLogLevel);
    }

    static void Log2Stderr() {
        stream_ = &std::cerr;
    }

    static void Log2File(std::string const& filename) {
        stream_ = std::ofstream{filename};
    }

private:
    using LogLevelNumType = std::underlying_type_t<detail::ELogLevel>;

    inline static std::variant<std::ostream*, std::ofstream> stream_ = &std::cerr;

    constexpr static detail::ELogLevel kLogLevel =
#if defined(MSG_LOG_LEVEL)
            MSG_LOG_LEVEL;
#else
            ELodetail::ELogLevel::kDebug;
#endif
};

#undef MSG_LOG_LEVEL

namespace detail {
template <typename T>
concept Writeable = requires(T const& val, std::ostream& os) { os << val; };

template <ELogLevel Level>
class LogWriter {
public:
    LogWriter() {
        if constexpr (GlobalLogConfig::IsEnabledForLevel(Level)) {
            oss_ << "[" << LogLevelToString(Level) << "] {PID " << getpid() << "} ";
        }
    }

    ~LogWriter() {
        if constexpr (GlobalLogConfig::IsEnabledForLevel(Level)) {
            GlobalLogConfig::Stream() << oss_.str() << '\n';
        }
    }

    template <Writeable T>
    inline LogWriter& operator<<(T const& val) {
        if constexpr (GlobalLogConfig::IsEnabledForLevel(Level)) {
            oss_ << val;
        }
        return *this;
    }

private:
    static std::string LogLevelToString(ELogLevel level) {
        switch (level) {
            case ELogLevel::kDebug:
                return "DEBUG";
            case ELogLevel::kInfo:
                return "INFO";
        }
    }

    std::ostringstream oss_;
};
}  // namespace detail
}  // namespace messenger::log

#define LOG(LEVEL) \
    ::messenger::log::detail::LogWriter<LEVEL> {}

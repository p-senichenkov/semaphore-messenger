#pragma once

#include <format>
#include <fstream>
#include <iostream>
#include <memory>
#include <mutex>
#include <ostream>
#include <shared_mutex>
#include <sstream>
#include <string>
#include <type_traits>
#include <unistd.h>
#include <utility>

#include "lib/util/ensure.h"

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
namespace detail {
class ILogConsumer {
public:
    virtual ~ILogConsumer() = default;
    virtual void Consume(std::string&& msg) = 0;
};

class StreamConsumer final : public ILogConsumer {
public:
    explicit StreamConsumer(std::ostream* stream) : stream_(stream) {}

    void Consume(std::string&& msg) override {
        *stream_ << std::move(msg);
    }

private:
    std::ostream* stream_;
};

class FileConsumer final : public ILogConsumer {
public:
    explicit FileConsumer(std::string const& fname) : stream_(fname) {}

    void Consume(std::string&& msg) override {
        stream_ << std::move(msg);
    }

private:
    std::ofstream stream_;
};
}  // namespace detail

class GlobalLogConfig {
public:
    static detail::ILogConsumer& Consumer() {
        std::shared_lock lock{mutex_};
        ENSURE_MSG(consumer_, "Logging not initialized");
        return *consumer_;
    }

    constexpr static bool IsEnabledForLevel(detail::ELogLevel level) noexcept {
        return static_cast<LogLevelNumType>(level) >= static_cast<LogLevelNumType>(kLogLevel);
    }

    static void SetConsumer(std::unique_ptr<detail::ILogConsumer>&& consumer) {
        std::unique_lock lock{mutex_};
        consumer_ = std::move(consumer);
    }

    [[nodiscard]] static std::unique_ptr<detail::ILogConsumer> ExchangeConsumer(
            std::unique_ptr<detail::ILogConsumer>&& new_consumer) {
        std::unique_lock lock{mutex_};
        auto res = std::move(consumer_);
        consumer_ = std::move(new_consumer);
        return res;
    }

private:
    using LogLevelNumType = std::underlying_type_t<detail::ELogLevel>;

    inline static std::unique_ptr<detail::ILogConsumer> consumer_ =
            std::make_unique<detail::StreamConsumer>(&std::cerr);
    inline static std::shared_mutex mutex_;

    constexpr static detail::ELogLevel kLogLevel =
#if defined(MSG_LOG_LEVEL)
            MSG_LOG_LEVEL;
#else
            detail::ELogLevel::kDebug;
#endif
};

#undef MSG_LOG_LEVEL

inline void Log2Stderr() {
    GlobalLogConfig::SetConsumer(std::make_unique<detail::StreamConsumer>(&std::cerr));
}

inline void Log2File(std::string const& filename) {
    GlobalLogConfig::SetConsumer(std::make_unique<detail::FileConsumer>(filename));
}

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
            GlobalLogConfig::Consumer().Consume(std::format("{}\n", std::move(oss_).str()));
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

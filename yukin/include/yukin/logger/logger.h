#ifndef YUKIN_INCLUDE_YUKIN_LOGGER_LOGGER_H
#define YUKIN_INCLUDE_YUKIN_LOGGER_LOGGER_H

#include<memory>
#include<string>
#include<string_view>

#include "yukin/logger/appender.h"
#include "yukin/logger/log_level.h"
#include "yukin/export.h"

namespace yukin{
    namespace detail{
        class LoggerAccess;
    }
    class YUKIN_API Logger final{
    public:
        class Impl;
        explicit Logger(std::string name ="root");
        ~Logger();
        Logger(const Logger&)=delete;
        Logger(Logger&&)=delete;
        Logger &operator=(const Logger&)=delete;
        Logger &operator=(Logger&&)=delete;

        [[nodiscard]] bool shouldlog(LogLevel::Level level) const noexcept;
        
        void setLevel(LogLevel::Level level) noexcept;
        [[nodiscard]] LogLevel::Level getLevel() const noexcept;
        [[nodiscard]] std::string_view getName() const noexcept;
        void setFormatter(std::string_view pattern);
        [[nodiscard]] std::string getFormatterPattern() const;

        void addAppender(AppenderPtr Appender);
        void removeAppender(const AppenderPtr& Appender);
        void clearAppenders();

        void flush();
        void sync();
    private:
        std::unique_ptr<Impl> m_impl;
        friend class detail::LoggerAccess;
    };

    using LoggerPtr= std::shared_ptr<Logger>;
    [[nodiscard]]  YUKIN_API LoggerPtr GetRootLogger();
    [[nodiscard]] YUKIN_API LoggerPtr GetLogger(std::string_view name);
}

#endif
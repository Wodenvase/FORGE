#include "logging.h"

namespace forge {

Logger& Logger::instance() {
    static Logger logger;
    return logger;
}

void Logger::set_level(Level level) {
    level_ = level;
}

void init_logging() {
    // Initialize with default level
    Logger::instance().set_level(Logger::Level::info);
}

void set_log_level(const std::string& level) {
    Logger::Level log_level = Logger::Level::info;

    if (level == "trace") log_level = Logger::Level::trace;
    else if (level == "debug") log_level = Logger::Level::debug;
    else if (level == "info") log_level = Logger::Level::info;
    else if (level == "warn") log_level = Logger::Level::warn;
    else if (level == "err") log_level = Logger::Level::err;
    else if (level == "critical") log_level = Logger::Level::critical;
    else if (level == "off") log_level = Logger::Level::off;

    Logger::instance().set_level(log_level);
}

} // namespace forge

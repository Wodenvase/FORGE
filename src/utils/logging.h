#pragma once

#include <string>
#include <memory>
#include <iostream>

namespace forge {

/**
 * Simple logging interface (Phase 1 - minimal dependencies)
 * Can be enhanced with spdlog in Phase 2+
 */

class Logger {
public:
    enum class Level { trace, debug, info, warn, err, critical, off };

    static Logger& instance();

    void set_level(Level level);
    void info(const std::string& msg) { if (level_ <= Level::info) std::cout << "[INFO] " << msg << "\n"; }
    void warn(const std::string& msg) { if (level_ <= Level::warn) std::cerr << "[WARN] " << msg << "\n"; }
    void err(const std::string& msg) { if (level_ <= Level::err) std::cerr << "[ERR] " << msg << "\n"; }

private:
    Logger() : level_(Level::info) {}
    Level level_;
};

void init_logging();
void set_log_level(const std::string& level);

} // namespace forge

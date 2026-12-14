#pragma once

#include <cstdint>
#include <functional>

namespace c6 {
struct DatabaseLogger {
    struct Logging {
        std::function<void(std::uint32_t, const wchar_t*, int, bool)> register_file;
        std::function<void(std::uint32_t, bool)> enable;
    };
    // Linux XP2 RVA 0x2d328e0
    DatabaseLogger(Logging& logging, const char* name) {
        logging.register_file(0x0d1c6135, L"Database.log", 5, false);
        logging.enable(0x0d1c6135, true);
        context = name;
    }
    const char* context;
};
} // namespace c6

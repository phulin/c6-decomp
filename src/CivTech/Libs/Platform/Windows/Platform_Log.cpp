#include "CivTech/Libs/Platform/Windows/Platform_System.h"
#include "CivTech/Libs/Platform/Common/Platform_Log.h"

namespace Platform {

static std::atomic<decltype(&GetLoggingOptions)> loggingOptions{nullptr};
using LogCallback = decltype(&LogEvent);
static std::atomic<LogCallback (*)()> getLogCallback{nullptr};

void GetLoggingOptions(std::uint64_t& enabled, std::uint64_t& options) {
    auto get = ResolveHostFunction(loggingOptions, "EXP_GetLoggingOptions");
    if (!get) {
        enabled = 1;
        options = 1;
        return;
    }
    get(enabled, options);
}

void LogEvent(const wchar_t* channel, const char* message, unsigned int length) {
    auto get = ResolveHostFunction(getLogCallback, "EXP_GetLogEventCallback");
    get()(channel, message, length);
}

} // namespace Platform

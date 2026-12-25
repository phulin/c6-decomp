#include <memory>

namespace Localization {

enum LogTypes { LOG_MESSAGE, LOG_WARNING, LOG_ERROR };

class ILocalizationLogger {
public:
    virtual ~ILocalizationLogger() {}
    virtual void Log(const char* message, LogTypes type) = 0;
};

} // namespace Localization

std::unique_ptr<Localization::ILocalizationLogger> s_pkLogger;

namespace Localization {

// Linux Civ6 VA 0x3bddac0
void SetLogger(ILocalizationLogger* logger) {
    s_pkLogger.reset();
    if (logger) s_pkLogger.reset(logger);
}

// Linux Civ6 VA 0x3bddb10
void LogMessage(const char* message) {
    if (s_pkLogger) s_pkLogger->Log(message, LOG_MESSAGE);
}

// Linux Civ6 VA 0x3bddb40
void LogWarning(const char* message) {
    if (s_pkLogger) s_pkLogger->Log(message, LOG_WARNING);
}

// Linux Civ6 VA 0x3bddb70
void LogError(const char* message) {
    if (s_pkLogger) s_pkLogger->Log(message, LOG_ERROR);
}

} // namespace Localization

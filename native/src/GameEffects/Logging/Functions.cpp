#include "GameEffects/Logging/Functions.hpp"

// Linux XP2 .data 0x3bffc60
static GameEffects::Logging::LogPriority s_LogPriority = GameEffects::Logging::LogPriority::Diagnostic;

namespace GameEffects::Logging {

// Linux XP2 RVA 0x2329580
LogPriority GetLogPriority() {
    return s_LogPriority;
}

// Linux XP2 RVA 0x232ea90
void SetLogPriority(LogPriority priority) {
    s_LogPriority = priority;
}

} // namespace GameEffects::Logging

#include "GameEffects/Logging/Functions.hpp"

#include <sstream>

// Linux XP2 .data 0x3bffc60
static GameEffects::Logging::LogPriority s_LogPriority = GameEffects::Logging::LogPriority::Diagnostic;

namespace GameEffects::Logging {

// Linux XP2 RVA 0x2329580
LogPriority GetLogPriority() {
    return s_LogPriority;
}

// Linux XP2 RVA 0x232b7f0
void AttachingModifierWithStatePostReconcile(const std::string& modifier,
                                             const ModifierDefinitionReference&,
                                             uint before_count, uint after_count) {
    if (GetLogPriority() >= LogPriority::Normal && before_count != after_count) {
        std::stringstream message;
        message << "Modifier <" << modifier
                << "> subject count changed after updating from collection during load state. Was "
                << before_count << ", Now " << after_count << ".";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232ea90
void SetLogPriority(LogPriority priority) {
    s_LogPriority = priority;
}

} // namespace GameEffects::Logging

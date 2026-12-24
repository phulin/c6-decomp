#include "GameCore/Game/Instance.hpp"
#include "Platform/String.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Context/Globals.hpp"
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

namespace GameEffects::Logging {

// Linux XP2 RVA 0x2329590
void LogMessage(const std::string& message) {
    if (GetLogPriority() < LogPriority::Detailed) return;
    if (auto* log = GameCore::Context::Globals::GetLogging()->GetLogFile(0xc95e0bc4u))
        log->Message("[Turn: %i] %s", GetCurrentGameTurn(), message.c_str());
}

// Linux XP2 RVA 0x2329790
void LogWarning(const std::string& warning) {
    if (GetLogPriority() < LogPriority::Detailed) return;
    if (auto* log = GameCore::Context::Globals::GetLogging()->GetLogFile(0xc95e0bc4u))
        log->Message("[Turn: %i] Warning: %s", GetCurrentGameTurn(), warning.c_str());
}

// Linux XP2 RVA 0x2329cb0
void CannotFindModifierDefinition(const std::string& modifierId) {
    if (GetLogPriority() > LogPriority::Quiet) {
        std::stringstream message;
        message << "Cannot find entry for Modifier <" << modifierId << ">.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x232a140
void CannotFindRequirementDefinition(const std::string& requirementId) {
    if (GetLogPriority() > LogPriority::Quiet) {
        std::stringstream message;
        message << "Cannot find entry for Requirement <" << requirementId << ">.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x232a5d0
void CannotFindRequirementSetDefinition(const std::string& requirementSetId) {
    if (GetLogPriority() > LogPriority::Quiet) {
        std::stringstream message;
        message << "Cannot find entry for RequirementSet Definition <" << requirementSetId << ">.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x232c3d0
void ObjectDoesNotSupportInterface(const std::string& object, const ModifierObjectTypeId& guid) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        char text[64] = {};
        Platform::sprintf(text, "{%08lX-%04hX-%04hX-%02hhX%02hhX-%02hhX%02hhX%02hhX%02hhX%02hhX%02hhX}", guid.data1,
                          guid.data2, guid.data3, guid.data4[0], guid.data4[1], guid.data4[2], guid.data4[3],
                          guid.data4[4], guid.data4[5], guid.data4[6], guid.data4[7]);
        message << "Object <" << object << "> does not support interface <" << text << ">.";
        LogWarning(message.str());
    }
}

} // namespace GameEffects::Logging

namespace GameEffects::Logging {

// Linux XP2 RVA 0x2329300
int GetCurrentGameTurn() {
    const auto* game = GameCore::Context::Globals::GetGame();
    return game ? game->GetCurrentGameTurn() : -1;
}

} // namespace GameEffects::Logging

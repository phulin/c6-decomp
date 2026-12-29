#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "CivTech/Libs/Platform/Common/Platform_String.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include <cstdio>
#include <sstream>

// Linux XP2 .data 0x3bffc60
static GameEffects::Logging::LogPriority s_LogPriority = GameEffects::Logging::LogPriority::Diagnostic;

namespace GameEffects::Logging {

// Linux XP2 RVA 0x2328a90
void Initialize() {
#ifndef C6_HEADLESS
    auto* logging = GameCore::Context::Globals::GetLogging();
    logging->SetLogFileName(0xc95e0bc4u, L"GameEffects.log", 5, nullptr);
    s_LogPriority = static_cast<LogPriority>(logging->GetTypeLevel(0xc95e0bc4u));
#endif
}

// Linux XP2 RVA 0x2329580
LogPriority GetLogPriority() {
#ifdef C6_HEADLESS  // The harness prints warnings and writes no log
    return LogPriority::Minimal;
#else
    return s_LogPriority;
#endif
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

// Linux XP2 RVA 0x232ea20
void LogError(const std::string& error) {
#ifdef C6_HEADLESS
    std::fprintf(stderr, "GameEffects: %s\n", error.c_str());
    return;
#endif
    if (GetLogPriority() < LogPriority::Detailed) return;
    if (auto* log = GameCore::Context::Globals::GetLogging()->GetLogFile(0xc95e0bc4u))
        log->Message("[Turn: %i] Error: %s", GetCurrentGameTurn(), error.c_str());
}

// Linux XP2 RVA 0x232ea90
void SetLogPriority(LogPriority priority) {
    s_LogPriority = priority;
}

// Linux XP2 RVA 0x232eaa0
bool IsEnabled() {
    return GetLogPriority() != LogPriority::Quiet;
}

// Linux XP2 RVA 0x2329590
void LogMessage(const std::string& message) {
    if (GetLogPriority() < LogPriority::Detailed) return;
    if (auto* log = GameCore::Context::Globals::GetLogging()->GetLogFile(0xc95e0bc4u))
        log->Message("[Turn: %i] %s", GetCurrentGameTurn(), message.c_str());
}

// Linux XP2 RVA 0x2329cb0
void CannotFindModifierDefinition(const std::string& modifierId) {
    if (GetLogPriority() >= LogPriority::Minimal) {
        std::stringstream message;
        message << "Cannot find entry for Modifier <" << modifierId << ">.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x232a140
void CannotFindRequirementDefinition(const std::string& requirementId) {
    if (GetLogPriority() >= LogPriority::Minimal) {
        std::stringstream message;
        message << "Cannot find entry for Requirement <" << requirementId << ">.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x232a5d0
void CannotFindRequirementSetDefinition(const std::string& requirementSetId) {
    if (GetLogPriority() >= LogPriority::Minimal) {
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

// Linux XP2 RVA 0x2329300
int GetCurrentGameTurn() {
    const auto* game = GameCore::Context::Globals::GetGame();
    return game ? game->GetCurrentGameTurn() : -1;
}

} // namespace GameEffects::Logging

// Messages for GameEffects.log about definitions, modifiers and requirements.
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"

namespace GameEffects::Logging {

static const char* const TypeNameQuery = "select Type from Types where Hash = ? LIMIT 1";

// Linux XP2 RVA 0x2329320
void LogTypeInfo(int typeId) {
    if (GetLogPriority() < LogPriority::Diagnostic) return;
    if (auto* pDB = GameCore::Context::Globals::GetContext()->GetGameplayDatabase()) {
        Database::QueryPtr pQuery(pDB->Query(TypeNameQuery, -1));
        if (!pQuery) return;
        pQuery->Bind(1, typeId);
        if (pQuery->Step()) {
            std::stringstream message;
            message << "\tType - " << pQuery->GetText(0);
            LogMessage(message.str());
        } else {
            LogMessage("\tCould not find modifier in Database Types table!");
        }
        pQuery->Reset();
    }
}

// Linux XP2 RVA 0x2329600
void TypeNotInTypesTable(const std::string& type) {
    if (GetLogPriority() >= LogPriority::Minimal) {
        std::stringstream message;
        message << "<" << type << "> is missing from the Types table.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x2329800
void TypeIsNotExpectedKind(const std::string& type, const std::string& kind) {
    if (GetLogPriority() >= LogPriority::Minimal) {
        std::stringstream message;
        message << "Expected <" << type << "> to be of kind <" << kind << ">.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x23299b0
void ErrorLoadingModifierDefinitions() {
    if (GetLogPriority() >= LogPriority::Minimal) {
        std::stringstream message;
        message << "There was an error loading modifier definitions.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x2329b20
void LoadedModifierDefinitions(uint count) {
    if (GetLogPriority() >= LogPriority::Minimal) {
        std::stringstream message;
        message << "Loaded " << count << " modifier definitions.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x2329e40
void ErrorLoadingRequirementDefinitions() {
    if (GetLogPriority() >= LogPriority::Minimal) {
        std::stringstream message;
        message << "There was an error loading Requirement definitions.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x2329fb0
void LoadedRequirementDefinitions(uint count) {
    if (GetLogPriority() >= LogPriority::Minimal) {
        std::stringstream message;
        message << "Loaded " << count << " Requirement definitions.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232a2d0
void ErrorLoadingRequirementSetDefinitions() {
    if (GetLogPriority() >= LogPriority::Minimal) {
        std::stringstream message;
        message << "There was an error loading RequirementSet definitions.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x232a440
void LoadedRequirementSetDefinitions(uint count) {
    if (GetLogPriority() >= LogPriority::Minimal) {
        std::stringstream message;
        message << "Loaded " << count << " RequirementSet definitions.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232a760
void FailedToCreateRequirement(const RequirementDefinitionReference& definition, const std::string& object,
                               const std::string& reason) {
    if (GetLogPriority() >= LogPriority::Minimal) {
        std::stringstream message;
        message << "Failed to create Requirement <" << definition->GetId() << "> to <" << object << "> because <" << reason
                << ">.";
        LogWarning(message.str());
        if (GetLogPriority() >= LogPriority::Diagnostic) {
            const auto& arguments = definition->GetArguments();
            if (arguments.size() != 0) {
                LogMessage("Arguments:");
                for (const auto& argument : arguments) {
                    message.str(std::string());
                    message.clear();
                    message << argument.Name << ": " << argument.Value;
                    LogMessage(message.str());
                }
            }
        }
    }
}

// Linux XP2 RVA 0x232aa50
void FailedToCreateRequirementSet(const RequirementSetDefinitionReference& definition, const std::string& object,
                                  const std::string& reason) {
    if (GetLogPriority() >= LogPriority::Minimal) {
        std::stringstream message;
        message << "Failed to create RequirementSet <" << definition->GetId() << "> to <" << object << "> because <" << reason
                << ">.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x232ac30
void ModifierIsInvalid(const ModifierDefinitionReference& modifierDefinition, const std::string& reason) {
    if (GetLogPriority() >= LogPriority::Minimal) {
        std::stringstream message;
        message << "<" << modifierDefinition->GetId() << "> is invalid because <" << reason << ">.";
        LogWarning(message.str());
        if (GetLogPriority() >= LogPriority::Diagnostic) {
            const auto& arguments = modifierDefinition->GetArguments();
            if (arguments.size() != 0) {
                LogMessage("Arguments:");
                for (const auto& argument : arguments) {
                    message.str(std::string());
                    message.clear();
                    message << argument.Name << ": " << argument.Value;
                    LogMessage(message.str());
                }
            }
        }
    }
}

// Linux XP2 RVA 0x232af00
void FailedToAttachModifier(const ModifierDefinitionReference& modifierDefinition, const std::string& object,
                            const std::string& reason) {
    if (GetLogPriority() >= LogPriority::Minimal) {
        std::stringstream message;
        message << "Failed to Attach Modifier <" << modifierDefinition->GetId() << "> to <" << object << "> because <" << reason
                << ">.";
        LogWarning(message.str());
        if (GetLogPriority() >= LogPriority::Diagnostic) {
            const auto& arguments = modifierDefinition->GetArguments();
            if (arguments.size() != 0) {
                LogMessage("Arguments:");
                for (const auto& argument : arguments) {
                    message.str(std::string());
                    message.clear();
                    message << argument.Name << ": " << argument.Value;
                    LogMessage(message.str());
                }
            }
        }
    }
}

// Linux XP2 RVA 0x232b1f0
void AttachingModifier(const std::string& modifier, const ModifierDefinitionReference& modifierDefinition,
                       const std::string& object) {
    if (GetLogPriority() >= LogPriority::Normal) {
        std::stringstream message;
        message << "Attaching Modifier <" << modifier << "> to <" << object << ">.";
        LogMessage(message.str());
        if (GetLogPriority() >= LogPriority::Diagnostic) {
            const auto& arguments = modifierDefinition->GetArguments();
            if (arguments.size() != 0) {
                LogMessage("Arguments:");
                for (const auto& argument : arguments) {
                    message.str(std::string());
                    message.clear();
                    message << argument.Name << ": " << argument.Value;
                    LogMessage(message.str());
                }
            }
        }
    }
}

// Linux XP2 RVA 0x232b4c0
void AttachingModifierWithState(const std::string& modifier, const ModifierDefinitionReference& modifierDefinition,
                                const std::string& object, uint subject_count, bool activated, bool wasActivated) {
    if (GetLogPriority() >= LogPriority::Normal) {
        std::stringstream message;
        message << "Attaching Modifier <" << modifier << "> to <" << object << ">. Affecting " << subject_count
                << " objects.  Activated - " << activated << " Was Activated - " << wasActivated;
        LogMessage(message.str());
        if (GetLogPriority() >= LogPriority::Diagnostic) {
            const auto& arguments = modifierDefinition->GetArguments();
            if (arguments.size() != 0) {
                LogMessage("Arguments:");
                for (const auto& argument : arguments) {
                    message.str(std::string());
                    message.clear();
                    message << argument.Name << ": " << argument.Value;
                    LogMessage(message.str());
                }
            }
        }
    }
}

// Linux XP2 RVA 0x232b9d0
void DetachingModifier(const std::string& modifier, const std::string& object) {
    if (GetLogPriority() >= LogPriority::Normal) {
        std::stringstream message;
        message << "Detaching Modifier <" << modifier << "> from <" << object << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232bb80
void ActivatingModifier(const std::string& modifier) {
    if (GetLogPriority() >= LogPriority::Normal) {
        std::stringstream message;
        message << "Activating Modifier <" << modifier << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232bd10
void DeactivatingModifier(const std::string& modifier) {
    if (GetLogPriority() >= LogPriority::Normal) {
        std::stringstream message;
        message << "Deactivating Modifier <" << modifier << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232bea0
void ModifierItems(const std::string& modifier, int total, int met) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Modifier <" << modifier << "> Collection Count (met/total): " << met << "/" << total << ".";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232c070
void ApplyingEffect(const std::string& modifier, const std::string& object) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Applying effect from <" << modifier << "> to <" << object << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232c220
void FailedToApplyEffect(const std::string& modifier, const std::string& object) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Failed to apply effect from <" << modifier << "> to <" << object << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232c5f0
void ApplyingEffectToFailedSubject(const std::string& modifier, const std::string& object) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Applying effect from <" << modifier << "> to failed subject <" << object << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232c7a0
void FailedToApplyEffectToFailedSubject(const std::string& modifier, const std::string& object) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Failed to apply effect from <" << modifier << "> to failed subject <" << object << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232c950
void RemovingEffect(const std::string& modifier, const std::string& object) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Removing effect of <" << modifier << "> from <" << object << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232cb00
void FailedToRemoveEffect(const std::string& modifier, const std::string& object) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Failed to remove effect of <" << modifier << "> from <" << object << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232ccb0
void SavedModifierDiffersFromMostRecent(const std::string& modifier) {
    if (GetLogPriority() >= LogPriority::Minimal) {
        std::stringstream message;
        message << "A saved modifier <" << modifier << "> differs from the most recent.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x232ce40
void SavedModifierNoLongerExists(const std::string& modifier) {
    if (GetLogPriority() >= LogPriority::Minimal) {
        std::stringstream message;
        message << "A saved modifier <" << modifier << "> no longer exists!";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x232cfd0
void CreatedRequirementSet(const IRequirementSet* requirementSet, const IModifierObject* context, const IModifierObject* subject) {
    if (GetLogPriority() >= LogPriority::Diagnostic) {
        std::stringstream message;
        const std::string contextName = context ? context->ToString() : "null";
        message << "Created Requirement Set <" << requirementSet->ToString() << "> with Context <" << contextName << "> and Subject <"
                << subject->ToString() << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232d230
void CreatedRequirement(const IRequirement* requirement, const IModifierObject* context, const IModifierObject* subject) {
    if (GetLogPriority() >= LogPriority::Diagnostic) {
        std::stringstream message;
        const std::string contextName = context ? context->ToString() : "null";
        message << "Created Requirement <" << requirement->ToString() << "> with Context <" << contextName << "> and Subject <"
                << subject->ToString() << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232d490
void RegisteringCollection(CollectionTypeId collectionId) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Registering Collection <" << collectionId << ">.";
        LogMessage(message.str());
        LogTypeInfo(collectionId);
    }
}

// Linux XP2 RVA 0x232d620
void RegisteringEffect(EffectTypeId effectId) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Registering Effect <" << effectId << ">.";
        LogMessage(message.str());
        LogTypeInfo(effectId);
    }
}

// Linux XP2 RVA 0x232d7b0
void RegisteringModifier(ModifierTypeId modifierTypeId) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Registering Modifier <" << modifierTypeId << ">.";
        LogMessage(message.str());
        LogTypeInfo(modifierTypeId);
    }
}

// Linux XP2 RVA 0x232d940
void RegisteringRequirement(RequirementTypeId typeId) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Registering Requirement <" << typeId << ">.";
        LogMessage(message.str());
        LogTypeInfo(typeId);
    }
}

// Linux XP2 RVA 0x232dad0
void RegisteringRequirementSet(RequirementSetTypeId typeId) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Registering RequirementSet <" << typeId << ">.";
        LogMessage(message.str());
        LogTypeInfo(typeId);
    }
}

// Linux XP2 RVA 0x232dc60
void DuplicateRequirementDefinition(IRequirementDefinition* a, IRequirementDefinition* b) {
    if (GetLogPriority() >= LogPriority::Normal) {
        std::stringstream message;
        message << "Requirement <" << a->GetId() << "> is a duplicate of <" << b->GetId() << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232de30
void DuplicateRequirementSetDefinition(IRequirementSetDefinition* a, IRequirementSetDefinition* b) {
    if (GetLogPriority() >= LogPriority::Normal) {
        std::stringstream message;
        message << "Requirement Set <" << a->GetId() << "> is a duplicate of <" << b->GetId() << ">.";
        LogMessage(message.str());
    }
}

// Linux XP2 RVA 0x232e000
void FailedToRegisterDynamicModifier(ModifierTypeId modifierTypeId, CollectionTypeId collectionTypeId,
                                     EffectTypeId effectTypeId) {
    if (GetLogPriority() < LogPriority::Normal) return;

    std::stringstream message;
    message << "Could not register dynamic modifier <" << modifierTypeId << ">.";
    LogWarning(message.str());

    if (GetLogPriority() < LogPriority::Diagnostic) return;
    if (auto* pDB = GameCore::Context::Globals::GetContext()->GetGameplayDatabase()) {
        Database::QueryPtr pQuery(pDB->Query(TypeNameQuery, -1));
        if (!pQuery) return;
        LogMessage("\t-- Details -- ");

        pQuery->Bind(1, static_cast<int>(modifierTypeId));
        if (pQuery->Step()) {
            std::stringstream detail;
            detail << "\t\tModifierType - " << pQuery->GetText(0) << "(" << modifierTypeId << ")";
            LogMessage(detail.str());
        }
        pQuery->Reset();

        pQuery->Bind(1, static_cast<int>(collectionTypeId));
        if (pQuery->Step()) {
            std::stringstream detail;
            detail << "\t\tCollectionType - " << pQuery->GetText(0) << "(" << collectionTypeId << ")";
            LogMessage(detail.str());
        }
        pQuery->Reset();

        pQuery->Bind(1, static_cast<int>(effectTypeId));
        if (pQuery->Step()) {
            std::stringstream detail;
            detail << "\t\tEffectType - " << pQuery->GetText(0) << "(" << effectTypeId << ")";
            LogMessage(detail.str());
        }
        pQuery->Reset();

        LogMessage("\t-- End Details -- ");
    }
}

// Linux XP2 RVA 0x232e700
void FailedToBuildFactoryMissingCollection(CollectionTypeId collectionId) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Could not build a modifier factory because the collection <";
        message << collectionId;
        message << "> doesn't exist.";
        LogWarning(message.str());
    }
}

// Linux XP2 RVA 0x232e890
void FailedToBuildFactoryMissingEffect(EffectTypeId effectId) {
    if (GetLogPriority() >= LogPriority::Detailed) {
        std::stringstream message;
        message << "Could not build a modifier factory because the effect <";
        message << effectId;
        message << "> doesn't exist.";
        LogWarning(message.str());
    }
}

void LogWarning(const std::string& warning) {
#ifdef C6_HEADLESS
    std::fprintf(stderr, "GameEffects: %s\n", warning.c_str());
    return;
#endif
    if (GetLogPriority() < LogPriority::Detailed) return;
    if (auto* log = GameCore::Context::Globals::GetLogging()->GetLogFile(0xc95e0bc4u))
        log->Message("[Turn: %i] Warning: %s", GetCurrentGameTurn(), warning.c_str());
}

} // namespace GameEffects::Logging

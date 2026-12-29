#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IRequirement; }
namespace GameEffects { class IRequirementDefinition; }
namespace GameEffects { class IRequirementSet; }
namespace GameEffects { class IRequirementSetDefinition; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Logging.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameEffects::Logging {

// XP2 declaration 0x232bb80
void ActivatingModifier(const std::string & modifier);
// XP2 declaration 0x232c070
void ApplyingEffect(const std::string & modifier, const std::string & object);
// XP2 declaration 0x232c5f0
void ApplyingEffectToFailedSubject(const std::string & modifier, const std::string & object);
// XP2 declaration 0x232b1f0
void AttachingModifier(const std::string & modifier, const GameEffects::ModifierDefinitionReference & modifierDefinition, const std::string & object);
// XP2 declaration 0x232b4c0
void AttachingModifierWithState(const std::string & modifier, const GameEffects::ModifierDefinitionReference & modifierDefinition, const std::string & object, uint subject_count, bool activated, bool wasActivated);
// XP2 declaration 0x232b7f0
void AttachingModifierWithStatePostReconcile(const std::string & modifier, const GameEffects::ModifierDefinitionReference & modifierDefinition, uint before_count, uint after_count);
// XP2 declaration 0x2329cb0
void CannotFindModifierDefinition(const std::string & modifierId);
// XP2 declaration 0x232a140
void CannotFindRequirementDefinition(const std::string & requirementId);
// XP2 declaration 0x232a5d0
void CannotFindRequirementSetDefinition(const std::string & requirementSetId);
// XP2 declaration 0x232d230
void CreatedRequirement(const GameEffects::IRequirement * requirement, const GameEffects::IModifierObject * context, const GameEffects::IModifierObject * subject);
// XP2 declaration 0x232cfd0
void CreatedRequirementSet(const GameEffects::IRequirementSet * requirementSet, const GameEffects::IModifierObject * context, const GameEffects::IModifierObject * subject);
// XP2 declaration 0x232bd10
void DeactivatingModifier(const std::string & modifier);
// XP2 declaration 0x232b9d0
void DetachingModifier(const std::string & modifier, const std::string & object);
// XP2 declaration 0x232dc60
void DuplicateRequirementDefinition(GameEffects::IRequirementDefinition * a, GameEffects::IRequirementDefinition * b);
// XP2 declaration 0x232de30
void DuplicateRequirementSetDefinition(GameEffects::IRequirementSetDefinition * a, GameEffects::IRequirementSetDefinition * b);
// XP2 declaration 0x23299b0
void ErrorLoadingModifierDefinitions();
// XP2 declaration 0x2329e40
void ErrorLoadingRequirementDefinitions();
// XP2 declaration 0x232a2d0
void ErrorLoadingRequirementSetDefinitions();
// XP2 declaration 0x232c220
void FailedToApplyEffect(const std::string & modifier, const std::string & object);
// XP2 declaration 0x232c7a0
void FailedToApplyEffectToFailedSubject(const std::string & modifier, const std::string & object);
// XP2 declaration 0x232af00
void FailedToAttachModifier(const GameEffects::ModifierDefinitionReference & modifierDefinition, const std::string & object, const std::string & reason);
// XP2 declaration 0x232e700
void FailedToBuildFactoryMissingCollection(GameEffects::CollectionTypeId collectionId);
// XP2 declaration 0x232e890
void FailedToBuildFactoryMissingEffect(GameEffects::EffectTypeId effectId);
// XP2 declaration 0x232a760
void FailedToCreateRequirement(const GameEffects::RequirementDefinitionReference & definition, const std::string & object, const std::string & reason);
// XP2 declaration 0x232aa50
void FailedToCreateRequirementSet(const GameEffects::RequirementSetDefinitionReference & definition, const std::string & object, const std::string & reason);
// XP2 declaration 0x232e000
void FailedToRegisterDynamicModifier(GameEffects::ModifierTypeId modifierTypeId, GameEffects::CollectionTypeId collectionTypeId, GameEffects::EffectTypeId effectTypeId);
// XP2 declaration 0x232cb00
void FailedToRemoveEffect(const std::string & modifier, const std::string & object);
// XP2 declaration 0x2329300
int GetCurrentGameTurn();
// XP2 declaration 0x2329580
GameEffects::Logging::LogPriority GetLogPriority();
// XP2 declaration 0x2328a90
void Initialize();
// XP2 declaration 0x232eaa0
bool IsEnabled();
// XP2 declaration 0x2329b20
void LoadedModifierDefinitions(unsigned int count);
// XP2 declaration 0x2329fb0
void LoadedRequirementDefinitions(unsigned int count);
// XP2 declaration 0x232a440
void LoadedRequirementSetDefinitions(unsigned int count);
// XP2 declaration 0x232ea20
void LogError(const std::string & error);
// XP2 declaration 0x2329590
void LogMessage(const std::string & message);
// XP2 declaration 0x2329320
void LogTypeInfo(int typeId);
// XP2 declaration 0x2329790
void LogWarning(const std::string & warning);
// XP2 declaration 0x232ac30
void ModifierIsInvalid(const GameEffects::ModifierDefinitionReference & modifierDefinition, const std::string & reason);
// XP2 declaration 0x232bea0
void ModifierItems(const std::string & modifier, int total, int met);
// XP2 declaration 0x232c3d0
void ObjectDoesNotSupportInterface(const std::string & object, const GameEffects::ModifierObjectTypeId & guid);
// XP2 declaration 0x232d490
void RegisteringCollection(GameEffects::CollectionTypeId collectionId);
// XP2 declaration 0x232d620
void RegisteringEffect(GameEffects::EffectTypeId effectId);
// XP2 declaration 0x232d7b0
void RegisteringModifier(GameEffects::ModifierTypeId modifierTypeId);
// XP2 declaration 0x232d940
void RegisteringRequirement(GameEffects::RequirementTypeId typeId);
// XP2 declaration 0x232dad0
void RegisteringRequirementSet(GameEffects::RequirementSetTypeId typeId);
// XP2 declaration 0x232c950
void RemovingEffect(const std::string & modifier, const std::string & object);
// XP2 declaration 0x232ccb0
void SavedModifierDiffersFromMostRecent(const std::string & modifier);
// XP2 declaration 0x232ce40
void SavedModifierNoLongerExists(const std::string & modifier);
// XP2 declaration 0x232ea90
void SetLogPriority(GameEffects::Logging::LogPriority priority);
// XP2 declaration 0x2329800
void TypeIsNotExpectedKind(const std::string & typeName, const std::string & kindName);
// XP2 declaration 0x2329600
void TypeNotInTypesTable(const std::string & typeName);

} // namespace GameEffects::Logging

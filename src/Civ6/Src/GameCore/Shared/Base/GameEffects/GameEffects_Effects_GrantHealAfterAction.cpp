#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantHealAfterAction.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/GrantHealAfterAction.cpp.h"

// Linux XP2 RVA 0x236ba00
bool GameEffects::Effects::GrantHealAfterAction::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236b9a0
const char * GrantHealAfterAction::GetTypeName() { return "EFFECT_GRANT_HEAL_AFTER_ACTION"; }

// Linux XP2 RVA 0x236b9b0
void GrantHealAfterAction::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction>> autoregGrantHealAfterAction;
}

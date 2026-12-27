#include "GameEffects/Effects/GrantHealAfterAction.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantHealAfterAction.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantHealAfterAction>> autoregGrantHealAfterAction;
}

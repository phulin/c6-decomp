#include "GameEffects/Effects/AdjustUnitBypassCombatUnit.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitBypassCombatUnit.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355950
const char * AdjustUnitBypassCombatUnit::GetTypeName() { return "EFFECT_ADJUST_UNIT_BYPASS_COMBAT_UNIT"; }

// Linux XP2 RVA 0x2355960
void AdjustUnitBypassCombatUnit::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2355970
bool AdjustUnitBypassCombatUnit::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Bypass = args.GetBooleanValue("Bypass", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitBypassCombatUnit.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassCombatUnit>> autoregAdjustUnitBypassCombatUnit;
}

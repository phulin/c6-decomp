#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/Effects/AdjustUnitBypassWalls.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitBypassWalls.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355a40
const char * AdjustUnitBypassWalls::GetTypeName() { return "EFFECT_ADJUST_UNIT_BYPASS_WALLS"; }

// Linux XP2 RVA 0x2355a50
void AdjustUnitBypassWalls::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355a60
bool AdjustUnitBypassWalls::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x2355ac0
bool AdjustUnitBypassWalls::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetBypassWalls(m_Enable);
    return true;
}

// Linux XP2 RVA 0x2355ae0
bool AdjustUnitBypassWalls::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetBypassWalls(!m_Enable);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitBypassWalls.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitBypassWalls>> autoregAdjustUnitBypassWalls;
}

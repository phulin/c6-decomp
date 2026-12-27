#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/Effects/AdjustUnitEnableWallAttack.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitEnableWallAttack.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2356e00
const char * AdjustUnitEnableWallAttack::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK"; }

// Linux XP2 RVA 0x2356e10
void AdjustUnitEnableWallAttack::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2356e20
bool AdjustUnitEnableWallAttack::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x2356ec0
bool AdjustUnitEnableWallAttack::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetEnableWallAttack(!m_Enable);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitEnableWallAttack.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttack>> autoregAdjustUnitEnableWallAttack;
}

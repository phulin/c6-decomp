#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitAntiAirStrength.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitAntiAirStrength.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d77b0
const char * AdjustUnitAntiAirStrength::GetTypeName() { return "EFFECT_ADJUST_UNIT_ANTI_AIR_STRENGTH"; }

// Linux XP2 RVA 0x23d77c0
void AdjustUnitAntiAirStrength::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d77d0
bool AdjustUnitAntiAirStrength::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d7850
bool AdjustUnitAntiAirStrength::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeAntiAirStrengthModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d7870
bool AdjustUnitAntiAirStrength::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeAntiAirStrengthModifier(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitAntiAirStrength.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAntiAirStrength>> autoregAdjustUnitAntiAirStrength;
}

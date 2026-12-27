#include "FixedPointT.inl"
#include "GameCore/City/Combat.hpp"
#include "GameEffects/Effects/AdjustCityCombatBonus.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityCombatBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2c70
const char * AdjustCityCombatBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23a2c80
void AdjustCityCombatBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a2c90
bool AdjustCityCombatBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a2d10
bool AdjustCityCombatBonus::Apply(GameEffects::CityReference object) {
    object->EditCombat().ChangeCityCombatBonus(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2d30
bool AdjustCityCombatBonus::Remove(GameEffects::CityReference object) {
    object->EditCombat().ChangeCityCombatBonus(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityCombatBonus.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCombatBonus>> autoregAdjustCityCombatBonus;
}

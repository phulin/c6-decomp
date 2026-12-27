#include "FixedPointT.inl"
#include "GameCore/City/Combat.hpp"
#include "GameEffects/Effects/AdjustCityAirDefenseBonus.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityAirDefenseBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a24c0
const char * AdjustCityAirDefenseBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_AIR_DEFENSE_BONUS"; }

// Linux XP2 RVA 0x23a24d0
void AdjustCityAirDefenseBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a24e0
bool AdjustCityAirDefenseBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a2560
bool AdjustCityAirDefenseBonus::Apply(GameEffects::CityReference object) {
    object->EditCombat().ChangeAntiAirDefenseBonus(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2580
bool AdjustCityAirDefenseBonus::Remove(GameEffects::CityReference object) {
    object->EditCombat().ChangeAntiAirDefenseBonus(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityAirDefenseBonus.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAirDefenseBonus>> autoregAdjustCityAirDefenseBonus;
}

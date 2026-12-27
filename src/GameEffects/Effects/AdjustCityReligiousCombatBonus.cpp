#include "FixedPointT.inl"
#include "GameCore/City/Religion.hpp"
#include "GameEffects/Effects/AdjustCityReligiousCombatBonus.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityReligiousCombatBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a37e0
const char * AdjustCityReligiousCombatBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGIOUS_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23a37f0
void AdjustCityReligiousCombatBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a3800
bool AdjustCityReligiousCombatBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a3880
bool AdjustCityReligiousCombatBonus::Apply(GameEffects::CityReference object) {
    object->EditReligion().ChangeReligiousCombatBonus(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a38a0
bool AdjustCityReligiousCombatBonus::Remove(GameEffects::CityReference object) {
    object->EditReligion().ChangeReligiousCombatBonus(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityReligiousCombatBonus.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousCombatBonus>> autoregAdjustCityReligiousCombatBonus;
}

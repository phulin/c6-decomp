#include "FixedPointT.inl"
#include "GameCore/City/Combat.hpp"
#include "GameEffects/Effects/AdjustCityRangedStrike.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityRangedStrike.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23478a0
const char * AdjustCityRangedStrike::GetTypeName() { return "EFFECT_ADJUST_CITY_RANGED_STRIKE"; }

// Linux XP2 RVA 0x23478b0
void AdjustCityRangedStrike::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23478c0
bool AdjustCityRangedStrike::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2347940
bool AdjustCityRangedStrike::Apply(GameEffects::CityReference object) {
    object->EditCombat().ChangeRangedStrikeStrengthModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2347960
bool AdjustCityRangedStrike::Remove(GameEffects::CityReference object) {
    object->EditCombat().ChangeRangedStrikeStrengthModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityRangedStrike.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityRangedStrike>> autoregAdjustCityRangedStrike;
}

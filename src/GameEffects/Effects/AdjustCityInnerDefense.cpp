#include "FixedPointT.inl"
#include "GameCore/City/Combat.hpp"
#include "GameEffects/Effects/AdjustCityInnerDefense.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityInnerDefense.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2347170
const char * AdjustCityInnerDefense::GetTypeName() { return "EFFECT_ADJUST_CITY_INNER_DEFENSE"; }

// Linux XP2 RVA 0x2347180
void AdjustCityInnerDefense::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2347190
bool AdjustCityInnerDefense::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2347210
bool AdjustCityInnerDefense::Apply(GameEffects::CityReference object) {
    object->EditCombat().ChangeInnerDefenseStrengthModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2347230
bool AdjustCityInnerDefense::Remove(GameEffects::CityReference object) {
    object->EditCombat().ChangeInnerDefenseStrengthModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityInnerDefense.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityInnerDefense>> autoregAdjustCityInnerDefense;
}

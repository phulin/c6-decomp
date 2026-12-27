#include "FixedPointT.inl"
#include "GameCore/City/Combat.hpp"
#include "GameEffects/Effects/AdjustCityHitPoints.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityHitPoints.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23437e0
const char * AdjustCityHitPoints::GetTypeName() { return "EFFECT_ADJUST_CITY_HIT_POINTS"; }

// Linux XP2 RVA 0x23437f0
void AdjustCityHitPoints::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2343800
bool AdjustCityHitPoints::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2343880
bool AdjustCityHitPoints::Apply(GameEffects::CityReference object) {
    object->EditCombat().ChangeHitPointsModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23438a0
bool AdjustCityHitPoints::Remove(GameEffects::CityReference object) {
    object->EditCombat().ChangeHitPointsModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityHitPoints.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityHitPoints>> autoregAdjustCityHitPoints;
}

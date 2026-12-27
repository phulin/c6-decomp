#include "FixedPointT.inl"
#include "GameCore/City/Combat.hpp"
#include "GameEffects/Effects/AdjustCityOuterDefense.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityOuterDefense.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2347250
const char * AdjustCityOuterDefense::GetTypeName() { return "EFFECT_ADJUST_CITY_OUTER_DEFENSE"; }

// Linux XP2 RVA 0x2347260
void AdjustCityOuterDefense::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2347270
bool AdjustCityOuterDefense::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23472f0
bool AdjustCityOuterDefense::Apply(GameEffects::CityReference object) {
    object->EditCombat().ChangeOuterDefenseStrengthModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2347310
bool AdjustCityOuterDefense::Remove(GameEffects::CityReference object) {
    object->EditCombat().ChangeOuterDefenseStrengthModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityOuterDefense.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityOuterDefense>> autoregAdjustCityOuterDefense;
}

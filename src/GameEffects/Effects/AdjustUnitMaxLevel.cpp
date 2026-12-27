#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitMaxLevel.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitMaxLevel.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359600
const char * AdjustUnitMaxLevel::GetTypeName() { return "EFFECT_ADJUST_CITY_UNIT_MAX_LEVEL"; }

// Linux XP2 RVA 0x2359610
void AdjustUnitMaxLevel::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2359620
bool AdjustUnitMaxLevel::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_Amount = arguments.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23596a0
bool AdjustUnitMaxLevel::Apply(GameEffects::CityReference object) {
    object->ChangeMaxUnitLevel(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23596c0
bool AdjustUnitMaxLevel::Remove(GameEffects::CityReference object) {
    object->ChangeMaxUnitLevel(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitMaxLevel.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaxLevel>> autoregAdjustUnitMaxLevel;
}

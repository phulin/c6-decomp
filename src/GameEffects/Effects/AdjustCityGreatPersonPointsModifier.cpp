#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustCityGreatPersonPointsModifier.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityGreatPersonPointsModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2e30
const char * AdjustCityGreatPersonPointsModifier::GetTypeName() { return "EFFECT_ADJUST_CITY_GREAT_PERSON_POINTS_MODIFIER"; }

// Linux XP2 RVA 0x23a2e40
void AdjustCityGreatPersonPointsModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a2e50
bool AdjustCityGreatPersonPointsModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a2ed0
bool AdjustCityGreatPersonPointsModifier::Apply(GameEffects::CityReference object) {
    object->ChangeGreatPersonPointBonusPercent(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2ef0
bool AdjustCityGreatPersonPointsModifier::Remove(GameEffects::CityReference object) {
    object->ChangeGreatPersonPointBonusPercent(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityGreatPersonPointsModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityGreatPersonPointsModifier>> autoregAdjustCityGreatPersonPointsModifier;
}

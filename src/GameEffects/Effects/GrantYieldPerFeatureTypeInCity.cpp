#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantYieldPerFeatureTypeInCity.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/Definition/Feature.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantYieldPerFeatureTypeInCity.cpp.h"

// Linux XP2 RVA 0x236f2d0
bool GameEffects::Effects::GrantYieldPerFeatureTypeInCity::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236f080
const char * GrantYieldPerFeatureTypeInCity::GetTypeName() { return "EFFECT_GRANT_YIELD_PER_FEATURE_IN_CITY"; }

// Linux XP2 RVA 0x236f090
void GrantYieldPerFeatureTypeInCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236f0a0
bool GrantYieldPerFeatureTypeInCity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Feature = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236f190
bool GrantYieldPerFeatureTypeInCity::Apply(GameEffects::CityReference object) {
    GameCore::Player::Instance & player = GameCore::Context::Globals::EditPlayer(object->GetOwner());
    const int numPlots = GameCore::City::CityHexspace::GetNumPlots();
    int matchingFeatures = 0;
    for (int i = 0; i < numPlots; ++i) {
        const GameCore::Map::Plot::Instance * plot = GameCore::City::CityHexspace::GetPlotFromCityIndex(object, i);
        if (plot != nullptr) {
            const GameCore::City::Instance * workingCity =
                GameCore::Context::Globals::GetMap()->GetCityPlots().GetWorkingCity(plot->GetLocation());
            if (workingCity != nullptr && workingCity->GetID() == object->GetID()) {
                matchingFeatures += plot->GetFeatureType() == m_Feature;
            }
        }
    }
    const int amount = matchingFeatures * m_Amount;
    player.GrantYield(m_Yield, GameCore::FixedPoint(amount));
    return true;
}

// Linux XP2 RVA 0x236f2c0
bool GrantYieldPerFeatureTypeInCity::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantYieldPerFeatureTypeInCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>> autoregGrantYieldPerFeatureTypeInCity;
}

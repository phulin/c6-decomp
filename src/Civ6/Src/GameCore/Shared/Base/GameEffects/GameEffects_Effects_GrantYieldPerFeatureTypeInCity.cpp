#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantYieldPerFeatureTypeInCity.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>> autoregGrantYieldPerFeatureTypeInCity;
}

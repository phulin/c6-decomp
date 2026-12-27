#include "FixedPointT.inl"
#include "GameCore/City/Gold.hpp"
#include "GameEffects/Effects/AdjustAllBuildingsPurchaseCost.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustAllBuildingsPurchaseCost.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a17c0
const char * AdjustAllBuildingsPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_ALL_BUILDINGS_PURCHASE_COST"; }

// Linux XP2 RVA 0x23a17d0
void AdjustAllBuildingsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a17e0
bool AdjustAllBuildingsPurchaseCost::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a1860
bool AdjustAllBuildingsPurchaseCost::Apply(GameEffects::CityReference object) {
    const auto & buildings = GameCore::Definitions::GetBuildingDefinitions();
    for (auto it = buildings.begin(), end = buildings.end(); it != end; ++it) {
        const auto index = (*it)->GetCollectionIndex();
        if (index != static_cast<unsigned int>(-1))
            object->EditGold().ChangeBuildingCostModifier(GameCore::BuildingTypes(index), m_iAmount);
    }
    return true;
}

// Linux XP2 RVA 0x23a18e0
bool AdjustAllBuildingsPurchaseCost::Remove(GameEffects::CityReference object) {
    const auto & buildings = GameCore::Definitions::GetBuildingDefinitions();
    for (auto it = buildings.begin(), end = buildings.end(); it != end; ++it) {
        const auto index = (*it)->GetCollectionIndex();
        if (index != static_cast<unsigned int>(-1)) {
            auto & gold = object->EditGold();
            gold.ChangeBuildingCostModifier(
                GameCore::BuildingTypes(index),
                static_cast<int>(0u - static_cast<unsigned int>(m_iAmount)));
        }
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAllBuildingsPurchaseCost.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllBuildingsPurchaseCost>> autoregAdjustAllBuildingsPurchaseCost;
}

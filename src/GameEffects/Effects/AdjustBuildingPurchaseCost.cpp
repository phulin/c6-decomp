#include "FixedPointT.inl"
#include "GameCore/City/Gold.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustBuildingPurchaseCost.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustBuildingPurchaseCost.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2345400
const char * AdjustBuildingPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_BUILDING_PURCHASE_COST"; }

// Linux XP2 RVA 0x2345410
void AdjustBuildingPurchaseCost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2345420
bool AdjustBuildingPurchaseCost::Initialize(const GameEffects::EffectParameters & parameters) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_eBuildingType = GameCore::BuildingTypes(args.GetDefinitionIndex("BuildingType", buildings, -1));
    return true;
}

// Linux XP2 RVA 0x23454f0
bool AdjustBuildingPurchaseCost::Apply(GameEffects::CityReference object) {
    if (object->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) {
        const auto building = GameCore::Context::Globals::GetPlayer(object->GetOwner())
                                  .GetCities().GetBuildBuilding(m_eBuildingType);
        if (building != GameCore::BuildingTypes::NO_BUILDING)
            object->EditGold().ChangeBuildingCostModifier(building, m_iAmount);
    }
    return true;
}

// Linux XP2 RVA 0x2345550
bool AdjustBuildingPurchaseCost::Remove(GameEffects::CityReference object) {
    if (object->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) {
        const auto building = GameCore::Context::Globals::GetPlayer(object->GetOwner())
                                  .GetCities().GetBuildBuilding(m_eBuildingType);
        if (building != GameCore::BuildingTypes::NO_BUILDING)
            object->EditGold().ChangeBuildingCostModifier(
                building, static_cast<int>(0u - static_cast<unsigned int>(m_iAmount)));
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustBuildingPurchaseCost.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingPurchaseCost>> autoregAdjustBuildingPurchaseCost;
}

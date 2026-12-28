#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustBuildingProduction.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustBuildingProduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344f80
const char * AdjustBuildingProduction::GetTypeName() { return "EFFECT_ADJUST_BUILDING_PRODUCTION"; }

// Linux XP2 RVA 0x2344f90
void AdjustBuildingProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2344fa0
bool AdjustBuildingProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_ProductionModifier = args.GetNumericValue("Amount", 0).AsInt();

    std::array<unsigned int, 32> buildings;
    const auto end = args.GetDefinitionIndices("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), buildings);
    m_Buildings.clear();
    m_Buildings.reserve(buildings.size());
    for (auto it = buildings.begin(); it != end; ++it)
        m_Buildings.push_back(GameCore::BuildingTypes(*it));

    std::array<unsigned int, 32> districts;
    const auto last = args.GetDefinitionIndices("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), districts);
    m_Districts.clear();
    m_Districts.reserve(districts.size());
    for (auto it = districts.begin(); last != it; ++it)
        m_Districts.push_back(GameCore::DistrictTypes(*it));
    return true;
}

// Linux XP2 RVA 0x2345150
bool AdjustBuildingProduction::Apply(GameEffects::CityReference city) {
    auto & buildQueue = city->EditBuildQueue();
    auto & player = GameCore::Context::Globals::GetPlayer(city->GetOwner());

    auto district = m_Districts.begin();
    const auto districtEnd = m_Districts.end();
    while (district != districtEnd) {
        if (*district != GameCore::DistrictTypes(-1)) {
            const auto & buildings = GameCore::Definitions::GetBuildingDefinitions();
            auto building = buildings.begin();
            const auto buildingEnd = buildings.end();
            while (building != buildingEnd) {
                const auto * definition = *building;
                if (definition->GetPrereqDistrict() &&
                    definition->GetPrereqDistrictReference()->GetCollectionIndex() ==
                        static_cast<uint32>(*district)) {
                    buildQueue.ChangeProductionModifier(
                        GameCore::BuildingTypes(definition->GetCollectionIndex()), m_ProductionModifier);
                }
                ++building;
            }
        }
        ++district;
    }

    auto building = m_Buildings.begin();
    const auto buildingEnd = m_Buildings.end();
    while (building != buildingEnd) {
        const auto actualBuilding = player.GetCities().GetBuildBuilding(*building);
        if (actualBuilding != GameCore::BuildingTypes(-1))
            buildQueue.ChangeProductionModifier(actualBuilding, m_ProductionModifier);
        ++building;
    }
    return true;
}

// Linux XP2 RVA 0x23452a0
bool AdjustBuildingProduction::Remove(GameEffects::CityReference city) {
    auto & buildQueue = city->EditBuildQueue();
    auto & player = GameCore::Context::Globals::GetPlayer(city->GetOwner());

    auto district = m_Districts.begin();
    const auto districtEnd = m_Districts.end();
    while (district != districtEnd) {
        if (*district != GameCore::DistrictTypes(-1)) {
            const auto & buildings = GameCore::Definitions::GetBuildingDefinitions();
            auto building = buildings.begin();
            const auto buildingEnd = buildings.end();
            while (building != buildingEnd) {
                const auto * definition = *building;
                if (definition->GetPrereqDistrict() &&
                    definition->GetPrereqDistrictReference()->GetCollectionIndex() ==
                        static_cast<uint32>(*district)) {
                    buildQueue.ChangeProductionModifier(
                        GameCore::BuildingTypes(definition->GetCollectionIndex()),
                        static_cast<int>(0u - static_cast<unsigned int>(m_ProductionModifier)));
                }
                ++building;
            }
        }
        ++district;
    }

    auto building = m_Buildings.begin();
    const auto buildingEnd = m_Buildings.end();
    while (building != buildingEnd) {
        const auto actualBuilding = player.GetCities().GetBuildBuilding(*building);
        if (actualBuilding != GameCore::BuildingTypes(-1))
            buildQueue.ChangeProductionModifier(
                actualBuilding, static_cast<int>(0u - static_cast<unsigned int>(m_ProductionModifier)));
        ++building;
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustBuildingProduction.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction>> autoregAdjustBuildingProduction;
}

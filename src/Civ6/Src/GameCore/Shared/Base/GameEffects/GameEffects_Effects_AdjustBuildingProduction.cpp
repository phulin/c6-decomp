#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustBuildingProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBuildingProduction>> autoregAdjustBuildingProduction;
}

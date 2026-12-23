#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustBuildingProductionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bdc00
GameEffectAnalysis::AnalysisData* AdjustBuildingProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto& buildings = Definitions::GetBuildingDefinitions();
    const auto building = processor.GetDefinitionIndex("BuildingType", buildings, UINT32_MAX);
    const auto& districts = Definitions::GetDistrictDefinitions();
    const auto district = processor.GetDefinitionIndex("DistrictType", districts, UINT32_MAX);
    if (building == UINT32_MAX && district == UINT32_MAX) return nullptr;
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        499, 0x33, 0) BuildingProductionData;
    data->m_multiplier = float(amount) * 0.01f;
    data->m_building = BuildingTypes(int(building));
    data->m_district = DistrictTypes(int(district));
    const auto index = [](const auto* row) { return row ? int(row->GetCollectionIndex()) : -1; };
    const auto prerequisites = [&](const auto& row) {
        data->m_requiredTech = TechTypes(index(row.GetPrereqTechReference()));
        data->m_requiredCivic = CivicTypes(index(row.GetPrereqCivicReference()));
    };
    data->m_alreadyBuilt = false;
    if (building != UINT32_MAX) {
        const auto& row = *buildings.At(building);
        data->m_requiredDistrict = DistrictTypes(index(row.GetPrereqDistrictReference()));
        prerequisites(row);
        data->m_requiresPlacement = row.IsRequiresPlacement();
        if (row.GetMaxWorldInstances() > 0) {
            data->m_alreadyBuilt = City::Manager::GetNumBuildings(data->m_building) >= row.GetMaxWorldInstances();
        }
    } else {
        data->m_requiredDistrict = static_cast<DistrictTypes>(-1);
        prerequisites(*districts.At(district));
        data->m_requiresPlacement = true;
    }
    return data;
}

} // namespace GameCore::AI

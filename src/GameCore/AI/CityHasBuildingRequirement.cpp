#include "GameCore/AI/CityHasBuildingRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee650
GameRequirementAnalysis::DataPtr CityHasBuildingRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("BuildingType");
    if (found == arguments.end()) return nullptr;
    const auto* row = Definitions::GetBuildingDefinitions().Find(Utilities::MakeHash(found->second.c_str()));
    if (!row) return nullptr;
    auto* data = new BuildingTypeData;
    data->m_buildingType = BuildingTypes(row->GetCollectionIndex());
    return data;
}

// Linux XP2 RVA 0x20ee750
bool CityHasBuildingRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data || !analysis.City) return false;
    const auto building = static_cast<const BuildingTypeData*>(data)->m_buildingType;
    if (Definitions::GetBuildingDefinitions().At(unsigned(building))->IsIsWonder())
        return analysis.City->GetComponentID() == analysis.CityId;
    return analysis.City->GetBuildings().HasBuilding(int(building));
}

// Linux XP2 RVA 0x20ee7d0
GameRequirementAnalysis::DataPtr CityHasBuildingRequirement::clone(DataPtr data) const {
    auto* copy = new BuildingTypeData;
    copy->m_buildingType = static_cast<const BuildingTypeData*>(data)->m_buildingType;
    return copy;
}

// Linux XP2 RVA 0x20f3240
CityHasBuildingRequirement::BuildingTypeData::BuildingTypeData() = default;

// Linux XP2 RVA 0x20f3990
CityHasBuildingRequirement::BuildingTypeData::~BuildingTypeData() = default;

} // namespace GameCore::AI

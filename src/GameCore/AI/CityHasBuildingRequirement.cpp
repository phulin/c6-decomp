#include "Platform/Memory.hpp"
#include "GameCore/AI/CityHasBuildingRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/AI/CityHasBuildingRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee650
GameRequirementAnalysis::DataPtr CityHasBuildingRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    BuildingTypeData* data = nullptr;
    const auto classIt = arguments.find("BuildingType");
    if (classIt != arguments.end()) {
        const auto* pBuildingRef = Definitions::GetBuildingDefinitions().Find(
            Utilities::MakeHash(classIt->second.c_str()));
        if (pBuildingRef) {
            data = new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
                471, 0x33, 0) BuildingTypeData;
            data->m_buildingType = BuildingTypes(pBuildingRef->GetCollectionIndex());
        }
    }
    return data;
}

// Linux XP2 RVA 0x20ee750
bool CityHasBuildingRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.City != nullptr && data != nullptr) {
        const auto* const classData = static_cast<const BuildingTypeData*>(data);
        if (Definitions::GetBuildingDefinitions().At(
                static_cast<unsigned>(classData->m_buildingType))->IsIsWonder()) {
            return analysis.City->GetComponentID() == analysis.CityId;
        }
        return analysis.City->GetBuildings().HasBuilding(classData->m_buildingType);
    }
    return false;
}

// Linux XP2 RVA 0x20ee7d0
GameRequirementAnalysis::DataPtr CityHasBuildingRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        496, 0x33, 0) BuildingTypeData;
    copy->m_buildingType = static_cast<const BuildingTypeData*>(data)->m_buildingType;
    return copy;
}

} // namespace GameCore::AI

#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/EnumerateNeighborhood.inl"
#include "au/GameCore/AI/PlotAdjacentToResourceRequirement.cpp.h"

#include <cstring>

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee2b0
GameRequirementAnalysis::DataPtr PlotAdjacentToResourceRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    AdjacentResourceData* data = nullptr;
    const auto resourceIt = arguments.find("ResourceClassType");
    if (resourceIt != arguments.end()) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            392, 0x33, 0) AdjacentResourceData;
        data->m_resourceClass = resourceIt->second.c_str();
    }
    return data;
}

// Linux XP2 RVA 0x20ee3c0
bool PlotAdjacentToResourceRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (baseData && analysis.Plot) {
        const HEXVec_i hexLoc(analysis.Plot->GetX(), analysis.Plot->GetY());
        const GameCore::Map::Instance* const& map = Context::Globals::GetMap();
        const auto& defs = Definitions::GetResourceDefinitions();
        const String::Basic matchingResource =
            static_cast<const AdjacentResourceData*>(baseData)->m_resourceClass;
        bool hasNeighborResource = false;
        auto checkNeighborFcn = [matchingResource, &defs, &map, &hasNeighborResource](
                                    const HEXVec_i& point) {
            const auto* plot = map->GetPlot(point.i, point.j);
            if (!plot) return;

            const GameCore::ResourceTypes resource = plot->GetResourceType();
            if (resource != static_cast<GameCore::ResourceTypes>(-1)) {
                hasNeighborResource |= std::strcmp(
                    matchingResource.c_str(),
                    defs.At(static_cast<unsigned int>(resource))->GetResourceClassType()) == 0;
            }
        };
        Hex::EnumerateNeighborhood(hexLoc, 1, checkNeighborFcn);
        if (hasNeighborResource) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20ee560
GameRequirementAnalysis::DataPtr PlotAdjacentToResourceRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        429, 0x33, 0) AdjacentResourceData;
    copy->m_resourceClass = static_cast<const AdjacentResourceData*>(data)->m_resourceClass;
    return copy;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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

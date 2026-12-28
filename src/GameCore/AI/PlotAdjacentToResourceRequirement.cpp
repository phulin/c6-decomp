#include "HEXVecConstructors.inl"
#include "Platform/Memory.hpp"
#include "GameCore/AI/PlotAdjacentToResourceRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "Hex/EnumerateNeighborhood.inl"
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

#include "GameCore/Definition/Resource.hpp"
#include "GameCore/AI/PlotAdjacentToResourceRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/GrowthSources.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "Hex/EnumerateNeighborhood.hpp"

#include <cstring>
#include <memory>

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee2b0
GameRequirementAnalysis::DataPtr PlotAdjacentToResourceRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("ResourceClassType");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<AdjacentResourceData>();
    data->m_resourceClass = found->second.c_str();
    return data.release();
}

// Linux XP2 RVA 0x20ee3c0
bool PlotAdjacentToResourceRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Plot) return false;
    const HEXVec_i center(analysis.Plot->plot.GetX(), analysis.Plot->plot.GetY());
    const auto* map = Context::Globals::GetMap();
    if (!map) return false;
    const auto& resources = Definitions::GetResourceDefinitions();
    const String::Basic resourceClass = static_cast<const AdjacentResourceData*>(baseData)->m_resourceClass;
    bool matched = false;
    // Linux XP2 RVA 0x20ee550
    // Linux XP2 RVA 0x20f2d50
    auto visit = [resourceClass, &resources, &map, &matched](const HEXVec_i& point) {
        const auto* plot = map->grid.GetPlot(point.i, point.j);
        if (!plot) return;
        const int resource = Simulation::GrowthPlots::GetResourceType(map->BorrowPlot(plot->index)->tile());
        if (resource != -1)
            matched |= std::strcmp(resourceClass.c_str(), resources.At(resource)->GetResourceClassType()) == 0;
    };
    // XP2 includes the center and passes the plot X,Y directly to HEXVec_i.
    Hex::EnumerateNeighborhood(center, 1, visit);
    return matched;
}

// Linux XP2 RVA 0x20ee560
GameRequirementAnalysis::DataPtr PlotAdjacentToResourceRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<AdjacentResourceData>();
    copy->m_resourceClass = static_cast<const AdjacentResourceData*>(data)->m_resourceClass;
    return copy.release();
}

// Linux XP2 RVA 0x20f3200
PlotAdjacentToResourceRequirement::AdjacentResourceData::AdjacentResourceData() = default;

// Linux XP2 RVA 0x20f3940
// Linux XP2 RVA 0x20f3970
PlotAdjacentToResourceRequirement::AdjacentResourceData::~AdjacentResourceData() = default;

} // namespace GameCore::AI

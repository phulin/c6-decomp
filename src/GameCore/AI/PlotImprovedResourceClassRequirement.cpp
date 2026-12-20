#include "GameCore/Definition/Resource.hpp"
#include "GameCore/AI/PlotImprovedResourceClassRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/GrowthSources.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <cstring>
#include <memory>

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1430
GameRequirementAnalysis::DataPtr PlotImprovedResourceClassRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("ResourceClassType");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<ResourceClassData>();
    data->m_resourceClass = found->second.c_str();
    return data.release();
}

// Linux XP2 RVA 0x20f1540
bool PlotImprovedResourceClassRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (!analysis.Plot || !analysis.Player) return false;
    // XP2 gates the class comparison on visibility, even on an unimproved tile.
    const auto& yields = analysis.Plot->terrain.world.build.yields;
    const int visible = yields.GetVisibleResource(int(analysis.Player->GetID()),
        Simulation::GrowthPlots::GetResourceType(analysis.Plot->tile()));
    if (!baseData || visible == -1) return false;
    const auto& resources = Definitions::GetResourceDefinitions();
    const String::Basic resourceClass = static_cast<const ResourceClassData*>(baseData)->m_resourceClass;
    const auto* row = resources.At(Simulation::GrowthPlots::GetResourceType(analysis.Plot->tile()));
    return std::strcmp(resourceClass.c_str(), row->GetResourceClassType()) == 0;
}

// Linux XP2 RVA 0x20f1620
GameRequirementAnalysis::DataPtr PlotImprovedResourceClassRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<ResourceClassData>();
    copy->m_resourceClass = static_cast<const ResourceClassData*>(data)->m_resourceClass;
    return copy.release();
}

// Linux XP2 RVA 0x20f3610
PlotImprovedResourceClassRequirement::ResourceClassData::ResourceClassData() = default;

// Linux XP2 RVA 0x20f3cc0
// Linux XP2 RVA 0x20f3cf0
PlotImprovedResourceClassRequirement::ResourceClassData::~ResourceClassData() = default;

} // namespace GameCore::AI

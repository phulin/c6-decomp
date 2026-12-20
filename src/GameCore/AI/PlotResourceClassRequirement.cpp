#include "GameCore/Definition/Resource.hpp"
#include "GameCore/AI/PlotResourceClassRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/GrowthSources.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <cstring>
#include <memory>

namespace GameCore::AI {

// Linux XP2 RVA 0x20f11d0
GameRequirementAnalysis::DataPtr PlotResourceClassRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("ResourceClassType");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<ResourceClassData>();
    data->m_resourceClass = found->second.c_str();
    return data.release();
}

// Linux XP2 RVA 0x20f12e0
bool PlotResourceClassRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (!analysis.Plot) return false;
    const int resource = Simulation::GrowthPlots::GetResourceType(analysis.Plot->tile());
    if (!baseData || resource == -1) return false;
    const auto& resources = Definitions::GetResourceDefinitions();
    const String::Basic resourceClass = static_cast<const ResourceClassData*>(baseData)->m_resourceClass;
    const auto* row = resources.At(Simulation::GrowthPlots::GetResourceType(analysis.Plot->tile()));
    return std::strcmp(resourceClass.c_str(), row->GetResourceClassType()) == 0;
}

// Linux XP2 RVA 0x20f13a0
GameRequirementAnalysis::DataPtr PlotResourceClassRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<ResourceClassData>();
    copy->m_resourceClass = static_cast<const ResourceClassData*>(data)->m_resourceClass;
    return copy.release();
}

// Linux XP2 RVA 0x20f35c0
PlotResourceClassRequirement::ResourceClassData::ResourceClassData() = default;

// Linux XP2 RVA 0x20f3c70
// Linux XP2 RVA 0x20f3ca0
PlotResourceClassRequirement::ResourceClassData::~ResourceClassData() = default;

} // namespace GameCore::AI

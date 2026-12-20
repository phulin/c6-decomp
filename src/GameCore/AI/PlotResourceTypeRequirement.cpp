#include "GameCore/Definition/Resource.hpp"
#include "GameCore/AI/PlotResourceTypeRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/GrowthSources.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Interfaces/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f18e0
GameRequirementAnalysis::DataPtr PlotResourceTypeRequirement::InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("ResourceType");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<ResourceTypeData>();
    // Linux XP2 RVA 0x20f3070
    const auto matches = [&found](const Definition::Resource* const& row) {
        return found->second == row->GetResourceType();
    };
    for (const auto& row : Definitions::GetResourceDefinitions()) {
        if (!matches(row.get())) continue;
        data->m_resource = ResourceTypes(row->GetCollectionIndex());
        return data.release();
    }
    data->m_resource = ResourceTypes{-1};
    if (auto* logging = Context::Globals::GetLogging()) (void)logging->GetLogFile(0xfb86ecbfu);
    return data.release();
}

// Linux XP2 RVA 0x20f1a70
bool PlotResourceTypeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ResourceTypeData*>(baseData);
    if (!analysis.Plot) return false;
    const int resource = Simulation::GrowthPlots::GetResourceType(analysis.Plot->tile());
    return data && resource != -1 &&
           Simulation::GrowthPlots::GetResourceType(analysis.Plot->tile()) == int(data->m_resource);
}

// Linux XP2 RVA 0x20f1ac0
GameRequirementAnalysis::DataPtr PlotResourceTypeRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<ResourceTypeData>();
    copy->m_resource = static_cast<const ResourceTypeData*>(data)->m_resource;
    return copy.release();
}

// Linux XP2 RVA 0x20f3690
PlotResourceTypeRequirement::ResourceTypeData::ResourceTypeData() = default;

// Linux XP2 RVA 0x20f3d60
PlotResourceTypeRequirement::ResourceTypeData::~ResourceTypeData() = default;

} // namespace GameCore::AI

#include "GameCore/Definition/Resource.hpp"
#include "GameCore/AI/PlotResourceTagRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/GrowthSources.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <memory>

namespace GameCore::AI {

// Linux XP2 RVA 0x20f16b0
GameRequirementAnalysis::DataPtr PlotResourceTagRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("Tag");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<ResourceTagData>();
    data->m_tag = found->second.c_str();
    return data.release();
}

// Linux XP2 RVA 0x20f17c0
bool PlotResourceTagRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    if (!analysis.Plot) return false;
    const int resource = Simulation::GrowthPlots::GetResourceType(analysis.Plot->tile());
    if (!baseData || resource == -1) return false;
    const auto& resources = Definitions::GetResourceDefinitions();
    const auto hash = resources.At(Simulation::GrowthPlots::GetResourceType(analysis.Plot->tile()))->GetTypeHash();
    const auto* tags = Context::Globals::GetTags();
    return tags && tags->HasTag(hash, static_cast<const ResourceTagData*>(baseData)->m_tag.c_str());
}

// Linux XP2 RVA 0x20f1850
GameRequirementAnalysis::DataPtr PlotResourceTagRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<ResourceTagData>();
    copy->m_tag = static_cast<const ResourceTagData*>(data)->m_tag;
    return copy.release();
}

// Linux XP2 RVA 0x20f3650
PlotResourceTagRequirement::ResourceTagData::ResourceTagData() = default;

// Linux XP2 RVA 0x20f3d10
// Linux XP2 RVA 0x20f3d40
PlotResourceTagRequirement::ResourceTagData::~ResourceTagData() = default;

} // namespace GameCore::AI

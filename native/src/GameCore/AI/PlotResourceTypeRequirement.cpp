#include "GameCore/AI/PlotResourceTypeRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1ac0
GameRequirementAnalysis::DataPtr PlotResourceTypeRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<ResourceTypeData>();
    copy->m_resource = static_cast<const ResourceTypeData*>(data)->m_resource;
    return copy.release();
}

// Linux XP2 RVA 0x20f1a70
bool PlotResourceTypeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ResourceTypeData*>(baseData);
    if (!analysis.Plot) return false;
    const auto resource = analysis.Plot->GetResourceType();
    return data && resource != static_cast<ResourceTypes>(-1) &&
           analysis.Plot->GetResourceType() == data->m_resource;
}

} // namespace GameCore::AI

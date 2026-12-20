#include "GameCore/AI/PlotResourceClassRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f13a0
GameRequirementAnalysis::DataPtr PlotResourceClassRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<ResourceClassData>();
    copy->m_resourceClass = static_cast<const ResourceClassData*>(data)->m_resourceClass;
    return copy.release();
}

} // namespace GameCore::AI

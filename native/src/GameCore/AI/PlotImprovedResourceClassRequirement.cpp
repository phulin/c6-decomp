#include "GameCore/AI/PlotImprovedResourceClassRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1620
GameRequirementAnalysis::DataPtr PlotImprovedResourceClassRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<ResourceClassData>();
    copy->m_resourceClass = static_cast<const ResourceClassData*>(data)->m_resourceClass;
    return copy.release();
}

} // namespace GameCore::AI

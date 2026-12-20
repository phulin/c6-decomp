#include "GameCore/AI/PlotAdjacentToResourceRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee560
GameRequirementAnalysis::DataPtr PlotAdjacentToResourceRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<AdjacentResourceData>();
    copy->m_resourceClass = static_cast<const AdjacentResourceData*>(data)->m_resourceClass;
    return copy.release();
}

} // namespace GameCore::AI

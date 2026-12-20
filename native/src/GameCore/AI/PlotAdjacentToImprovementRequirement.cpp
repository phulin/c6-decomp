#include "GameCore/AI/PlotAdjacentToImprovementRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee060
GameRequirementAnalysis::DataPtr PlotAdjacentToImprovementRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<AdjacentImprovementData>();
    copy->m_improvement = static_cast<const AdjacentImprovementData*>(data)->m_improvement;
    return copy.release();
}

} // namespace GameCore::AI

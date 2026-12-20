#include "GameCore/AI/PlotAdjacentToFeatureRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20eddb0
GameRequirementAnalysis::DataPtr PlotAdjacentToFeatureRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<AdjacentFeatureData>();
    copy->m_feature = static_cast<const AdjacentFeatureData*>(data)->m_feature;
    return copy.release();
}

} // namespace GameCore::AI

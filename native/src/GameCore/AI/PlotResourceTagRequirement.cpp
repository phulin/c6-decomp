#include "GameCore/AI/PlotResourceTagRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f1850
GameRequirementAnalysis::DataPtr PlotResourceTagRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<ResourceTagData>();
    copy->m_tag = static_cast<const ResourceTagData*>(data)->m_tag;
    return copy.release();
}

} // namespace GameCore::AI

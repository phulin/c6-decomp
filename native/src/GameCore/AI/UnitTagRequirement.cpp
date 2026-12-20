#include "GameCore/AI/UnitTagRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f21d0
GameRequirementAnalysis::DataPtr UnitTagRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<UnitTagData>();
    copy->m_tag = static_cast<const UnitTagData*>(data)->m_tag;
    return copy.release();
}

} // namespace GameCore::AI

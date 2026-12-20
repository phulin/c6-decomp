#include "GameCore/AI/NearCultureBorderRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef9e0
GameRequirementAnalysis::DataPtr NearCultureBorderRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<CultureBorderData>();
    copy->m_rangeToBorder = static_cast<const CultureBorderData*>(data)->m_rangeToBorder;
    copy->m_numberNeeded = static_cast<const CultureBorderData*>(data)->m_numberNeeded;
    return copy.release();
}

} // namespace GameCore::AI

#include "FixedPointT.inl"
#include "GameCore/AI/GovernorPromotionAnalysis.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2118030
bool GovernorPromotionAnalysis::HasGovernor(GameCore::GovernorTypes eGovernor) const {
    return std::find(m_forGovernors.begin(), m_forGovernors.end(), eGovernor) != m_forGovernors.end();
}

// Linux XP2 RVA 0x2119370
GameCore::FixedPoint GovernorPromotionAnalysis::Value() const {
    return m_value;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x21168f0
GovernorPromotionAnalysis::GovernorPromotionAnalysis() = default;

} // namespace GameCore::AI

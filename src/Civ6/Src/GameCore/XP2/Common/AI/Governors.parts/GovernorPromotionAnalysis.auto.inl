#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
namespace GameCore::AI {
inline bool GovernorPromotionAnalysis::HasGovernor(GameCore::GovernorTypes eGovernor) const {
    auto begin = m_forGovernors.begin();
    const auto end = m_forGovernors.end();
    if (begin == end) return false;
    do {
        if (*begin == eGovernor) return true;
        ++begin;
    } while (begin != end);
    return false;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint GovernorPromotionAnalysis::Value() const {
    return m_value;
}
}
namespace GameCore::AI {
inline GovernorPromotionAnalysis::GovernorPromotionAnalysis()
    : m_player(nullptr),
      m_promotion(static_cast<GameCore::GovernorPromotionTypes>(-1)),
      m_forGovernors(),
      m_value(0) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::AI {
inline AutoVariableString GovernorPromotionAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Gov Promotion Analysis %d value %d", m_promotion, m_value.AsInt());
    return text;
}
}

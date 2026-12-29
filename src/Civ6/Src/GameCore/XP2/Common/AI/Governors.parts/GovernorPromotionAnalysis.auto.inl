#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"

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

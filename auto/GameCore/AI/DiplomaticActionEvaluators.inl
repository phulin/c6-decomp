#pragma once
#include "GameCore/AI/DiplomaticActionEvaluators.hpp"
namespace GameCore::AI {
inline bool DiplomaticActionEvaluators::MustReevaluate(GameCore::AI::DiplomaticActions action) const {
    const int i = static_cast<int>(action);
    return i != -1 && i < static_cast<int>(m_reevaluateForDeals.size()) && m_reevaluateForDeals[i];
}
}

#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
namespace GameCore::AI {
inline bool DiplomaticActionEvaluators::MustReevaluate(GameCore::AI::DiplomaticActions action) const {
    const int i = static_cast<int>(action);
    return i != -1 && i < static_cast<int>(m_reevaluateForDeals.size()) && m_reevaluateForDeals[i];
}
}
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::AI {
inline bool DiplomaticActionEvaluators::IsReady(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, bool isPrep) const {
    if (action == static_cast<DiplomaticActions>(-1)) return false;
    const auto ready = m_isReadies[static_cast<unsigned>(action)];
    if (ready) return ready(a, b, isPrep);
    return false;
}
}
namespace GameCore::AI {
inline void DiplomaticActionEvaluators::PrepareForAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b) {
    if (action == static_cast<DiplomaticActions>(-1)) return;
    const auto prepare = m_prepareActions[static_cast<unsigned>(action)];
    if (prepare) prepare(a, b);
}
}
namespace GameCore::AI {
inline void DiplomaticActionEvaluators::TakeAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b) {
    if (action == static_cast<DiplomaticActions>(-1)) return;
    const auto take = m_takeActions[static_cast<unsigned>(action)];
    if (take) take(a, b);
}
}

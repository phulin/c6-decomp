#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class PlayerKnowledge {
public:
    // XP2 declaration 0x1fffab0
    PlayerKnowledge();
    // XP2 declaration 0x1fffad0
    void Update();
    // XP2 declaration 0x2003e10
    void Initialize(GameCore::PlayerTypes player);
    // XP2 declaration 0x20046c0
    GameCore::FixedPoint VictoryProgress() const;
    // XP2 declaration 0x20081e0
    PlayerKnowledge(GameCore::AI::PlayerKnowledge &&);
    // XP2 declaration 0x2008c40
    PlayerKnowledge(const GameCore::AI::PlayerKnowledge &);
private:
    GameCore::PlayerTypes m_playerId;  // 0x0
    GameCore::FixedPoint m_victoryProgress;  // 0x4
};

} // namespace xp2::GameCore::AI

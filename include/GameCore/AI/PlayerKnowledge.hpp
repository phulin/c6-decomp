#pragma once

#include "XP2/Types.hpp"
#include "FixedPointT.hpp"

namespace Simulation::Initialization { struct Initializer; }

namespace GameCore::AI {

class PlayerKnowledge {
public:
    PlayerKnowledge() noexcept;
    // DWARF: void Update();
    void Update(const Simulation::Initialization::Initializer& game);
    void Initialize(GameCore::PlayerTypes player);
    FixedPointT<8> VictoryProgress() const;
    PlayerKnowledge(GameCore::AI::PlayerKnowledge &&) noexcept;
    PlayerKnowledge(const GameCore::AI::PlayerKnowledge &);
private:
    GameCore::PlayerTypes m_playerId;  // 0x0
    FixedPointT<8> m_victoryProgress;  // 0x4
};

} // namespace GameCore::AI

#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

class TechNode {
public:
    // XP2 declaration 0x2a2c630
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2a2e620
    ~TechNode();
    // XP2 declaration 0x2a2ed40
    TechNode(GameCore::Game::TechNode &&);
    // XP2 declaration 0x2a2eec0
    GameCore::Game::TechNode & operator=(GameCore::Game::TechNode &&);
    // XP2 declaration 0x2a30b40
    TechNode(const GameCore::Game::TechNode &);
    // XP2 declaration 0x2a30ca0
    GameCore::Game::TechNode & operator=(const GameCore::Game::TechNode &);
private:
    GameCore::TechTypes m_eType;  // 0x0
    bool m_bActive;  // 0x4
    GameCore::FixedPoint m_xCost;  // 0x8
    GameCore::Game::TechList m_vPrereqs;  // 0x10
};

} // namespace xp2::GameCore::Game

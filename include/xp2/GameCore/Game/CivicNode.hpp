#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

class CivicNode {
public:
    // XP2 declaration 0x29773f0
    CivicNode();
    // XP2 declaration 0x2977420
    CivicNode(GameCore::CivicTypes eType, bool bActive, GameCore::FixedPoint xCost);
    // XP2 declaration 0x2977500
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x297ae50
    ~CivicNode();
    // XP2 declaration 0x297b730
    GameCore::Game::CivicNode & operator=(const GameCore::Game::CivicNode &);
    // XP2 declaration 0x297b860
    CivicNode(const GameCore::Game::CivicNode &);
    // XP2 declaration 0x297bb80
    CivicNode(GameCore::Game::CivicNode &&);
    // XP2 declaration 0x297bcf0
    GameCore::Game::CivicNode & operator=(GameCore::Game::CivicNode &&);
private:
    GameCore::CivicTypes m_eType;  // 0x0
    bool m_bActive;  // 0x4
    GameCore::FixedPoint m_xCost;  // 0x8
    GameCore::Game::CivicList m_vPrereqs;  // 0x10
};

} // namespace xp2::GameCore::Game

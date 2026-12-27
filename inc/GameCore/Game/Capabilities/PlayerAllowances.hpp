#pragma once

#include "Libraries.hpp"

#include "GameCore/AllowanceTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Game::Capabilities {

class PlayerAllowances {
    std::vector<GameCore::AllowanceTypes, std::allocator<GameCore::AllowanceTypes> > m_aAllowances;
public:
    // XP2 declaration 0x29652b0
    GameCore::AllowanceTypes Get(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29652d0
    void Set(GameCore::PlayerTypes ePlayer, GameCore::AllowanceTypes eAllowance);
    // XP2 declaration 0x29652f0
    void ClearTo(uint uiSize, GameCore::AllowanceTypes eAllowance);
    // XP2 declaration 0x2965310
    bool operator==(const GameCore::Game::Capabilities::PlayerAllowances & rhs) const;
};

} // namespace GameCore::Game::Capabilities

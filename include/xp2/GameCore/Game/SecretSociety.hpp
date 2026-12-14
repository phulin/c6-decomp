#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

class SecretSociety {
public:
    // XP2 declaration 0x2dcbf10
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2dce850
    ~SecretSociety();
    // XP2 declaration 0x2dcf2c0
    SecretSociety(GameCore::Game::SecretSociety &&);
    // XP2 declaration 0x2dcf4b0
    GameCore::Game::SecretSociety & operator=(GameCore::Game::SecretSociety &&);
    // XP2 declaration 0x2dd0610
    SecretSociety(const GameCore::Game::SecretSociety &);
    // XP2 declaration 0x2dd0940
    GameCore::Game::SecretSociety & operator=(const GameCore::Game::SecretSociety &);
private:
    GameCore::SecretSocietyTypes m_eType;  // 0x0
    int m_iLevel;  // 0x4
    int m_iTurnFounded;  // 0x8
    GameCore::PlotCoord m_kLocationFounded;  // 0xc
    xp2::Type<"eastl::vector<GameCore::PlayerTypes, eastl::allocator>"> m_vMemberPlayers;  // 0x18
    xp2::Type<"eastl::vector<GameCore::PlayerTypes, eastl::allocator>"> m_vAwarePlayers;  // 0x38
};

} // namespace xp2::GameCore::Game

#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

class GreatWork {
public:
    // XP2 declaration 0x29074c0
    GreatWork(const GameCore::Game::GreatWork &);
    // XP2 declaration 0x29074e0
    ~GreatWork();
    // XP2 declaration 0x2977600
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x297e890
    GreatWork(GameCore::Game::GreatWork &&);
    // XP2 declaration 0x297e9f0
    GameCore::Game::GreatWork & operator=(GameCore::Game::GreatWork &&);
    // XP2 declaration 0x297f030
    GameCore::Game::GreatWork & operator=(const GameCore::Game::GreatWork &);
private:
    GameCore::GreatWorkTypes m_eType;  // 0x0
    GameCore::PlayerTypes m_ePlayer;  // 0x4
    int m_iTurnCreated;  // 0x8
    String::Basic m_szGreatPersonName;  // 0x10
};

} // namespace xp2::GameCore::Game

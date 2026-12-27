#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/GreatWorkTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::Game {

class GreatWork {
public:
    GameCore::GreatWorkTypes m_eType;
    GameCore::PlayerTypes m_ePlayer;
    int m_iTurnCreated;
    ::String::Basic m_szGreatPersonName;
    // XP2 declaration 0x2977590
    GreatWork();
    // XP2 declaration 0x29775b0
    GreatWork(GameCore::GreatWorkTypes eType, GameCore::PlayerTypes ePlayer, ::String::Basic szGreatPersonName);
    // XP2 declaration 0x2977600
    AutoVariableString toString() const;
};

} // namespace GameCore::Game

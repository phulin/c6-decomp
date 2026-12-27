#pragma once

#include "Libraries.hpp"

namespace GameCore::Game {

template<class T>
struct DiplomaticRelationship {
    T Value;
    int GameTurn;
    // XP2 declaration 0x29874b0
    // XP2 declaration 0x2987c40
    // XP2 declaration 0x2987cb0
    // XP2 declaration 0x2987d60
    // XP2 declaration 0x2987dd0
    // XP2 declaration 0x2987e80
    DiplomaticRelationship();
};

} // namespace GameCore::Game

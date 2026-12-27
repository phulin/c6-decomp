#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/PlayerTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::Game {

struct GrievanceLogItem {
    GameCore::PlayerTypes m_eTarget;
    GameCore::PlayerTypes m_eInitiator;
    int m_iGameTurn;
    int m_iAmount;
    ::String::Basic m_szDescriptionKey;
    ::String::Basic m_szDescArgKey;
    // XP2 declaration 0x2988a30
    AutoVariableString toString() const;
};

} // namespace GameCore::Game

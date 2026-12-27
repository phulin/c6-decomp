#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Player {

struct CityWithSources {
    GameCore::PlayerTypes m_ePlayer;
    uint m_uiID;
    int m_iExpireTurn;
    // XP2 declaration 0x2af4de0
    CityWithSources();
    // XP2 declaration 0x2af5400
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

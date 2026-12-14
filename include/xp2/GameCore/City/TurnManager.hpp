#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class TurnManager {
public:
    // XP2 declaration 0x28c8f10
    TurnManager();
    // XP2 declaration 0x28c8f20
    ~TurnManager();
    // XP2 declaration 0x28c8fe0
    void DoTurn();
    // XP2 declaration 0x28c8ff0
    void DoTurnDeactivate();
private:
    GameCore::City::Instance * m_pCity;  // 0x0
};

} // namespace xp2::GameCore::City

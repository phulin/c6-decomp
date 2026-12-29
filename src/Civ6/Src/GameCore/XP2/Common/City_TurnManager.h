#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }

namespace GameCore::City {

class TurnManager {
    GameCore::City::Instance * m_pCity;
public:
    // XP2 declaration 0x28c8f10
    TurnManager();
    // XP2 declaration 0x28c8f20
    ~TurnManager();
    // XP2 declaration 0x28c8f30
    void Initialize(GameCore::City::Instance * pCity);
    // XP2 declaration 0x28c8f40
    void DoFoundCity();
    // XP2 declaration 0x28c8f50
    void DoTurnActivate();
    // XP2 declaration 0x28c8fe0
    void DoTurn();
    // XP2 declaration 0x28c8ff0
    void DoTurnDeactivate();
};

inline TurnManager::TurnManager() = default;
}
namespace GameCore::City {
inline TurnManager::~TurnManager() = default;
}

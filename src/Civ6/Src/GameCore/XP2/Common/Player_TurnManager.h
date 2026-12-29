#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player {

class TurnManager {
    GameCore::Player::Instance * m_pPlayer;
public:
    // XP2 declaration 0x2ba0b10
    TurnManager(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2ba0b20
    ~TurnManager();
    // XP2 declaration 0x2ba0b30
    void Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2ba0b40
    void Uninitialize();
    // XP2 declaration 0x2ba0b50
    void Reset();
    // XP2 declaration 0x2ba0b60
    void DoTurnActivate(bool bFirstTime);
    // XP2 declaration 0x2ba16c0
    void DoTurn();
    // XP2 declaration 0x2ba16f0
    void DoTurnDeactivate();
    // XP2 declaration 0x2ba1750
    void DoBeginTurn();
    // XP2 declaration 0x2ba1770
    void DoEndTurn();
    // XP2 declaration 0x2ba17b0
    void DoSetTurnComplete(GameCore::Events::TurnRequest::RequestSubTypes eRequestType);
    // XP2 declaration 0x2ba10b0
    void TransferCityByCulturalIdentity(GameCore::City::Instance * pCity, GameCore::PlayerTypes eNewOwner);
};

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/XP2/Common/City_TurnManager.h"

namespace GameCore::Player {
inline TurnManager::~TurnManager() = default;
}

#pragma once

#include "XP2/Types.hpp"
#include "GameCore/GameSummary/TurnDataProvider.hpp"

namespace GameCore::GameSummary {

class XP1PlayerDataProvider : public GameCore::GameSummary::TurnDataProvider {
protected:
    // XP2 declaration 0x2dcb9e0
    virtual bool Initialize(GameCore::Game::Instance & game);
    // XP2 declaration 0x2dcb9f0
    virtual void CollectPlayerTurnData(GameCore::Player::Instance & player, int turn);
    // XP2 declaration 0x2dcba00
    void CollectCityTurnData(GameCore::City::Instance & city, int turn);
public:
    // XP2 declaration 0x2dcba20
    virtual ~XP1PlayerDataProvider();
    // XP2 declaration 0x2dcbab0
    XP1PlayerDataProvider();
};

} // namespace GameCore::GameSummary

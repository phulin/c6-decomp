#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/GameSummary/TurnDataProvider.hpp"

namespace xp2::GameCore::GameSummary {

class XP2PlayerDataProvider : public GameCore::GameSummary::TurnDataProvider {
protected:
    // XP2 declaration 0x2dd17f0
    virtual bool Initialize(GameCore::Game::Instance & game);
    // XP2 declaration 0x2dd1800
    virtual void CollectPlayerTurnData(GameCore::Player::Instance & player, int turn);
    // XP2 declaration 0x2dd1920
    void CollectCityTurnData(GameCore::City::Instance & city, int turn);
public:
    // XP2 declaration 0x2dd1940
    virtual ~XP2PlayerDataProvider();
    // XP2 declaration 0x2dd19d0
    XP2PlayerDataProvider();
};

} // namespace xp2::GameCore::GameSummary

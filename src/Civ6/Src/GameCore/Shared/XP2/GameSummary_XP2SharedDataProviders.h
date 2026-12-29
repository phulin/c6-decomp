#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Shared/GameSummary_DataProviders.h"

namespace GameCore::GameSummary {

class XP2PlayerDataProvider : public GameCore::GameSummary::TurnDataProvider {
protected:
    // XP2 declaration 0x2dd17f0
    virtual bool Initialize(GameCore::Game::Instance & game);
    // XP2 declaration 0x2dd1800
    virtual void CollectPlayerTurnData(GameCore::Player::Instance & player, int turn);
    // XP2 declaration 0x2dd1920
    void CollectCityTurnData(GameCore::City::Instance & city, int turn);
};

} // namespace GameCore::GameSummary

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History {

class DisloyalCityKeptMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed6f0
    virtual ~DisloyalCityKeptMomentDispatcher() = default;
    // XP2 declaration 0x29e5820
    virtual bool Initialize();
    // XP2 declaration 0x29e5890
    virtual void OnSignal(GameCore::PlayerTypes eNewOwner, const GameCore::City::Instance * pkCity);
};

} // namespace GameCore::Game::History

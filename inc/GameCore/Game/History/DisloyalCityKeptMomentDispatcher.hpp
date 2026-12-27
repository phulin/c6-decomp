#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/PlayerTypes.hpp"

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

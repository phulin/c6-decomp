#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::History {

class NationalParkCreatedDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed830
    virtual ~NationalParkCreatedDispatcher();
    // XP2 declaration 0x29e6890
    virtual bool Initialize();
    // XP2 declaration 0x29e6900
    virtual void OnSignal(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation);
};

} // namespace GameCore::Game::History

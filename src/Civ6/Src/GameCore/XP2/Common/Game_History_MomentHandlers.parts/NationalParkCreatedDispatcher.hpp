#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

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

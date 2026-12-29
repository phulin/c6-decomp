#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History {

class UnitTourismBombMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed9b0
    virtual ~UnitTourismBombMomentDispatcher();
    // XP2 declaration 0x29e7f90
    virtual bool Initialize();
    // XP2 declaration 0x29e8000
    virtual void OnSignal(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation, int iTourism, GameCore::RockBandResultTypes eResult);
};

} // namespace GameCore::Game::History

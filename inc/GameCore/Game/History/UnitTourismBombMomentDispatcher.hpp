#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/RockBandResultTypes.hpp"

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

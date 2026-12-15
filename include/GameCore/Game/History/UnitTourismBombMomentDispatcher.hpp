#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29f47e0 0x29ed9b0
class UnitTourismBombMomentDispatcher : public IHistoricMomentDispatcher {
public:
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(const GameCore::Unit::Instance*, const Simulation::PlotCoord&, Simulation::History::Id tourism, Simulation::History::Id result) const;
};

} // namespace GameCore::Game::History

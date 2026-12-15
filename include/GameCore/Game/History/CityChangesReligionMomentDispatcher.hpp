#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::City { struct Religion; }

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29efc90 0x29ed5f0
class CityChangesReligionMomentDispatcher : public IHistoricMomentDispatcher {
public:
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(const GameCore::City::Religion*, Simulation::History::Id previous, Simulation::History::Id current) const;
};

} // namespace GameCore::Game::History

#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29f3c70 0x29ed930
class UnitPromotedMomentDispatcher : public IHistoricMomentDispatcher {
public:
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    Simulation::History::Id spy = -1;
    bool Initialize() override;
    void OnUnitPromoted(const GameCore::Unit::Instance*, Simulation::History::Id level) const;
};

} // namespace GameCore::Game::History

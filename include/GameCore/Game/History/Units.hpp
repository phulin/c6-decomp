#pragma once

#include "GameCore/Game/History/HeroCreated.hpp"
#include "GameCore/Game/History/HeroExpired.hpp"
#include "GameCore/Game/History/UnitArmyFormedMomentDispatcher.hpp"
#include "GameCore/Game/History/UnitCreatedMomentDispatcher.hpp"
#include "GameCore/Game/History/UnitPromotedMomentDispatcher.hpp"
#include "GameCore/Game/History/UnitTourismBombMomentDispatcher.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29f4030 0x29ed970
struct UnitCorpsFormedMomentDispatcher : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    bool Initialize() override;
    virtual void OnSignal(const GameCore::Unit::Instance*) const;
};

} // namespace GameCore::Game::History

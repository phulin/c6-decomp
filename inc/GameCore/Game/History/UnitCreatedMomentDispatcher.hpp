#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace GameCore::Game::History {

class UnitCreatedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed990
    virtual ~UnitCreatedMomentDispatcher();
    // XP2 declaration 0x29e7a60
    virtual bool Initialize();
    // XP2 declaration 0x29e7ad0
    virtual void OnSignal(const GameCore::Unit::Instance * pkUnit, const GameCore::City::Instance * pkCity);
};

} // namespace GameCore::Game::History

#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/HeroClassTypes.hpp"

namespace GameCore::Game::History {

class HeroCreated : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed4d0
    virtual ~HeroCreated() = default;
    // XP2 declaration 0x29e34a0
    virtual bool Initialize();
    // XP2 declaration 0x29e3510
    virtual void OnSignal(GameCore::Unit::Instance * pkUnit, GameCore::HeroClassTypes eHeroClass);
};

} // namespace GameCore::Game::History

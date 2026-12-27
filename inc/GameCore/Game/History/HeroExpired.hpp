#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/HeroClassTypes.hpp"

namespace GameCore::Game::History {

class HeroExpired : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed530
    virtual ~HeroExpired() = default;
    // XP2 declaration 0x29e3730
    virtual bool Initialize();
    // XP2 declaration 0x29e37a0
    virtual void OnSignal(GameCore::Unit::Instance * pkUnit, GameCore::HeroClassTypes eHeroClass);
};

} // namespace GameCore::Game::History

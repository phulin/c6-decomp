#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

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

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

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

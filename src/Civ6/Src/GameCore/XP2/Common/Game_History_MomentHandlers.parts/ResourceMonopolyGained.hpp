#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History {

class ResourceMonopolyGained : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed550
    virtual ~ResourceMonopolyGained();
    // XP2 declaration 0x29e3890
    virtual bool Initialize();
    // XP2 declaration 0x29e3900
    virtual void OnSignal(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource);
};

} // namespace GameCore::Game::History

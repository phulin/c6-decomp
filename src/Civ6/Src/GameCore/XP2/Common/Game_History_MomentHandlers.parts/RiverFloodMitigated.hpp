#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History {

class RiverFloodMitigated : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed8b0
    virtual ~RiverFloodMitigated();
    // XP2 declaration 0x29e6e00
    virtual bool Initialize();
    // XP2 declaration 0x29e6e70
    virtual void OnSignal(GameCore::PlayerTypes eMitigatingPlayer, GameCore::NamedRiverTypes eFloodingRiver, GameCore::RandomEventTypes eRandomEvent);
};

} // namespace GameCore::Game::History

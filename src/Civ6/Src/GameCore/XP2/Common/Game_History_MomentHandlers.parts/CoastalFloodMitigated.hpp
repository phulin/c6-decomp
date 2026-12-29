#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class CityID; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"

namespace GameCore::Game::History {

class CoastalFloodMitigated : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed690
    virtual ~CoastalFloodMitigated() = default;
    // XP2 declaration 0x29e5410
    virtual bool Initialize();
    // XP2 declaration 0x29e5480
    virtual void OnSignal(GameCore::Player::CityID kMitigatingCity, GameCore::CoastalLowlandTypes eCoastalLowland);
};

} // namespace GameCore::Game::History

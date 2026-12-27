#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class CityID; }

#include "GameCore/CoastalLowlandTypes.hpp"
#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"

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

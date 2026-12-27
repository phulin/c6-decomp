#pragma once

#include "Libraries.hpp"

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ReligionTypes.hpp"

namespace GameCore::Game::History {

class InquisitionLaunchedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed810
    virtual ~InquisitionLaunchedMomentDispatcher();
    // XP2 declaration 0x29e6770
    virtual bool Initialize();
    // XP2 declaration 0x29e67e0
    virtual void OnSignal(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion);
};

} // namespace GameCore::Game::History

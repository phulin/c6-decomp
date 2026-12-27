#pragma once

#include "Libraries.hpp"

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ReligionTypes.hpp"

namespace GameCore::Game::History {

class ReligionFoundedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed890
    virtual ~ReligionFoundedMomentDispatcher();
    // XP2 declaration 0x29e6cb0
    virtual bool Initialize();
    // XP2 declaration 0x29e6d20
    virtual void OnSignal(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion);
};

} // namespace GameCore::Game::History

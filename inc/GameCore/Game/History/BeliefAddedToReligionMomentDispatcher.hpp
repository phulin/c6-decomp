#pragma once

#include "Libraries.hpp"

#include "GameCore/BeliefTypes.hpp"
#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ReligionTypes.hpp"

namespace GameCore::Game::History {

class BeliefAddedToReligionMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed590
    virtual ~BeliefAddedToReligionMomentDispatcher() = default;
    // XP2 declaration 0x29e3b60
    virtual bool Initialize();
    // XP2 declaration 0x29e3bd0
    virtual void OnSignal(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion, GameCore::BeliefTypes eBelief);
};

} // namespace GameCore::Game::History

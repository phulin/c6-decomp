#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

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

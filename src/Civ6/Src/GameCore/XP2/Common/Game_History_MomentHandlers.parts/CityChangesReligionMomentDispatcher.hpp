#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History {

class CityChangesReligionMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed5f0
    virtual ~CityChangesReligionMomentDispatcher() = default;
    // XP2 declaration 0x29e48a0
    virtual bool Initialize();
    // XP2 declaration 0x29e4910
    virtual void OnSignal(const GameCore::City::Instance * pkCity, GameCore::ReligionTypes eOldReligion, GameCore::ReligionTypes eNewReligion);
};

} // namespace GameCore::Game::History

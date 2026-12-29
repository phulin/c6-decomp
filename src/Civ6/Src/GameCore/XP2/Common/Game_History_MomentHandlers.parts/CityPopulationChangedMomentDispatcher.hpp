#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"

namespace GameCore::Game::History {

class CityPopulationChangedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed610
    virtual ~CityPopulationChangedMomentDispatcher() = default;
    // XP2 declaration 0x29e4b80
    virtual bool Initialize();
    // XP2 declaration 0x29e4bf0
    virtual void OnSignal(const GameCore::City::Instance * city, int iChange);
};

} // namespace GameCore::Game::History

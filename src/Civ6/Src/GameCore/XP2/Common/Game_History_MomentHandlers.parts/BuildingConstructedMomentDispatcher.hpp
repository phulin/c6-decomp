#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"

namespace GameCore::Game::History {

class BuildingConstructedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed5b0
    virtual ~BuildingConstructedMomentDispatcher() = default;
    // XP2 declaration 0x29e3ce0
    virtual bool Initialize();
};

} // namespace GameCore::Game::History

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"

namespace GameCore::Game::History {

class DistrictConstructedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed710
    virtual ~DistrictConstructedMomentDispatcher() = default;
    // XP2 declaration 0x29e59a0
    virtual bool Initialize();
};

} // namespace GameCore::Game::History

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"

namespace GameCore::Game::History {

class ImprovementConstructedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed7f0
    virtual ~ImprovementConstructedMomentDispatcher() = default;
    // XP2 declaration 0x29e6550
    virtual bool Initialize();
};

} // namespace GameCore::Game::History

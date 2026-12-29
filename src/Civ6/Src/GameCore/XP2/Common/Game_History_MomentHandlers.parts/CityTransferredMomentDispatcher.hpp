#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History {

class CityTransferredMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed650
    virtual ~CityTransferredMomentDispatcher() = default;
    // XP2 declaration 0x29e4fa0
    virtual bool Initialize();
    // XP2 declaration 0x29e5010
    virtual void OnSignal(const GameCore::City::Instance * pkCity, GameCore::PlayerTypes eNewOwner, GameCore::CityTransferTypes eTransfer);
};

} // namespace GameCore::Game::History

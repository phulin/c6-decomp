#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History {

class CityPowerGeneratedFromResource : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed630
    virtual ~CityPowerGeneratedFromResource() = default;
    // XP2 declaration 0x29e4de0
    virtual bool Initialize();
    // XP2 declaration 0x29e4e50
    virtual void OnSignal(const GameCore::City::Instance * pkCity, GameCore::ResourceTypes eResource);
};

} // namespace GameCore::Game::History

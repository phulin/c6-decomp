#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"

namespace GameCore::Game::History {

class CityBuiltMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed5d0
    virtual ~CityBuiltMomentDispatcher() = default;
    // XP2 declaration 0x29e3ef0
    virtual bool Initialize();
    // XP2 declaration 0x29e3f60
    virtual void OnSignal(const GameCore::City::Instance * pkCity, bool bCopiedCity);
};

} // namespace GameCore::Game::History

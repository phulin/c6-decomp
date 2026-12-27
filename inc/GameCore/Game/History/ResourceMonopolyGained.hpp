#pragma once

#include "Libraries.hpp"

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ResourceTypes.hpp"

namespace GameCore::Game::History {

class ResourceMonopolyGained : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed550
    virtual ~ResourceMonopolyGained();
    // XP2 declaration 0x29e3890
    virtual bool Initialize();
    // XP2 declaration 0x29e3900
    virtual void OnSignal(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource);
};

} // namespace GameCore::Game::History

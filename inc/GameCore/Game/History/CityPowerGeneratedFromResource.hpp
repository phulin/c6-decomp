#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/ResourceTypes.hpp"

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

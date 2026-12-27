#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/GreatWorkTypes.hpp"

namespace GameCore::Game::History {

class ArtifactExtracted : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed570
    virtual ~ArtifactExtracted() = default;
    // XP2 declaration 0x29e39d0
    virtual bool Initialize();
    // XP2 declaration 0x29e3a40
    virtual void OnSignal(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot, GameCore::GreatWorkTypes eGreatWork);
};

} // namespace GameCore::Game::History

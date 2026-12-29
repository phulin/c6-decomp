#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore { struct ImprovementInitializationParameters; }
namespace GameCore::Map::Plot { class Instance; }

namespace GameCore::Game::Gossip::BeachResortCreated {

// XP2 declaration 0x29b82d0
void Handler(GameCore::Map::Plot::Instance * pkPlot, const GameCore::ImprovementInitializationParameters & kParams);
// XP2 declaration 0x29b85e0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b84b0
void SubscribeToSignals();
// XP2 declaration 0x29b8540
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::BeachResortCreated

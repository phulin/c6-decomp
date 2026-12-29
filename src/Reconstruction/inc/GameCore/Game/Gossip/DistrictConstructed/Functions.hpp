#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::District { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::DistrictConstructed {

// XP2 declaration 0x29ba9c0
void Handler(const GameCore::District::Instance * district, bool originalConstruction);
// XP2 declaration 0x29bad60
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bac30
void SubscribeToSignals();
// XP2 declaration 0x29bacc0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::DistrictConstructed

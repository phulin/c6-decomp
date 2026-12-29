#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::PantheonCreated {

// XP2 declaration 0x29bd2e0
void Handler(GameCore::PlayerTypes player, GameCore::BeliefTypes eBelief);
// XP2 declaration 0x29bd540
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bd410
void SubscribeToSignals();
// XP2 declaration 0x29bd4a0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::PantheonCreated

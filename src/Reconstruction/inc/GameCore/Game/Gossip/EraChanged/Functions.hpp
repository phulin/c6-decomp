#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::EraChanged {

// XP2 declaration 0x29bb5f0
void Handler(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eOldEra, GameCore::EraTypes eNewEra);
// XP2 declaration 0x29bb870
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bb740
void SubscribeToSignals();
// XP2 declaration 0x29bb7d0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::EraChanged

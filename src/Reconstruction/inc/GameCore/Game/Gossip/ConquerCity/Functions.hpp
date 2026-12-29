#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::ConquerCity {

// XP2 declaration 0x29b9a90
void Handler(GameCore::PlayerTypes eOldOwner, const GameCore::City::Instance * newCity);
// XP2 declaration 0x29b9e00
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b9cd0
void SubscribeToSignals();
// XP2 declaration 0x29b9d60
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::ConquerCity

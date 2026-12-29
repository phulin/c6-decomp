#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::InquisitionLaunched {

// XP2 declaration 0x29bc400
void Handler(GameCore::PlayerTypes player, GameCore::ReligionTypes eReligion);
// XP2 declaration 0x29bc660
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bc530
void SubscribeToSignals();
// XP2 declaration 0x29bc5c0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::InquisitionLaunched

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::NewReligiousMajority {

// XP2 declaration 0x29bcf70
void Handler(GameCore::City::Instance * pkCity, GameCore::ReligionTypes eOldReligion, GameCore::ReligionTypes eNewReligion);
// XP2 declaration 0x29bd2b0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bd180
void SubscribeToSignals();
// XP2 declaration 0x29bd210
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::NewReligiousMajority

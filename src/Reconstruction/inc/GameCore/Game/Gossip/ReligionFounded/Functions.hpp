#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::ReligionFounded {

// XP2 declaration 0x29be4e0
void Handler(GameCore::PlayerTypes player, GameCore::ReligionTypes eReligion);
// XP2 declaration 0x29be790
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29be660
void SubscribeToSignals();
// XP2 declaration 0x29be6f0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::ReligionFounded

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::CityLiberated {

// XP2 declaration 0x29b91f0
void Handler(GameCore::PlayerTypes eLiberator, const GameCore::City::Instance * liberatedCity);
// XP2 declaration 0x29b94b0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b9380
void SubscribeToSignals();
// XP2 declaration 0x29b9410
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::CityLiberated

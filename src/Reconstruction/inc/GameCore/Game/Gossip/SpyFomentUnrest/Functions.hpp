#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::SpyFomentUnrest {

// XP2 declaration 0x29c0160
void Handler(GameCore::PlayerTypes eSpyPlayer, GameCore::City::Instance * pkCity, bool bDetected);
// XP2 declaration 0x29c04d0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c03a0
void SubscribeToSignals();
// XP2 declaration 0x29c0430
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpyFomentUnrest

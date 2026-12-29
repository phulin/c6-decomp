#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::SpyNeutralizeGovernor {

// XP2 declaration 0x29c08a0
void Handler(GameCore::PlayerTypes eSpyPlayer, GameCore::City::Instance * pkCity, bool bDetected);
// XP2 declaration 0x29c0c10
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c0ae0
void SubscribeToSignals();
// XP2 declaration 0x29c0b70
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpyNeutralizeGovernor

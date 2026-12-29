#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::SpyBreachDam {

// XP2 declaration 0x29bf6f0
void Handler(GameCore::PlayerTypes eSpyPlayer, GameCore::City::Instance * pkCity, bool bDetected);
// XP2 declaration 0x29bfa60
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bf930
void SubscribeToSignals();
// XP2 declaration 0x29bf9c0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpyBreachDam

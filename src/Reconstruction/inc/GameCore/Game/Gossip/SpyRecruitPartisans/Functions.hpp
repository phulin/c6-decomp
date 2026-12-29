#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::SpyRecruitPartisans {

// XP2 declaration 0x29c0c40
void Handler(GameCore::PlayerTypes eSpyPlayer, GameCore::City::Instance * pkCity, bool bDetected);
// XP2 declaration 0x29c0fb0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c0e80
void SubscribeToSignals();
// XP2 declaration 0x29c0f10
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpyRecruitPartisans

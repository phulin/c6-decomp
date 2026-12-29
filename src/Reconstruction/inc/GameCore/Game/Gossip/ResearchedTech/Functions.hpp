#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::ResearchedTech {

// XP2 declaration 0x29bea80
void Handler(GameCore::Player::Instance * pkPlayer, GameCore::TechTypes tech);
// XP2 declaration 0x29bed90
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bec60
void SubscribeToSignals();
// XP2 declaration 0x29becf0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::ResearchedTech

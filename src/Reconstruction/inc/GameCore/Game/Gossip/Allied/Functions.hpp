#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game::Gossip::Allied {

// XP2 declaration 0x29b74f0
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB, uint c);
// XP2 declaration 0x29b7780
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b7650
void SubscribeToSignals();
// XP2 declaration 0x29b76e0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::Allied

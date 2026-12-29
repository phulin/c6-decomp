#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game::Gossip::AgendaWarning {

// XP2 declaration 0x29b71b0
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB, uint uiModifierHash);
// XP2 declaration 0x29b74c0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b7390
void SubscribeToSignals();
// XP2 declaration 0x29b7420
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::AgendaWarning

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game::Gossip::AgendaKudos {

// XP2 declaration 0x29b6e70
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB, uint uiModifierHash);
// XP2 declaration 0x29b7180
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b7050
void SubscribeToSignals();
// XP2 declaration 0x29b70e0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::AgendaKudos

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::ResearchAgreement {

// XP2 declaration 0x29be7c0
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB);
// XP2 declaration 0x29bea50
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29be920
void SubscribeToSignals();
// XP2 declaration 0x29be9b0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::ResearchAgreement

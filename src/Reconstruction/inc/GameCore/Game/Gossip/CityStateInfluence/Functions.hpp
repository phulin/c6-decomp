#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::CityStateInfluence {

// XP2 declaration 0x29b97a0
void Handler(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2, int influence, GameCore::PlayerTypes suzerainBeforeChange, bool levyActiveBeforeChange);
// XP2 declaration 0x29b9a60
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b9930
void SubscribeToSignals();
// XP2 declaration 0x29b99c0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::CityStateInfluence

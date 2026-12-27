#pragma once

#include "Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/GreatPersonIndividualTypes.hpp"
#include "GameCore/YieldTypes.hpp"

namespace GameCore::Game::Gossip::GreatPersonCreated {

// XP2 declaration 0x29bb8a0
void Handler(GameCore::Unit::Instance * unit, GameCore::GreatPersonIndividualTypes eGreatPerson, GameCore::YieldTypes ePatronageYield, int iPatronagePercent);
// XP2 declaration 0x29bbb30
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bba00
void SubscribeToSignals();
// XP2 declaration 0x29bba90
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::GreatPersonCreated

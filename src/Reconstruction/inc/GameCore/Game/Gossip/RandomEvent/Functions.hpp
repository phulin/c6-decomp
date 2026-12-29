#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game::Gossip::RandomEvent {

// XP2 declaration 0x29bedc0
void Handler(GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes ePlayer, uint iTiles, uint iPopulation, uint iUnits);
// XP2 declaration 0x29bf090
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bef60
void SubscribeToSignals();
// XP2 declaration 0x29beff0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::RandomEvent

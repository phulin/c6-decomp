#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::NaturalWonderFound {

// XP2 declaration 0x29bc9b0
void Handler(GameCore::PlayerTypes player, GameCore::FeatureTypes eFeature, GameCore::PlotCoord kLocation);
// XP2 declaration 0x29bcc30
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bcb00
void SubscribeToSignals();
// XP2 declaration 0x29bcb90
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::NaturalWonderFound

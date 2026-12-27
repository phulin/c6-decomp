#pragma once

#include "Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/FeatureTypes.hpp"
#include "GameCore/PlayerTypes.hpp"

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

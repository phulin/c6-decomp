#pragma once

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace Simulation::InfluenceAnalysis {

const Influence::EnvoyOrders* Orders(const GameCore::Player::Instance& owner);
int Tributaries(const GameCore::Player::Instance& owner);
const GameCore::Player::Influence* Giver(const GameCore::Player::Instance& owner);
GameCore::FixedPoint Normalize(const GameCore::AI::GameModifierAnalysis& analysis, int amount);
void AddTokens(GameCore::AI::GameModifierAnalysis& analysis, int points);

} // namespace Simulation::InfluenceAnalysis

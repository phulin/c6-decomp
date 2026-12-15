#pragma once

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include <stdexcept>

namespace Simulation::WarEvaluation {
using GameCore::AI::Diplomatic;
using GameCore::AI::DiplomaticActions;
using GameCore::AI::DiplomaticPreference;
using GameCore::AI::GlobalAi;
using GameCore::AI::ValueHorizon;
using GameCore::AI::ValueManager;
using GameCore::FixedPoint;
using GameCore::Player::Instance;

inline constexpr auto invalid = FixedPoint::FromRaw(AICities::invalid_value);

const GameCore::Game::DiplomaticRelations* Relations(const Instance& owner);
bool AtWar(const Instance& owner, int other, const GameCore::Game::DiplomaticRelations* relations);
const Influence::EnvoyOrders* Envoys(const Instance& player);
DiplomaticPreference Preference(const Diplomatic& diplo, const Instance& other, DiplomaticActions action);
FixedPoint Discount(const Instance& owner);
FixedPoint InfluenceWorth(const Instance& owner, const Instance& other, int tokens, int startTurn);
FixedPoint Difference(FixedPoint a, FixedPoint b);
} // namespace Simulation::WarEvaluation

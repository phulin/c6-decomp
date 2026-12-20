#pragma once

#include "GameEffects/Requirements/ScenarioVictory.hpp"
#include <functional>
#include <tuple>

namespace GameEffects::Requirements::Victory {

using Bindings = Simulation::Requirements::ScenarioBindings;
using Metric = Simulation::Requirements::PlayerMetric;
using Game = Simulation::Initialization::Initializer;
using Members = GameCore::Player::List;
using Teams = GameCore::Player::TeamMap;
using GetScoreFunction = std::function<unsigned int(GameCore::Player::Instance*)>;
using TeamScoreVec = std::vector<std::tuple<const Members*, int>>;

unsigned CalcTeamPointsSum(const Members* members, const Bindings& data, Metric metric);
unsigned CalcTeamPointsSum(const Members* members, GetScoreFunction scoringFunction);
void CalculatePoints(TeamScoreVec& points, const Teams& teams, GetScoreFunction scoringFunction);
void AddStatusIcon(const char* statusName, GameCore::TeamTypes subTeamID, GameEffects::LocalizedString& str,
                   const GameCore::Player::TeamMap& teamsMap, GetScoreFunction scoringFunction);
void CalculatePoints(TeamScoreVec& points, const Teams& teams, const Bindings& data, Metric metric);
int GetScoreForTeam(const TeamScoreVec& scores, const Game& game, int team);
void FilterByHighestScore(TeamScoreVec& scores);
bool ContainsTeam(const TeamScoreVec& scores, const Game& game, int team);
void CalculatePoints(TeamScoreVec& points, const TeamScoreVec& tied, const Bindings& data, Metric metric);
int FindLowestPlayerID(const Members* members);
bool CheckTeamPointsSumLead(const Bindings& data, const Simulation::Requirements::Object& context,
    const Simulation::Requirements::Object& subject, int& points, std::vector<const Members*>& tied, Metric metric);
bool ScoreTieBreaker(TeamScoreVec& scores, const Simulation::Victory::TeamWorld& world, int team);
void AwardPoints(TeamScoreVec& points, TeamScoreVec& scores);
} // namespace GameEffects::Requirements::Victory

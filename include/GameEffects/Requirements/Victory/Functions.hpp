#pragma once

#include "GameEffects/Requirements/ScenarioVictory.hpp"
#include <map>

namespace GameEffects::Requirements::Victory {

using Bindings = c6::requirements::ScenarioBindings;
using Metric = c6::requirements::PlayerMetric;
using Game = c6::initialization::Initializer;
using Members = std::vector<int>;
using Teams = std::map<int, Members>;
using TeamScoreVec = std::vector<std::pair<const Members*, int>>;

unsigned CalcTeamPointsSum(const Members* members, const Bindings& data, Metric metric);
// XP2 declaration 0x2392900
void AddStatusIcon(const char * statusName, GameCore::TeamTypes subTeamID, GameEffects::LocalizedString & str, const GameCore::Player::TeamMap & teamsMap, xp2::Type<"GameEffects::Requirements::Victory::GetScoreFunction"> scoringFunction);
void CalculatePoints(TeamScoreVec& points, const Teams& teams, const Bindings& data, Metric metric);
int GetScoreForTeam(const TeamScoreVec& scores, const Game& game, int team);
void FilterByHighestScore(TeamScoreVec& scores);
bool ContainsTeam(const TeamScoreVec& scores, const Game& game, int team);
void CalculatePoints(TeamScoreVec& points, const TeamScoreVec& tied, const Bindings& data, Metric metric);
int FindLowestPlayerID(const Members* members);
bool CheckTeamPointsSumLead(const Bindings& data, const c6::requirements::Object& context,
    const c6::requirements::Object& subject, int& points, std::vector<const Members*>& tied, Metric metric);
bool ScoreTieBreaker(TeamScoreVec& scores, const c6::victory::TeamWorld& world, int team);
void AwardPoints(TeamScoreVec& points, TeamScoreVec& scores);
} // namespace GameEffects::Requirements::Victory

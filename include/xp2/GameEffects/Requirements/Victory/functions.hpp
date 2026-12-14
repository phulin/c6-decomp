#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects::Requirements::Victory {

// XP2 declaration 0x2392830
unsigned int CalcTeamPointsSum(const GameCore::Player::List * teamMembers, xp2::Type<"GameEffects::Requirements::Victory::GetScoreFunction"> getScoreFunc);
// XP2 declaration 0x2392900
void AddStatusIcon(const char * statusName, GameCore::TeamTypes subTeamID, GameEffects::LocalizedString & str, const GameCore::Player::TeamMap & teamsMap, xp2::Type<"GameEffects::Requirements::Victory::GetScoreFunction"> scoringFunction);
// XP2 declaration 0x23929e0
void CalculatePoints(xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & team_points, const GameCore::Player::TeamMap & teamsMap, xp2::Type<"GameEffects::Requirements::Victory::GetScoreFunction"> scoringFunction);
// XP2 declaration 0x2392b30
int GetScoreForTeam(xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & team_scores, GameCore::TeamTypes teamId);
// XP2 declaration 0x2392ba0
void FilterByHighestScore(xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & team_scores);
// XP2 declaration 0x2392c40
bool ContainsTeam(xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & team_scores, GameCore::TeamTypes teamId);
// XP2 declaration 0x23930f0
void CalculatePoints(xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & team_points, const xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & teamsScoreList, xp2::Type<"GameEffects::Requirements::Victory::GetScoreFunction"> scoringFunction);
// XP2 declaration 0x2393210
GameCore::PlayerTypes FindLowestPlayerID(const GameCore::Player::List * teamMembers);
// XP2 declaration 0x2394980
bool CheckTeamPointsSumLead(const GameEffects::ModifierObjectReference & context, const GameEffects::ModifierObjectReference & subject, int & subjectPoints, xp2::Type<"GameEffects::Requirements::Victory::TeamListPtrVec"> & tiedTeams, xp2::Type<"GameEffects::Requirements::Victory::GetScoreFunction"> getScoreFunc);
// XP2 declaration 0x2394fa0
bool ScoreTieBreaker(xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & team_scores, GameCore::TeamTypes my_team);
// XP2 declaration 0x2398b10
void AwardPoints(xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & team_points, xp2::Type<"GameEffects::Requirements::Victory::TeamScoreVec"> & team_curScore);
} // namespace xp2::GameEffects::Requirements::Victory

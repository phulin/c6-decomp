#pragma once

#include "Libraries.hpp"

#include "GameCore/Player/List.hpp"
#include "GameCore/Player/TeamMap.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/TeamTypes.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/Requirements/Victory/GetScoreFunction.hpp"
#include "GameEffects/Requirements/Victory/TeamListPtrVec.hpp"
#include "GameEffects/Requirements/Victory/TeamScoreVec.hpp"
#include "uint.hpp"

namespace GameEffects::Requirements::Victory {

// XP2 declaration 0x2392900
void AddStatusIcon(const char * statusName, GameCore::TeamTypes subTeamID, GameEffects::LocalizedString & str, const GameCore::Player::TeamMap & teamsMap, GameEffects::Requirements::Victory::GetScoreFunction scoringFunction);
// XP2 declaration 0x2398b10
void AwardPoints(GameEffects::Requirements::Victory::TeamScoreVec & team_points, GameEffects::Requirements::Victory::TeamScoreVec & team_curScore);
// XP2 declaration 0x2392830
uint CalcTeamPointsSum(const GameCore::Player::List * teamMembers, GameEffects::Requirements::Victory::GetScoreFunction getScoreFunc);
// XP2 declaration 0x23929e0
void CalculatePoints(GameEffects::Requirements::Victory::TeamScoreVec & team_points, const GameCore::Player::TeamMap & teamsMap, GameEffects::Requirements::Victory::GetScoreFunction scoringFunction);
// XP2 declaration 0x23930f0
void CalculatePoints(GameEffects::Requirements::Victory::TeamScoreVec & team_points, const GameEffects::Requirements::Victory::TeamScoreVec & teamsScoreList, GameEffects::Requirements::Victory::GetScoreFunction scoringFunction);
// XP2 declaration 0x2394980
bool CheckTeamPointsSumLead(const GameEffects::ModifierObjectReference & context, const GameEffects::ModifierObjectReference & subject, int & subjectPoints, GameEffects::Requirements::Victory::TeamListPtrVec & tiedTeams, GameEffects::Requirements::Victory::GetScoreFunction getScoreFunc);
// XP2 declaration 0x2392c40
bool ContainsTeam(GameEffects::Requirements::Victory::TeamScoreVec & team_scores, GameCore::TeamTypes teamId);
// XP2 declaration 0x2392ba0
void FilterByHighestScore(GameEffects::Requirements::Victory::TeamScoreVec & team_scores);
// XP2 declaration 0x2393210
GameCore::PlayerTypes FindLowestPlayerID(const GameCore::Player::List * teamMembers);
// XP2 declaration 0x2392b30
int GetScoreForTeam(GameEffects::Requirements::Victory::TeamScoreVec & team_scores, GameCore::TeamTypes teamId);
// XP2 declaration 0x2394fa0
bool ScoreTieBreaker(GameEffects::Requirements::Victory::TeamScoreVec & team_scores, GameCore::TeamTypes my_team);

} // namespace GameEffects::Requirements::Victory

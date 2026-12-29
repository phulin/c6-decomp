#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_Victory_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_Victory_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_Victory_Helpers.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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

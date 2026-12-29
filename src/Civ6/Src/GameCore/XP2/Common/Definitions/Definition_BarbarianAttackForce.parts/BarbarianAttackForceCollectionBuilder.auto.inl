#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
namespace GameCore::Definition {
inline const char * BarbarianAttackForceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianAttackForces";
}
}
namespace GameCore::Definition {
inline const char * BarbarianAttackForceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AttackForceType, MaxTargetDifficulty, MeleeTag, MinTargetDifficulty, NumMeleeUnits, "
           "NumRangeUnits, NumSiegeUnits, NumSupportUnits, RaidingForce, RangeTag, SiegeTag, SpawnRate, "
           "SupportTag FROM BarbarianAttackForces ORDER BY rowid";
}
}

#pragma once
#include "GameCore/Definition/BarbarianAttackForceCollectionBuilder.hpp"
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

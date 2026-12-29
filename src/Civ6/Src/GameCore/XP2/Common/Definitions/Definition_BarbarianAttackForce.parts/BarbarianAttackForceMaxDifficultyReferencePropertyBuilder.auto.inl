#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.parts/BarbarianAttackForceMaxDifficultyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianAttackForce.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
namespace GameCore::Definition {
inline const char * BarbarianAttackForceMaxDifficultyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Difficulties as T1 "
           "inner join BarbarianAttackForces as T2 on T2.MaxTargetDifficulty = T1.DifficultyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BarbarianAttackForceMaxDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianAttackForce * row, const GameCore::Definition::Difficulty * value) {
    row->SetMaxDifficultyReference(value);
}
}

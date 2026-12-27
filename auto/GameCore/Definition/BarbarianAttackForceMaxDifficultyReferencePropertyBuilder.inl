#pragma once
#include "GameCore/Definition/BarbarianAttackForceMaxDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/Difficulty.hpp"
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

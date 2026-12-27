#pragma once
#include "GameCore/Definition/BarbarianAttackForceMinDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/Difficulty.hpp"
namespace GameCore::Definition {
inline const char * BarbarianAttackForceMinDifficultyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Difficulties as T1 "
           "inner join BarbarianAttackForces as T2 on T2.MinTargetDifficulty = T1.DifficultyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BarbarianAttackForceMinDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianAttackForce * row, const GameCore::Definition::Difficulty * value) {
    row->SetMinDifficultyReference(value);
}
}

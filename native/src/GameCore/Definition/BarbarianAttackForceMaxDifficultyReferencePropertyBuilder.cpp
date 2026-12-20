#include "GameCore/Definition/BarbarianAttackForceMaxDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/Difficulty.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22832e0
const char * BarbarianAttackForceMaxDifficultyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Difficulties as T1 "
           "inner join BarbarianAttackForces as T2 on T2.MaxTargetDifficulty = T1.DifficultyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2283320
void BarbarianAttackForceMaxDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianAttackForce * row, const GameCore::Definition::Difficulty * value) {
    row->SetMaxDifficultyReference(value);
}

} // namespace GameCore::Definition

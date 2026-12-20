#include "GameCore/Definition/BonusMinorStartingUnitDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/BonusMinorStartingUnit.hpp"
#include "GameCore/Definition/Difficulty.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2284110
const char * BonusMinorStartingUnitDifficultyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Difficulties as T1 "
           "inner join BonusMinorStartingUnits as T2 on T2.MinDifficulty = T1.DifficultyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2284150
void BonusMinorStartingUnitDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::BonusMinorStartingUnit * row, const GameCore::Definition::Difficulty * value) {
    row->SetDifficultyReference(value);
}

} // namespace GameCore::Definition

#include "GameCore/Definition/MajorStartingUnitDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/major_starting_unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22997d0
const char* MajorStartingUnitDifficultyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Difficulties as T1 "
           "inner join MajorStartingUnits as T2 on T2.MinDifficulty = T1.DifficultyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2299800
void MajorStartingUnitDifficultyReferencePropertyBuilder::AssignProperty(
    MajorStartingUnit* row, const Difficulty* value) {
    row->SetDifficultyReference(value);
}

} // namespace GameCore::Definition

#include "GameCore/Definition/StartingBuildingDifficultyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/starting_building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23211e0
const char* StartingBuildingDifficultyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Difficulties as T1 "
           "inner join StartingBuildings as T2 on T2.MinDifficulty = T1.DifficultyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x23211f0
void StartingBuildingDifficultyReferencePropertyBuilder::AssignProperty(
    StartingBuilding* row, const Difficulty* value) {
    row->SetDifficultyReference(value);
}

} // namespace GameCore::Definition

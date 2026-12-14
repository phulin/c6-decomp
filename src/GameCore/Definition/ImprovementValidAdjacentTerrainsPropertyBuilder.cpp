#include "GameCore/Definition/ImprovementValidAdjacentTerrainsPropertyBuilder.hpp"
#include "GameCore/Definition/improvement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2297b50
const char* ImprovementValidAdjacentTerrainsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidAdjacentTerrains as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2297be0
void ImprovementValidAdjacentTerrainsPropertyBuilder::AssignProperty(
    Improvement* row, Improvement_ValidAdjacentTerrainReferenceCollection&& value) {
    row->SetValidAdjacentTerrains(std::move(value));
}

} // namespace GameCore::Definition

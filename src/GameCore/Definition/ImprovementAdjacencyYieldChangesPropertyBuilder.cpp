#include "GameCore/Definition/ImprovementAdjacencyYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/improvement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2296c70
const char* ImprovementAdjacencyYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_Adjacencies as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2296d20
void ImprovementAdjacencyYieldChangesPropertyBuilder::AssignProperty(
    Improvement* row, Improvement_AdjacencyReferenceCollection&& value) {
    row->SetAdjacencyYieldChanges(std::move(value));
}

} // namespace GameCore::Definition

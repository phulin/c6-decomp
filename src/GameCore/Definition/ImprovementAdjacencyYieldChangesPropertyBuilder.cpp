#include <utility>
#include "GameCore/Definition/ImprovementAdjacencyYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Adjacency.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2296c70
const char * ImprovementAdjacencyYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_Adjacencies as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2296d20
void ImprovementAdjacencyYieldChangesPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges) {
    improvement->SetAdjacencyYieldChanges(std::move(adjacencyYieldChanges));
}

} // namespace GameCore::Definition

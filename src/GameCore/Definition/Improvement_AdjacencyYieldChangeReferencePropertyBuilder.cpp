#include "GameCore/Definition/Improvement_AdjacencyYieldChangeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Improvement_Adjacency.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22989e0
const char * Improvement_AdjacencyYieldChangeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Adjacency_YieldChanges as T1 "
           "inner join Improvement_Adjacencies as T2 on T2.YieldChangeId = T1.ID "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2298a10
void Improvement_AdjacencyYieldChangeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_Adjacency * row, const GameCore::Definition::Adjacency_YieldChange * value) {
    row->SetYieldChangeReference(value);
}

} // namespace GameCore::Definition

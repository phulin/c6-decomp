#include "GameCore/Definition/District_AdjacencyYieldChangeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/District_Adjacency.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228fa10
const char * District_AdjacencyYieldChangeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Adjacency_YieldChanges as T1 inner join District_Adjacencies as T2 "
           "on T2.YieldChangeId = T1.ID where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228fa90
void District_AdjacencyYieldChangeReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_Adjacency * row, const GameCore::Definition::Adjacency_YieldChange * change) {
    row->SetYieldChangeReference(change);
}

} // namespace GameCore::Definition

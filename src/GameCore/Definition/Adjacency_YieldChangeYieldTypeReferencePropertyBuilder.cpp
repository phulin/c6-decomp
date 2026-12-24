#include "GameCore/Definition/Adjacency_YieldChangeYieldTypeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22821e0
const char * Adjacency_YieldChangeYieldTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22821f0
void Adjacency_YieldChangeYieldTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldTypeReference(value);
}

} // namespace GameCore::Definition

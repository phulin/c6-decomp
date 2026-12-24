#include "GameCore/Definition/Terrain_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23232c0
const char * Terrain_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Terrain_YieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x23232e0
void Terrain_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Terrain_YieldChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

} // namespace GameCore::Definition

#include "GameCore/Definition/Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Civic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2282090
const char * Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.ObsoleteCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22820a0
void Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacency_YieldChange * row, const GameCore::Definition::Civic * value) {
    row->SetObsoleteCivicReference(value);
}

} // namespace GameCore::Definition

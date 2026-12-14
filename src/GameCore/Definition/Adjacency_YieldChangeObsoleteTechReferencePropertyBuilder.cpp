#include "GameCore/Definition/Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/adjacency_yield_change.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22820c0
const char* Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Adjacency_YieldChanges as T2 on T2.ObsoleteTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22820d0
void Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder::AssignProperty(
    Adjacency_YieldChange* row, const Technology* value) {
    row->SetObsoleteTechReference(value);
}

} // namespace GameCore::Definition

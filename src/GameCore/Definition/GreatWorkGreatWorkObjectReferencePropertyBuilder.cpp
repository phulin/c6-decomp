#include "GameCore/Definition/GreatWorkGreatWorkObjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/great_work.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22964d0
const char* GreatWorkGreatWorkObjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorkObjectTypes as T1 "
           "inner join GreatWorks as T2 on T2.GreatWorkObjectType = T1.GreatWorkObjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22964e0
void GreatWorkGreatWorkObjectReferencePropertyBuilder::AssignProperty(
    GreatWork* row, const GreatWorkObjectType* value) {
    row->SetGreatWorkObjectReference(value);
}

} // namespace GameCore::Definition

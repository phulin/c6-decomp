#include "GameCore/Definition/GreatWork_ValidSubTypeObjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/great_work_valid_sub_type.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2296900
const char* GreatWork_ValidSubTypeObjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorkObjectTypes as T1 "
           "inner join GreatWork_ValidSubTypes as T2 on T2.GreatWorkObjectType = T1.GreatWorkObjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2296940
void GreatWork_ValidSubTypeObjectReferencePropertyBuilder::AssignProperty(
    GreatWork_ValidSubType* row, const GreatWorkObjectType* value) {
    row->SetObjectReference(value);
}

} // namespace GameCore::Definition

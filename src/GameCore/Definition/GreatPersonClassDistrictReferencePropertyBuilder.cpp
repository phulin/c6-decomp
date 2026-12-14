#include "GameCore/Definition/GreatPersonClassDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/great_person_class.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2295b40
const char* GreatPersonClassDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join GreatPersonClasses as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2295b70
void GreatPersonClassDistrictReferencePropertyBuilder::AssignProperty(
    GreatPersonClass* row, const District* value) {
    row->SetDistrictReference(value);
}

} // namespace GameCore::Definition

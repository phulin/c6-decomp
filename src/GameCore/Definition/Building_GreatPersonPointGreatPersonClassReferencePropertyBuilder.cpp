#include "GameCore/Definition/Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/building_great_person_point.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2287620
const char* Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonClasses as T1 "
           "inner join Building_GreatPersonPoints as T2 on T2.GreatPersonClassType = T1.GreatPersonClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2287680
void Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder::AssignProperty(
    Building_GreatPersonPoint* row, const GreatPersonClass* value) {
    row->SetGreatPersonClassReference(value);
}

} // namespace GameCore::Definition

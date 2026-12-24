#include "GameCore/Definition/District_GreatPersonPointDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District_GreatPersonPoint.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228fbb0
const char * District_GreatPersonPointDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join District_GreatPersonPoints as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228fbe0
void District_GreatPersonPointDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_GreatPersonPoint * row, const GameCore::Definition::District * value) {
    row->SetDistrictReference(value);
}

} // namespace GameCore::Definition

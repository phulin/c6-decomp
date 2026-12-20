#include "GameCore/Definition/District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District_CitizenGreatPersonPoint.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228fb00
const char * District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonClasses as T1 "
           "inner join District_CitizenGreatPersonPoints as T2 on T2.GreatPersonClassType = T1.GreatPersonClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228fb10
void District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_CitizenGreatPersonPoint * row, const GameCore::Definition::GreatPersonClass * value) {
    row->SetGreatPersonClassReference(value);
}

} // namespace GameCore::Definition

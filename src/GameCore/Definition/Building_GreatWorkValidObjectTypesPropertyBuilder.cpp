#include "GameCore/Definition/Building_GreatWorkValidObjectTypesPropertyBuilder.hpp"
#include "GameCore/Definition/building_great_work.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22876b0
const char* Building_GreatWorkValidObjectTypesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorkObjectTypes as T1 "
           "inner join GreatWork_ValidSubTypes as T2 on T2.GreatWorkObjectType = T1.GreatWorkObjectType "
           "inner join GreatWorkSlotTypes as T3 on T3.GreatWorkSlotType = T2.GreatWorkSlotType "
           "inner join Building_GreatWorks as T4 on T4.GreatWorkSlotType = T3.GreatWorkSlotType "
           "where T4.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2287760
void Building_GreatWorkValidObjectTypesPropertyBuilder::AssignProperty(
    Building_GreatWork* row, GreatWorkObjectTypeReferenceCollection&& value) {
    row->SetValidObjectTypes(std::move(value));
}

} // namespace GameCore::Definition

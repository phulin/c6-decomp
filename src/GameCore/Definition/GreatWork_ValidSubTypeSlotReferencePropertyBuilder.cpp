#include "GameCore/Definition/GreatWork_ValidSubTypeSlotReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2296960
const char * GreatWork_ValidSubTypeSlotReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorkSlotTypes as T1 "
           "inner join GreatWork_ValidSubTypes as T2 on T2.GreatWorkSlotType = T1.GreatWorkSlotType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22969c0
void GreatWork_ValidSubTypeSlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork_ValidSubType * row, const GameCore::Definition::GreatWorkSlotType * value) {
    row->SetSlotReference(value);
}

} // namespace GameCore::Definition

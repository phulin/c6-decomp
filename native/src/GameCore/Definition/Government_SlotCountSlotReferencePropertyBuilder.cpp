#include "GameCore/Definition/Government_SlotCountSlotReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2294e70
const char * Government_SlotCountSlotReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GovernmentSlots as T1 "
           "inner join Government_SlotCounts as T2 on T2.GovernmentSlotType = T1.GovernmentSlotType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2294ed0
void Government_SlotCountSlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government_SlotCount * row, const GameCore::Definition::GovernmentSlot * value) {
    row->SetSlotReference(value);
}

} // namespace GameCore::Definition

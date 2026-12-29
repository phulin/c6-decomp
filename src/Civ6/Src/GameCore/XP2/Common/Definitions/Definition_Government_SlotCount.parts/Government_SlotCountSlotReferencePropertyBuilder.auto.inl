#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.parts/Government_SlotCountSlotReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.h"
namespace GameCore::Definition {
inline const char * Government_SlotCountSlotReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GovernmentSlots as T1 "
           "inner join Government_SlotCounts as T2 on T2.GovernmentSlotType = T1.GovernmentSlotType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Government_SlotCountSlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government_SlotCount * row, const GameCore::Definition::GovernmentSlot * value) {
    row->SetSlotReference(value);
}
}

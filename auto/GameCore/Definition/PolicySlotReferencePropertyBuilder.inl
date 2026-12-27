#pragma once
#include "GameCore/Definition/PolicySlotReferencePropertyBuilder.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Policy.hpp"
namespace GameCore::Definition {
inline const char * PolicySlotReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GovernmentSlots as T1 "
           "inner join Policies as T2 on T2.GovernmentSlotType = T1.GovernmentSlotType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void PolicySlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy * row, const GameCore::Definition::GovernmentSlot * value) {
    row->SetSlotReference(value);
}
}

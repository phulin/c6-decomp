#pragma once
#include "GameCore/Definition/GovernmentGovernmentSlotsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Government.hpp"
namespace GameCore::Definition {
inline const char * GovernmentGovernmentSlotsReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Government_SlotCounts as T1 "
           "inner join Governments as T2 on T2.GovernmentType = T1.GovernmentType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void GovernmentGovernmentSlotsReferencePropertyBuilder::AssignProperty(Government * government, Government_SlotCountReferenceCollection && governmentSlotsReference) {
    government->SetGovernmentSlotsReference(std::move(governmentSlotsReference));
}
}

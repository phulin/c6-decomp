#include <utility>
#include "GameCore/Definition/GovernmentGovernmentSlotsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Player/Influence.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22949a0
const char * GovernmentGovernmentSlotsReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Government_SlotCounts as T1 "
           "inner join Governments as T2 on T2.GovernmentType = T1.GovernmentType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2294a50
void GovernmentGovernmentSlotsReferencePropertyBuilder::AssignProperty(Government * government, Government_SlotCountReferenceCollection && governmentSlotsReference) {
    government->SetGovernmentSlotsReference(std::move(governmentSlotsReference));
}

} // namespace GameCore::Definition

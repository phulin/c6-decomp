#include "GameCore/Definition/Government_SlotCountGovernmentReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2294e20
const char * Government_SlotCountGovernmentReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governments as T1 "
           "inner join Government_SlotCounts as T2 on T2.GovernmentType = T1.GovernmentType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2294e50
void Government_SlotCountGovernmentReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government_SlotCount * row, const GameCore::Definition::Government * value) {
    row->SetGovernmentReference(value);
}

} // namespace GameCore::Definition

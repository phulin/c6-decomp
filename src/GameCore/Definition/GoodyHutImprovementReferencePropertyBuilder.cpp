#include "GameCore/Definition/GoodyHutImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/goody_hut.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22945c0
const char* GoodyHutImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join GoodyHuts as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2294600
void GoodyHutImprovementReferencePropertyBuilder::AssignProperty(
    GoodyHut* row, const Improvement* value) {
    row->SetImprovementReference(value);
}

} // namespace GameCore::Definition

#include "GameCore/Definition/DistrictAdjacencyAppealYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228d1e0
const char* DistrictAdjacencyAppealYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Adjacent_AppealYieldChanges as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228d290
void DistrictAdjacencyAppealYieldChangesPropertyBuilder::AssignProperty(
    District* row, Adjacent_AppealYieldChangeReferenceCollection&& value) {
    row->SetAdjacencyAppealYieldChanges(std::move(value));
}

} // namespace GameCore::Definition

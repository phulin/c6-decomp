#include "GameCore/Definition/DistrictReplaceBaseDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/district_replace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228f990
const char* DistrictReplaceBaseDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join DistrictReplaces as T2 on T2.ReplacesDistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228f9c0
void DistrictReplaceBaseDistrictReferencePropertyBuilder::AssignProperty(
    DistrictReplace* row, const District* value) {
    row->SetBaseDistrictReference(value);
}

} // namespace GameCore::Definition

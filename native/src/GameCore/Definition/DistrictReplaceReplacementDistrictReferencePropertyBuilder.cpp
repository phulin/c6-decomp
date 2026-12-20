#include "GameCore/Definition/DistrictReplaceReplacementDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228f9e0
const char * DistrictReplaceReplacementDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join DistrictReplaces as T2 on T2.CivUniqueDistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228f9f0
void DistrictReplaceReplacementDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::DistrictReplace * row, const GameCore::Definition::District * value) {
    row->SetReplacementDistrictReference(value);
}

} // namespace GameCore::Definition

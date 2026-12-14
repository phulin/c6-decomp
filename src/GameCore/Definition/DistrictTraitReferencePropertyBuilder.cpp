#include "GameCore/Definition/DistrictTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/district.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228f930
const char* DistrictTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join Districts as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x228f940
void DistrictTraitReferencePropertyBuilder::AssignProperty(
    District* row, const Trait* value) {
    row->SetTraitReference(value);
}

} // namespace GameCore::Definition

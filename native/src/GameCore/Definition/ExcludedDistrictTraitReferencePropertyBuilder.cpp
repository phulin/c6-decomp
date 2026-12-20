#include "GameCore/Definition/ExcludedDistrictTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ExcludedDistrict.hpp"
#include "GameCore/Definition/Trait.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2292850
const char * ExcludedDistrictTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join ExcludedDistricts as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2292880
void ExcludedDistrictTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExcludedDistrict * row, const GameCore::Definition::Trait * value) {
    row->SetTraitReference(value);
}

} // namespace GameCore::Definition

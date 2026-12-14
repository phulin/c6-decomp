#include "GameCore/Definition/BuildingTraitReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22862f0
const char* BuildingTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join Buildings as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2286300
void BuildingTraitReferencePropertyBuilder::AssignProperty(
    Building* row, const Trait* value) {
    row->SetTraitReference(value);
}

} // namespace GameCore::Definition

#include "GameCore/Definition/BuildingPrereqDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2285810
const char * BuildingPrereqDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Buildings as T2 on T2.PrereqDistrict = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2285820
void BuildingPrereqDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::District * value) {
    row->SetPrereqDistrictReference(value);
}

} // namespace GameCore::Definition

#include "GameCore/Definition/ProjectPrereqDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229b330
const char * ProjectPrereqDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Projects as T2 on T2.PrereqDistrict = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229b340
void ProjectPrereqDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * row, const GameCore::Definition::District * value) {
    row->SetPrereqDistrictReference(value);
}

} // namespace GameCore::Definition

#include "GameCore/Definition/BuildingPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22857e0
const char * BuildingPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Buildings as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x22857f0
void BuildingPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

} // namespace GameCore::Definition

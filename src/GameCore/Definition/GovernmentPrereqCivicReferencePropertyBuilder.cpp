#include "GameCore/Definition/GovernmentPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Player/Influence.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2294d70
const char * GovernmentPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Governments as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2294d80
void GovernmentPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

} // namespace GameCore::Definition

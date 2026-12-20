#include "GameCore/Definition/UnitPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2324430
const char * UnitPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Units as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2324440
void UnitPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

} // namespace GameCore::Definition

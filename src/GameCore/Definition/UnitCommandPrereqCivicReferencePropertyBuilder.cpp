#include "GameCore/Definition/UnitCommandPrereqCivicReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/UnitCommand.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2324de0
const char * UnitCommandPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join UnitCommands as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2324df0
void UnitCommandPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCommand * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

} // namespace GameCore::Definition

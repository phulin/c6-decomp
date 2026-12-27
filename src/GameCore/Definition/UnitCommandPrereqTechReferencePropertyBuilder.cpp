#include "GameCore/Definition/UnitCommandPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitCommand.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2324e10
const char * UnitCommandPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join UnitCommands as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2324e20
void UnitCommandPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCommand * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

} // namespace GameCore::Definition

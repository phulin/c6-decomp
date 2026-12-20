#include "GameCore/Definition/HeroClassUnitCommandUnitCommandReferencePropertyBuilder.hpp"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"
#include "GameCore/Definition/UnitCommand.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2296be0
const char * HeroClassUnitCommandUnitCommandReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitCommands as T1 "
           "inner join HeroClassUnitCommands as T2 on T2.UnitCommandType = T1.CommandType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2296c40
void HeroClassUnitCommandUnitCommandReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClassUnitCommand * row, const GameCore::Definition::UnitCommand * value) {
    row->SetUnitCommandReference(value);
}

} // namespace GameCore::Definition

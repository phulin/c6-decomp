#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.parts/HeroClassUnitCommandUnitCommandReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
namespace GameCore::Definition {
inline const char * HeroClassUnitCommandUnitCommandReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitCommands as T1 "
           "inner join HeroClassUnitCommands as T2 on T2.UnitCommandType = T1.CommandType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void HeroClassUnitCommandUnitCommandReferencePropertyBuilder::AssignProperty(GameCore::Definition::HeroClassUnitCommand * row, const GameCore::Definition::UnitCommand * value) {
    row->SetUnitCommandReference(value);
}
}

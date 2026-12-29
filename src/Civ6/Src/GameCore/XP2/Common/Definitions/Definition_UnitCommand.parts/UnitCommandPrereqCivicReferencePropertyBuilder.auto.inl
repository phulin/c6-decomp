#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.parts/UnitCommandPrereqCivicReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
namespace GameCore::Definition {
inline const char * UnitCommandPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join UnitCommands as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void UnitCommandPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCommand * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}
}

#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitStrategicResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
namespace GameCore::Definition {
inline const char * UnitStrategicResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Units as T2 on T2.StrategicResource = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void UnitStrategicResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * row, const GameCore::Definition::Resource * value) {
    row->SetStrategicResourceReference(value);
}
}

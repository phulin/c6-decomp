#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
namespace GameCore::Definition {
inline const char * Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Buildings_XP2 as T2 on T2.ResourceTypeConvertedToPower = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_XP2 * row, const GameCore::Definition::Resource * value) {
    row->SetResourceTypeConvertedToPowerReference(value);
}
}

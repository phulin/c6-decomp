#pragma once
#include "GameCore/Definition/Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Resource.hpp"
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

#pragma once
#include "GameCore/Definition/Unit_XP2ResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
namespace GameCore::Definition {
inline const char * Unit_XP2ResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Units_XP2 as T2 on T2.ResourceMaintenanceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Unit_XP2ResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit_XP2 * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}
}

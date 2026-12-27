#pragma once
#include "GameCore/Definition/BuildingAdjacentResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Resource.hpp"
namespace GameCore::Definition {
inline const char * BuildingAdjacentResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Buildings as T2 on T2.AdjacentResource = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BuildingAdjacentResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::Resource * value) {
    row->SetAdjacentResourceReference(value);
}
}

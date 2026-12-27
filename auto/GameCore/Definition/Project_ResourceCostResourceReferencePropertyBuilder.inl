#pragma once
#include "GameCore/Definition/Project_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project_ResourceCost.hpp"
#include "GameCore/Definition/Resource.hpp"
namespace GameCore::Definition {
inline const char * Project_ResourceCostResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Project_ResourceCosts as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Project_ResourceCostResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_ResourceCost * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}
}

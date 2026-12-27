#pragma once
#include "GameCore/Definition/Resource_ConsumptionResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
namespace GameCore::Definition {
inline const char * Resource_ConsumptionResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Resource_Consumption as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Resource_ConsumptionResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Consumption * resource_Consumption, const GameCore::Definition::Resource * resourceReference) {
    resource_Consumption->SetResourceReference(resourceReference);
}
}

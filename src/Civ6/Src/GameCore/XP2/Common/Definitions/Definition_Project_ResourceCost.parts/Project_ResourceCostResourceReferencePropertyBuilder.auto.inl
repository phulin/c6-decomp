#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.parts/Project_ResourceCostResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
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

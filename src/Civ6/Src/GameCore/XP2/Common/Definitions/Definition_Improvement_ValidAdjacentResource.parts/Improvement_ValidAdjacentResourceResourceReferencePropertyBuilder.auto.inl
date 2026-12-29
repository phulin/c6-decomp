#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentResource.parts/Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
namespace GameCore::Definition {
inline const char * Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Improvement_ValidAdjacentResources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}
}

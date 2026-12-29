#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.parts/Resource_ConditionResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.h"
namespace GameCore::Definition {
inline const char * Resource_ConditionResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Resource_Conditions as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Resource_ConditionResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Condition * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}
}

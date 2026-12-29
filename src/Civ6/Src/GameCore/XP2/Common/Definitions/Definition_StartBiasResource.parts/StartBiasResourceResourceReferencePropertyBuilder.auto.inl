#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasResource.parts/StartBiasResourceResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasResource.h"
namespace GameCore::Definition {
inline const char * StartBiasResourceResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join StartBiasResources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void StartBiasResourceResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasResource * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}
}

#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribeRequiredResourceReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
namespace GameCore::Definition {
inline const char * BarbarianTribeRequiredResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join BarbarianTribes as T2 on T2.RequiredResource = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BarbarianTribeRequiredResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe * row, const GameCore::Definition::Resource * value) {
    row->SetRequiredResourceReference(value);
}
}

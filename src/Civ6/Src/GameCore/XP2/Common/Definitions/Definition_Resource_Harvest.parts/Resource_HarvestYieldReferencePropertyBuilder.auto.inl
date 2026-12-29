#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.parts/Resource_HarvestYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Harvest.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
namespace GameCore::Definition {
inline const char * Resource_HarvestYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Resource_Harvests as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Resource_HarvestYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Harvest * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}
}

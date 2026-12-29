#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.parts/Feature_RemoveYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
namespace GameCore::Definition {
inline const char * Feature_RemoveYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Feature_Removes as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Feature_RemoveYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_Remove * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}
}

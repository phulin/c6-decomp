#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPurchaseYieldReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
namespace GameCore::Definition {
inline const char * BuildingPurchaseYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Buildings as T2 on T2.PurchaseYield = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BuildingPurchaseYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::Yield * value) {
    row->SetPurchaseYieldReference(value);
}
}

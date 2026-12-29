#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.parts/TechnologyRandomCostTechnologyReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.h"
namespace GameCore::Definition {
inline const char * TechnologyRandomCostTechnologyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join TechnologyRandomCosts as T2 on T2.TechnologyType = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void TechnologyRandomCostTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::TechnologyRandomCost * row, const GameCore::Definition::Technology * value) {
    row->SetTechnologyReference(value);
}
}

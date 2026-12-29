#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
namespace GameCore::Definition {
inline const char * ImprovementYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_YieldChanges as T1 "
           "inner join Improvements as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ImprovementYieldChangesPropertyBuilder::AssignProperty(Improvement * improvement, Improvement_YieldChangeReferenceCollection && yieldChanges) {
    improvement->SetYieldChanges(std::move(yieldChanges));
}
}

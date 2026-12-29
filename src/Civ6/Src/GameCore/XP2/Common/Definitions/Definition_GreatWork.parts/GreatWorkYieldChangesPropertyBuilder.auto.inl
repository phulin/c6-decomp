#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkYieldChangesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
namespace GameCore::Definition {
inline const char * GreatWorkYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWork_YieldChanges as T1 "
           "inner join GreatWorks as T2 on T2.GreatWorkType = T1.GreatWorkType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void GreatWorkYieldChangesPropertyBuilder::AssignProperty(GreatWork * greatWork, GreatWork_YieldChangeReferenceCollection && yieldChanges) {
    greatWork->SetYieldChanges(std::move(yieldChanges));
}
}

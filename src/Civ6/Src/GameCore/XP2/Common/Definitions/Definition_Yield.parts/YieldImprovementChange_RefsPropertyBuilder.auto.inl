#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/YieldImprovementChange_RefsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
namespace GameCore::Definition {
inline const char * YieldImprovementChange_RefsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_BonusYieldChanges as T1 "
           "inner join Yields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void YieldImprovementChange_RefsPropertyBuilder::AssignProperty(Yield * yield, Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs) {
    yield->SetImprovementChange_Refs(std::move(improvementChange_Refs));
}
}

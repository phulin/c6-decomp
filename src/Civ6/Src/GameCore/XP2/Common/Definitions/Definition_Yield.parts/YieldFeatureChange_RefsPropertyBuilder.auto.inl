#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/YieldFeatureChange_RefsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
namespace GameCore::Definition {
inline const char * YieldFeatureChange_RefsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Feature_YieldChanges as T1 "
           "inner join Yields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void YieldFeatureChange_RefsPropertyBuilder::AssignProperty(Yield * yield, Feature_YieldChangeReferenceCollection && featureChange_Refs) {
    yield->SetFeatureChange_Refs(std::move(featureChange_Refs));
}
}

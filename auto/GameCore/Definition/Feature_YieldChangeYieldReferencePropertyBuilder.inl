#pragma once
#include "GameCore/Definition/Feature_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/Yield.hpp"
namespace GameCore::Definition {
inline const char * Feature_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Feature_YieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Feature_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_YieldChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}
}

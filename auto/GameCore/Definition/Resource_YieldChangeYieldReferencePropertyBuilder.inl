#pragma once
#include "GameCore/Definition/Resource_YieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/Yield.hpp"
namespace GameCore::Definition {
inline const char * Resource_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Resource_YieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Resource_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_YieldChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}
}

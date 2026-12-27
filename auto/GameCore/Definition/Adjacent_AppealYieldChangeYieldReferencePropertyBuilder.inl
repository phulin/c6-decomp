#pragma once
#include "GameCore/Definition/Adjacent_AppealYieldChangeYieldReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Adjacent_AppealYieldChange.hpp"
#include "GameCore/Definition/Yield.hpp"
namespace GameCore::Definition {
inline const char * Adjacent_AppealYieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Adjacent_AppealYieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Adjacent_AppealYieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacent_AppealYieldChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}
}

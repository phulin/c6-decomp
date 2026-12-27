#pragma once
#include "GameCore/Definition/ImprovementYieldFromAppealReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
namespace GameCore::Definition {
inline const char * ImprovementYieldFromAppealReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Improvements as T2 on T2.YieldFromAppeal = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void ImprovementYieldFromAppealReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement * row, const GameCore::Definition::Yield * value) {
    row->SetYieldFromAppealReference(value);
}
}

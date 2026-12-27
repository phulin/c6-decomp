#pragma once
#include "GameCore/Definition/BoostImprovementReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/Improvement.hpp"
namespace GameCore::Definition {
inline const char * BoostImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Boosts as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BoostImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}
}

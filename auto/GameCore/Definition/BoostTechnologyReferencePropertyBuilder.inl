#pragma once
#include "GameCore/Definition/BoostTechnologyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline const char * BoostTechnologyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Boosts as T2 on T2.TechnologyType = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BoostTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::Technology * value) {
    row->SetTechnologyReference(value);
}
}

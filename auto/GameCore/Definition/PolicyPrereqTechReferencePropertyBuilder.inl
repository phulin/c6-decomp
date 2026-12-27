#pragma once
#include "GameCore/Definition/PolicyPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline const char * PolicyPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Policies as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void PolicyPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Policy * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}
}

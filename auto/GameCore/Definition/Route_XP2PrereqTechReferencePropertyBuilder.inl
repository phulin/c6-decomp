#pragma once
#include "GameCore/Definition/Route_XP2PrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Route_XP2.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline const char * Route_XP2PrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Routes_XP2 as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Route_XP2PrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_XP2 * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}
}

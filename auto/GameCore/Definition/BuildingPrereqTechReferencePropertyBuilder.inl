#pragma once
#include "GameCore/Definition/BuildingPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline const char * BuildingPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Buildings as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BuildingPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}
}

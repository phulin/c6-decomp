#pragma once
#include "GameCore/Definition/ProjectPrereqTechReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline const char * ProjectPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Projects as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void ProjectPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}
}

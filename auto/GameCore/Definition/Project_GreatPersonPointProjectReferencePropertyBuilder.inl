#pragma once
#include "GameCore/Definition/Project_GreatPersonPointProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
namespace GameCore::Definition {
inline const char * Project_GreatPersonPointProjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Project_GreatPersonPoints as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void Project_GreatPersonPointProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_GreatPersonPoint * row, const GameCore::Definition::Project * value) {
    row->SetProjectReference(value);
}
}

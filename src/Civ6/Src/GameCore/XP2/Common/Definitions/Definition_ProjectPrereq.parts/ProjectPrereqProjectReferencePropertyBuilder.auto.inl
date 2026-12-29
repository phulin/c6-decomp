#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.parts/ProjectPrereqProjectReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"
namespace GameCore::Definition {
inline const char * ProjectPrereqProjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join ProjectPrereqs as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void ProjectPrereqProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::ProjectPrereq * row, const GameCore::Definition::Project * value) {
    row->SetProjectReference(value);
}
}

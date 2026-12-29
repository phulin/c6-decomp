#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"
namespace GameCore::Definition {
inline const char * ProjectPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ProjectPrereqs";
}
}
namespace GameCore::Definition {
inline const char * ProjectPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MinimumPlayerInstances, PrereqProjectType, ProjectType FROM ProjectPrereqs ORDER BY "
           "rowid";
}
}

#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.h"
namespace GameCore::Definition {
inline const char * TechnologyPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TechnologyPrereqs";
}
}
namespace GameCore::Definition {
inline const char * TechnologyPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PrereqTech, Technology FROM TechnologyPrereqs ORDER BY rowid";
}
}

#pragma once
#include "GameCore/Definition/TechnologyPrereqCollectionBuilder.hpp"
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

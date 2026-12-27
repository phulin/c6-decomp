#pragma once
#include "GameCore/Definition/CivicPrereqCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * CivicPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivicPrereqs";
}
}
namespace GameCore::Definition {
inline const char * CivicPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Civic, PrereqCivic FROM CivicPrereqs ORDER BY rowid";
}
}

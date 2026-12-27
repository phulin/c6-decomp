#pragma once
#include "GameCore/Definition/BoostNameCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * BoostNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BoostNames";
}
}
namespace GameCore::Definition {
inline const char * BoostNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BoostType, BoostValue FROM BoostNames ORDER BY rowid";
}
}

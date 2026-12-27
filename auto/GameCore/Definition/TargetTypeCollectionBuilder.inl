#pragma once
#include "GameCore/Definition/TargetTypeCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * TargetTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TargetTypes";
}
}
namespace GameCore::Definition {
inline const char * TargetTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TargetType FROM TargetTypes ORDER BY rowid";
}
}

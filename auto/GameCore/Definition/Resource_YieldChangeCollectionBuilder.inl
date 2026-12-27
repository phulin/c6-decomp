#pragma once
#include "GameCore/Definition/Resource_YieldChangeCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Resource_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_YieldChanges";
}
}
namespace GameCore::Definition {
inline const char * Resource_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ResourceType, YieldChange, YieldType FROM Resource_YieldChanges ORDER BY rowid";
}
}

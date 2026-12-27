#pragma once
#include "GameCore/Definition/Unit_RebellionTagCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Unit_RebellionTagCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Unit_RebellionTags";
}
}
namespace GameCore::Definition {
inline const char * Unit_RebellionTagCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ForbiddenTag, NumCreated, RebellionLevel, Tag FROM Unit_RebellionTags ORDER BY rowid";
}
}

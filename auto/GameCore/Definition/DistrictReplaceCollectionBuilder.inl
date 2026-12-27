#pragma once
#include "GameCore/Definition/DistrictReplaceCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * DistrictReplaceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DistrictReplaces";
}
}
namespace GameCore::Definition {
inline const char * DistrictReplaceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivUniqueDistrictType, ReplacesDistrictType FROM DistrictReplaces ORDER BY rowid";
}
}

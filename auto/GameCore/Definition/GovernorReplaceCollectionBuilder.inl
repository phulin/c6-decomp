#pragma once
#include "GameCore/Definition/GovernorReplaceCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GovernorReplaceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorReplaces";
}
}
namespace GameCore::Definition {
inline const char * GovernorReplaceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ReplacesGovernorType, UniqueGovernorType FROM GovernorReplaces ORDER BY rowid";
}
}

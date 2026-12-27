#pragma once
#include "GameCore/Definition/GovernmentBonusNameCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GovernmentBonusNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernmentBonusNames";
}
}
namespace GameCore::Definition {
inline const char * GovernmentBonusNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernmentBonusType FROM GovernmentBonusNames ORDER BY rowid";
}
}

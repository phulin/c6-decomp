#pragma once
#include "GameCore/Definition/MinorCivBonusCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * MinorCivBonusCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MinorCivBonuses";
}
}
namespace GameCore::Definition {
inline const char * MinorCivBonusCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MinorCivBonusType, Name FROM MinorCivBonuses ORDER BY rowid";
}
}

#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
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

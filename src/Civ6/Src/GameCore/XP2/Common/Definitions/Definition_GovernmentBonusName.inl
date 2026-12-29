#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentBonusName.h"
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

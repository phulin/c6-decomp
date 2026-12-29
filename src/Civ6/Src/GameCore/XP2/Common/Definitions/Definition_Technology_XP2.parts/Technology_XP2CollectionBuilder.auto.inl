#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology_XP2.h"
namespace GameCore::Definition {
inline const char * Technology_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Technologies_XP2";
}
}
namespace GameCore::Definition {
inline const char * Technology_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, HiddenUntilPrereqComplete, RandomPrereqs, TechnologyType FROM Technologies_XP2 ORDER "
           "BY rowid";
}
}

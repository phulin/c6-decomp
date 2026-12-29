#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.h"
namespace GameCore::Definition {
inline const char * DiplomaticVisibilitySource_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticVisibilitySources_XP1";
}
}
namespace GameCore::Definition {
inline const char * DiplomaticVisibilitySource_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TradePostTrait, VisibilitySourceType FROM DiplomaticVisibilitySources_XP1 ORDER BY "
           "rowid";
}
}

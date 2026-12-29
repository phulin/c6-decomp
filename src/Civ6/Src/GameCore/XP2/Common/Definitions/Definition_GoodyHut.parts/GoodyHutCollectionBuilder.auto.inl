#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
namespace GameCore::Definition {
inline const char * GoodyHutCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GoodyHuts";
}
}
namespace GameCore::Definition {
inline const char * GoodyHutCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GoodyHutType, ImprovementType, ShowMoment, Weight FROM GoodyHuts ORDER BY rowid";
}
}

#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.h"
namespace GameCore::Definition {
inline const char * CoastalLowlandCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CoastalLowlands";
}
}
namespace GameCore::Definition {
inline const char * CoastalLowlandCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CoastalLowlandType, Description, FloodedEvent, Name, SubmergedEvent FROM "
           "CoastalLowlands ORDER BY rowid";
}
}

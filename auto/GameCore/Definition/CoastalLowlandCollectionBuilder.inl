#pragma once
#include "GameCore/Definition/CoastalLowlandCollectionBuilder.hpp"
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

#pragma once
#include "GameCore/Definition/ReligionCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * ReligionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Religions";
}
}
namespace GameCore::Definition {
inline const char * ReligionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Color, IconString, Name, Pantheon, ReligionType, RequiresCustomName FROM Religions "
           "ORDER BY rowid";
}
}

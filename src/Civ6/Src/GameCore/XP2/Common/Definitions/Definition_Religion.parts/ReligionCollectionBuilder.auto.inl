#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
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

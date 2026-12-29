#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassUnitCommand.h"
namespace GameCore::Definition {
inline const char * HeroClassUnitCommandCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from HeroClassUnitCommands";
}
}
namespace GameCore::Definition {
inline const char * HeroClassUnitCommandCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, HeroClassType, Passive, UnitCommandType FROM HeroClassUnitCommands ORDER BY rowid";
}
}

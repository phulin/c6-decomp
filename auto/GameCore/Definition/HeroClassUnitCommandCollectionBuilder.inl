#pragma once
#include "GameCore/Definition/HeroClassUnitCommandCollectionBuilder.hpp"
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

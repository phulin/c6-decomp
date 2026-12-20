#include "GameCore/Definition/HeroClassUnitCommandCollectionBuilder.hpp"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ff020
const char * HeroClassUnitCommandCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from HeroClassUnitCommands";
}

// Linux XP2 RVA 0x21ff030
const char * HeroClassUnitCommandCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, HeroClassType, Passive, UnitCommandType FROM HeroClassUnitCommands ORDER BY rowid";
}

} // namespace GameCore::Definition

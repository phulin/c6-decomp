#include "GameCore/Definition/HeroClassUnitCommandCollectionBuilder.hpp"
#include "Database/Interfaces.hpp"
#include "GameCore/Definition/HeroClassUnitCommand.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fef10
HeroClassUnitCommand* HeroClassUnitCommandCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<HeroClassUnitCommand>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetHeroClassType(query->GetText(1));
    row->SetIsPassive(query->ColumnType(2) == Database::Null ? std::nullopt : std::optional{query->GetBool(2)});
    row->SetUnitCommandType(query->GetText(3));
    return row.release();
}

// Linux XP2 RVA 0x21ff020
const char* HeroClassUnitCommandCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from HeroClassUnitCommands";
}

// Linux XP2 RVA 0x21ff030
const char* HeroClassUnitCommandCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, HeroClassType, Passive, UnitCommandType FROM HeroClassUnitCommands ORDER BY rowid";
}

} // namespace GameCore::Definition

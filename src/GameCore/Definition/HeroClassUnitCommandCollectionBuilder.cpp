#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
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

// Linux XP2 RVA 0x21fef10
HeroClassUnitCommand * HeroClassUnitCommandCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239e10
    auto* row = new HeroClassUnitCommand();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetHeroClassType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsPassive(Optional<bool>(nullptr));
    } else {
        row->SetIsPassive(Optional<bool>(query->GetBool(2)));
    }
    row->SetUnitCommandType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition

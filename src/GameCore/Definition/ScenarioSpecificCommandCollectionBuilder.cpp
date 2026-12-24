#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ScenarioSpecificCommandCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ScenarioSpecificCommand.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217060
GameCore::Definition::ScenarioSpecificCommand * ScenarioSpecificCommandCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226dc10
    auto* row = new ScenarioSpecificCommand();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCommandName(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTargetHeuristic(nullptr);
    } else {
        row->SetTargetHeuristic(query->GetText(2));
    }
    row->SetTraitName(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2217140
const char * ScenarioSpecificCommandCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ScenarioSpecificCommand";
}

// Linux XP2 RVA 0x2217150
const char * ScenarioSpecificCommandCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CommandName, TargetHeuristic, TraitName FROM ScenarioSpecificCommand ORDER BY rowid";
}

} // namespace GameCore::Definition

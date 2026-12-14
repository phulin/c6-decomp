#include "GameCore/Definition/ScenarioSpecificCommandCollectionBuilder.hpp"
#include "Database/Interfaces.hpp"
#include "GameCore/Definition/ScenarioSpecificCommand.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217060
ScenarioSpecificCommand* ScenarioSpecificCommandCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<ScenarioSpecificCommand>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCommandName(query->GetText(1));
    row->SetTargetHeuristic(query->ColumnType(2) == Database::Null ? nullptr : query->GetText(2));
    row->SetTraitName(query->GetText(3));
    return row.release();
}

// Linux XP2 RVA 0x2217140
const char* ScenarioSpecificCommandCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ScenarioSpecificCommand";
}

// Linux XP2 RVA 0x2217150
const char* ScenarioSpecificCommandCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CommandName, TargetHeuristic, TraitName FROM ScenarioSpecificCommand ORDER BY rowid";
}

} // namespace GameCore::Definition

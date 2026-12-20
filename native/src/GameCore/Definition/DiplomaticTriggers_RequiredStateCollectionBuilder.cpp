#include "GameCore/Definition/DiplomaticTriggers_RequiredStateCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticTriggers_RequiredState.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3ef0
GameCore::Definition::DiplomaticTriggers_RequiredState * DiplomaticTriggers_RequiredStateCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<DiplomaticTriggers_RequiredState>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetRequiredState(query->GetText(1));
    row->SetTriggerType(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x21f3f90
const char * DiplomaticTriggers_RequiredStateCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticTriggers_RequiredStates";
}

// Linux XP2 RVA 0x21f3fa0
const char * DiplomaticTriggers_RequiredStateCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, RequiredState, TriggerType FROM DiplomaticTriggers_RequiredStates ORDER BY rowid";
}

} // namespace GameCore::Definition

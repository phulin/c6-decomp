#include "GameCore/Definition/DiplomaticTriggeredTransitionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3d70
GameCore::Definition::DiplomaticTriggeredTransition * DiplomaticTriggeredTransitionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222d580
    auto* row = new DiplomaticTriggeredTransition();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationLevel(query->GetText(1));
    row->SetOpponentCivilizationLevel(query->GetText(2));
    row->SetTransitionState(query->GetText(3));
    row->SetTriggerType(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x21f3e50
const char * DiplomaticTriggeredTransitionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticTriggeredTransitions";
}

// Linux XP2 RVA 0x21f3e60
const char * DiplomaticTriggeredTransitionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationLevel, OpponentCivilizationLevel, TransitionState, TriggerType FROM "
           "DiplomaticTriggeredTransitions ORDER BY rowid";
}

} // namespace GameCore::Definition

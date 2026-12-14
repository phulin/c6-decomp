#include "GameCore/Definition/DiplomaticStateTransitionCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/diplomatic_state_transition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f38f0
DiplomaticStateTransition* DiplomaticStateTransitionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<DiplomaticStateTransition>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAllowTransitionCheck(query->ColumnType(1) == Database::Null ? nullptr : query->GetText(1));
    row->SetAllowTransitionMax(query->ColumnType(2) == Database::Null ? std::nullopt : std::optional{query->GetInt(2)});
    row->SetAllowTransitionMin(query->ColumnType(3) == Database::Null ? std::nullopt : std::optional{query->GetInt(3)});
    row->SetBaseState(query->GetText(4));
    row->SetOnTransitionAction(query->ColumnType(5) == Database::Null ? nullptr : query->GetText(5));
    row->SetRequireTransitionMax(query->ColumnType(6) == Database::Null ? std::nullopt : std::optional{query->GetInt(6)});
    row->SetRequireTransitionMin(query->ColumnType(7) == Database::Null ? std::nullopt : std::optional{query->GetInt(7)});
    row->SetThrottleTurns(query->GetInt(8));
    row->SetTransitionState(query->GetText(9));
    return row.release();
}

// Linux XP2 RVA 0x21f3bc0
const char* DiplomaticStateTransitionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticStateTransitions";
}

// Linux XP2 RVA 0x21f3bd0
const char* DiplomaticStateTransitionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowTransitionCheck, AllowTransitionMax, AllowTransitionMin, BaseState, "
           "OnTransitionAction, RequireTransitionMax, RequireTransitionMin, ThrottleTurns, TransitionState FROM "
           "DiplomaticStateTransitions ORDER BY rowid";
}

} // namespace GameCore::Definition

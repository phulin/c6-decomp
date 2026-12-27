#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticStateTransitionCollectionBuilder.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3bc0
const char * DiplomaticStateTransitionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticStateTransitions";
}

// Linux XP2 RVA 0x21f3bd0
const char * DiplomaticStateTransitionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowTransitionCheck, AllowTransitionMax, AllowTransitionMin, BaseState, "
           "OnTransitionAction, RequireTransitionMax, RequireTransitionMin, ThrottleTurns, TransitionState FROM "
           "DiplomaticStateTransitions ORDER BY rowid";
}

// Linux XP2 RVA 0x21f38f0
DiplomaticStateTransition * DiplomaticStateTransitionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222d0d0
    auto* row = new DiplomaticStateTransition();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAllowTransitionCheck(nullptr);
    } else {
        row->SetAllowTransitionCheck(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAllowTransitionMax(Optional<int>(nullptr));
    } else {
        row->SetAllowTransitionMax(Optional<int>(query->GetInt(2)));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAllowTransitionMin(Optional<int>(nullptr));
    } else {
        row->SetAllowTransitionMin(Optional<int>(query->GetInt(3)));
    }
    row->SetBaseState(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetOnTransitionAction(nullptr);
    } else {
        row->SetOnTransitionAction(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequireTransitionMax(Optional<int>(nullptr));
    } else {
        row->SetRequireTransitionMax(Optional<int>(query->GetInt(6)));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequireTransitionMin(Optional<int>(nullptr));
    } else {
        row->SetRequireTransitionMin(Optional<int>(query->GetInt(7)));
    }
    row->SetThrottleTurns(query->GetInt(8));
    row->SetTransitionState(query->GetText(9));
    return row;
}

} // namespace GameCore::Definition

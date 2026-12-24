#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticStateActionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3620
GameCore::Definition::DiplomaticStateAction * DiplomaticStateActionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222ce20
    auto* row = new DiplomaticStateAction();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAiAllowed(query->GetBool(1));
    row->SetCost(query->GetInt(2));
    row->SetDiplomaticActionType(query->GetInt(3));
    row->SetStateType(query->GetInt(4));
    row->SetIsTeamOnly(query->GetBool(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTransitionToState(nullptr);
    } else {
        row->SetTransitionToState(query->GetText(6));
    }
    row->SetWorth(query->GetInt(7));
    return row;
}

// Linux XP2 RVA 0x21f3770
const char * DiplomaticStateActionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticStateActions";
}

// Linux XP2 RVA 0x21f3780
const char * DiplomaticStateActionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AiAllowed, Cost, DiplomaticActionType, StateType, TeamOnly, TransitionToState, Worth "
           "FROM DiplomaticStateActions ORDER BY rowid";
}

} // namespace GameCore::Definition

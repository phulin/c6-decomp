#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/TurnPhaseCollectionBuilder.hpp"
#include "GameCore/Definition/TurnPhase.hpp"
#include "GameCore/Player/Processor.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a9b0
const char * TurnPhaseCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TurnPhases";
}

// Linux XP2 RVA 0x221a9c0
const char * TurnPhaseCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActiveSegmentType, ID, InactiveSegmentType, PhaseOrder, TurnMode, TurnPhaseType FROM "
           "TurnPhases ORDER BY rowid";
}

// Linux XP2 RVA 0x221a820
TurnPhase * TurnPhaseCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2272e60
    auto* row = new TurnPhase();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetActiveSegmentType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetID(Optional<int>(nullptr));
    } else {
        row->SetID(Optional<int>(query->GetInt(2)));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInactiveSegmentType(nullptr);
    } else {
        row->SetInactiveSegmentType(query->GetText(3));
    }
    row->SetPhaseOrder(query->GetInt(4));
    row->SetTurnMode(query->GetText(5));
    row->SetTurnPhaseType(query->GetText(6));
    return row;
}

} // namespace GameCore::Definition

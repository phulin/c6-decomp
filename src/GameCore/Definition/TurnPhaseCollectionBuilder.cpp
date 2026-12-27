#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/TurnPhaseCollectionBuilder.hpp"
#include "GameCore/Definition/TurnPhase.hpp"
#include "GameCore/Player/Processor.hpp"
#include "au/GameCore/Definition/TurnPhaseCollectionBuilder.cpp.h"

namespace GameCore::Definition {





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

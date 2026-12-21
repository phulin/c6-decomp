#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/TurnSegmentCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/TurnSegment.hpp"
#include "GameCore/Player/Processor.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221aad0
GameCore::Definition::TurnSegment * TurnSegmentCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2273130
    auto* row = new TurnSegment();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAllowStrategicCommands(query->GetBool(1));
    row->SetIsAllowTacticalCommands(query->GetBool(2));
    row->SetIsAllowTurnUnready(query->GetBool(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSound(nullptr);
    } else {
        row->SetSound(query->GetText(5));
    }
    row->SetTimeLimit_Base(query->GetInt(6));
    row->SetTimeLimit_PerCity(query->GetInt(7));
    row->SetTimeLimit_PerUnit(query->GetInt(8));
    row->SetTurnSegmentType(query->GetText(9));
    return row;
}

// Linux XP2 RVA 0x221ac80
const char * TurnSegmentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TurnSegments";
}

// Linux XP2 RVA 0x221ac90
const char * TurnSegmentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowStrategicCommands, AllowTacticalCommands, AllowTurnUnready, Name, Sound, "
           "TimeLimit_Base, TimeLimit_PerCity, TimeLimit_PerUnit, TurnSegmentType FROM TurnSegments ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition

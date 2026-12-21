#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/Era_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f82d0
const char * Era_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Eras_XP2";
}

// Linux XP2 RVA 0x21f82e0
const char * Era_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EraScoreThresholdShift, EraType, GrievanceDecayRate, TensionDecayRate, "
           "TradeRouteMinimumEndTurnChange FROM Eras_XP2 ORDER BY rowid";
}

// Linux XP2 RVA 0x21f8150
Era_XP2 * Era_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2232f10
    auto* row = new Era_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEraScoreThresholdShift(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(1)));
    row->SetEraType(query->GetText(2));
    row->SetGrievanceDecayRate(query->GetInt(3));
    row->SetTensionDecayRate(query->GetInt(4));
    row->SetTradeRouteMinimumEndTurnChange(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(5)));
    return row;
}

} // namespace GameCore::Definition

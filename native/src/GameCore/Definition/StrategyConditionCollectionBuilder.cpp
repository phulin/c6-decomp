#include "GameCore/Definition/StrategyConditionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/StrategyCondition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218eb0
GameCore::Definition::StrategyCondition * StrategyConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<StrategyCondition>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetConditionFunction(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetIsDisqualifier(query->GetBool(2));
    row->SetIsExclusive(query->GetBool(3));
    row->SetIsForbidden(query->GetBool(4));
    row->SetStrategyType(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(5));
    row->SetStringValue(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(6));
    row->SetThresholdValue(query->GetInt(7));
    return row.release();
}

// Linux XP2 RVA 0x2219040
const char * StrategyConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StrategyConditions";
}

// Linux XP2 RVA 0x2219050
const char * StrategyConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ConditionFunction, Disqualifier, Exclusive, Forbidden, StrategyType, StringValue, "
           "ThresholdValue FROM StrategyConditions ORDER BY rowid";
}

} // namespace GameCore::Definition

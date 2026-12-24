#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/StrategyConditionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/StrategyCondition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218eb0
GameCore::Definition::StrategyCondition * StrategyConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2270490
    auto* row = new StrategyCondition();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetConditionFunction(nullptr);
    } else {
        row->SetConditionFunction(query->GetText(1));
    }
    row->SetIsDisqualifier(query->GetBool(2));
    row->SetIsExclusive(query->GetBool(3));
    row->SetIsForbidden(query->GetBool(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetStrategyType(nullptr);
    } else {
        row->SetStrategyType(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetStringValue(nullptr);
    } else {
        row->SetStringValue(query->GetText(6));
    }
    row->SetThresholdValue(query->GetInt(7));
    return row;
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

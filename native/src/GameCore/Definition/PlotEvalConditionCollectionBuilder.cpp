#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/PlotEvalConditionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22051b0
GameCore::Definition::PlotEvalCondition * PlotEvalConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22415a0
    auto* row = new PlotEvalCondition();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetConditionType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGoodTooltipString(nullptr);
    } else {
        row->SetGoodTooltipString(query->GetText(2));
    }
    row->SetGoodValue(query->GetInt(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPoorTooltipString(nullptr);
    } else {
        row->SetPoorTooltipString(query->GetText(4));
    }
    row->SetPoorValue(query->GetInt(5));
    row->SetValue(query->GetInt(6));
    return row;
}

// Linux XP2 RVA 0x2205300
const char * PlotEvalConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from PlotEvalConditions";
}

// Linux XP2 RVA 0x2205310
const char * PlotEvalConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ConditionType, GoodTooltipString, GoodValue, PoorTooltipString, PoorValue, Value FROM "
           "PlotEvalConditions ORDER BY rowid";
}

} // namespace GameCore::Definition

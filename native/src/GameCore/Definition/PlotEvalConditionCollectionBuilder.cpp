#include "GameCore/Definition/PlotEvalConditionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/PlotEvalCondition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22051b0
GameCore::Definition::PlotEvalCondition * PlotEvalConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<PlotEvalCondition>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetConditionType(query->GetText(1));
    row->SetGoodTooltipString(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetGoodValue(query->GetInt(3));
    row->SetPoorTooltipString(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    row->SetPoorValue(query->GetInt(5));
    row->SetValue(query->GetInt(6));
    return row.release();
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

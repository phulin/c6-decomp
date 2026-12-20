#include "GameCore/Definition/BarbarianTribe_UnitConditionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribe_UnitCondition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eadd0
GameCore::Definition::BarbarianTribe_UnitCondition * BarbarianTribe_UnitConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<BarbarianTribe_UnitCondition>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetMaxPerTribe(query->GetInt(1));
    row->SetReplacesUnitType(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetTribeType(query->GetText(3));
    row->SetUnitType(query->GetText(4));
    return row.release();
}

// Linux XP2 RVA 0x21eaed0
const char * BarbarianTribe_UnitConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribe_UnitConditions";
}

// Linux XP2 RVA 0x21eaee0
const char * BarbarianTribe_UnitConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MaxPerTribe, ReplacesUnitType, TribeType, UnitType FROM BarbarianTribe_UnitConditions "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition

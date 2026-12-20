#include "GameCore/Definition/Strategy_YieldPriorityCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219280
GameCore::Definition::Strategy_YieldPriority * Strategy_YieldPriorityCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Strategy_YieldPriority>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetPercentageDelta(query->GetInt(1));
    row->SetPseudoYieldType(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetStrategyType(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(3));
    row->SetYieldType(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    return row.release();
}

// Linux XP2 RVA 0x22193c0
const char * Strategy_YieldPriorityCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Strategy_YieldPriorities";
}

// Linux XP2 RVA 0x22193d0
const char * Strategy_YieldPriorityCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PercentageDelta, PseudoYieldType, StrategyType, YieldType FROM "
           "Strategy_YieldPriorities ORDER BY rowid";
}

} // namespace GameCore::Definition

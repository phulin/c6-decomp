#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Strategy_YieldPriorityCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Strategy_YieldPriority.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219280
GameCore::Definition::Strategy_YieldPriority * Strategy_YieldPriorityCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22706d0
    auto* row = new Strategy_YieldPriority();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetPercentageDelta(query->GetInt(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPseudoYieldType(nullptr);
    } else {
        row->SetPseudoYieldType(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetStrategyType(nullptr);
    } else {
        row->SetStrategyType(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetYieldType(nullptr);
    } else {
        row->SetYieldType(query->GetText(4));
    }
    return row;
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

#pragma once
#include "GameCore/Definition/GreatWork_MODECollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatWork_MODE.hpp"
namespace GameCore::Definition {
inline GameCore::Definition::GreatWork_MODE * GreatWork_MODECollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239360
    auto* row = new GreatWork_MODE();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequiredGovernor(nullptr);
    } else {
        row->SetRequiredGovernor(query->GetText(2));
    }
    return row;
}
}
namespace GameCore::Definition {
inline const char * GreatWork_MODECollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorks_MODE";
}
}
namespace GameCore::Definition {
inline const char * GreatWork_MODECollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkType, RequiredGovernor FROM GreatWorks_MODE ORDER BY rowid";
}
}

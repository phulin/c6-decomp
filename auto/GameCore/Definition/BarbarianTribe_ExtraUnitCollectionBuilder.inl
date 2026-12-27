#pragma once
#include "GameCore/Definition/BarbarianTribe_ExtraUnitCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribe_ExtraUnit.hpp"
namespace GameCore::Definition {
inline GameCore::Definition::BarbarianTribe_ExtraUnit * BarbarianTribe_ExtraUnitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222910
    auto* row = new BarbarianTribe_ExtraUnit();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetNumber(query->GetInt(1));
    row->SetTribeType(query->GetText(2));
    row->SetUnitType(query->GetText(3));
    return row;
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe_ExtraUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribe_ExtraUnits";
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe_ExtraUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Number, TribeType, UnitType FROM BarbarianTribe_ExtraUnits ORDER BY rowid";
}
}

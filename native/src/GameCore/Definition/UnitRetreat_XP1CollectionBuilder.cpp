#include "GameCore/Definition/UnitRetreat_XP1CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitRetreat_XP1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e110
GameCore::Definition::UnitRetreat_XP1 * UnitRetreat_XP1CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<UnitRetreat_XP1>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetImprovementType(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetUnitRetreatType(query->GetText(3));
    row->SetUnitType(query->GetText(4));
    return row.release();
}

// Linux XP2 RVA 0x221e230
const char * UnitRetreat_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitRetreats_XP1";
}

// Linux XP2 RVA 0x221e240
const char * UnitRetreat_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, ImprovementType, UnitRetreatType, UnitType FROM UnitRetreats_XP1 ORDER "
           "BY rowid";
}

} // namespace GameCore::Definition

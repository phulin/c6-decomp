#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BonusMinorStartingUnitCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BonusMinorStartingUnit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb3f0
GameCore::Definition::BonusMinorStartingUnit * BonusMinorStartingUnitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2223150
    auto* row = new BonusMinorStartingUnit();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDifficultyDelta(query->GetFloat(1));
    row->SetDistrict(query->GetText(2));
    row->SetEra(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinDifficulty(nullptr);
    } else {
        row->SetMinDifficulty(query->GetText(4));
    }
    row->SetIsOnDistrictCreated(query->GetBool(5));
    row->SetQuantity(query->GetInt(6));
    row->SetUnit(query->GetText(7));
    return row;
}

// Linux XP2 RVA 0x21eb550
const char * BonusMinorStartingUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BonusMinorStartingUnits";
}

// Linux XP2 RVA 0x21eb560
const char * BonusMinorStartingUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DifficultyDelta, District, Era, MinDifficulty, OnDistrictCreated, Quantity, Unit FROM "
           "BonusMinorStartingUnits ORDER BY rowid";
}

} // namespace GameCore::Definition

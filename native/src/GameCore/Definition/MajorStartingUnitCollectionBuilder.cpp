#include "GameCore/Definition/MajorStartingUnitCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/MajorStartingUnit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201c70
GameCore::Definition::MajorStartingUnit * MajorStartingUnitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<MajorStartingUnit>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAiOnly(query->GetBool(1));
    row->SetDifficultyDelta(query->GetFloat(2));
    row->SetDistrict(query->GetText(3));
    row->SetEra(query->GetText(4));
    row->SetMinDifficulty(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(5));
    row->SetIsNotStartTile(query->GetBool(6));
    row->SetIsOnDistrictCreated(query->GetBool(7));
    row->SetQuantity(query->GetInt(8));
    row->SetUnit(query->GetText(9));
    return row.release();
}

// Linux XP2 RVA 0x2201e00
const char * MajorStartingUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MajorStartingUnits";
}

// Linux XP2 RVA 0x2201e10
const char * MajorStartingUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AiOnly, DifficultyDelta, District, Era, MinDifficulty, NotStartTile, "
           "OnDistrictCreated, Quantity, Unit FROM MajorStartingUnits ORDER BY rowid";
}

} // namespace GameCore::Definition

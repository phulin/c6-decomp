#include "GameCore/Definition/RandomEvent_DamageCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/random_event_damage.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208d20
RandomEvent_Damage* RandomEvent_DamageCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<RandomEvent_Damage>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCoastalLowlandPercentage(query->ColumnType(1) == Database::Null ? std::nullopt : std::optional{query->GetInt(1)});
    row->SetDamageType(query->GetText(2));
    row->SetExtraRangePercentage(query->GetInt(3));
    row->SetFalloutDuration(query->GetInt(4));
    row->SetMaxHP(query->GetInt(5));
    row->SetMaxTurn(query->ColumnType(6) == Database::Null ? std::nullopt : std::optional{query->GetInt(6)});
    row->SetMinHP(query->GetInt(7));
    row->SetMinTurn(query->ColumnType(8) == Database::Null ? std::nullopt : std::optional{query->GetInt(8)});
    row->SetPercentage(query->GetInt(9));
    row->SetRandomEventType(query->GetText(10));
    return row.release();
}

// Linux XP2 RVA 0x2208f80
const char* RandomEvent_DamageCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Damages";
}

// Linux XP2 RVA 0x2208f90
const char* RandomEvent_DamageCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CoastalLowlandPercentage, DamageType, ExtraRangePercentage, FalloutDuration, MaxHP, "
           "MaxTurn, MinHP, MinTurn, Percentage, RandomEventType FROM RandomEvent_Damages ORDER BY rowid";
}

} // namespace GameCore::Definition

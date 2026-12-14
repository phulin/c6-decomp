#include "GameCore/Definition/Resource_SeaLuxuryCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/Resource_SeaLuxury.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215fa0
Resource_SeaLuxury* Resource_SeaLuxuryCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<Resource_SeaLuxury>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDuel(query->GetInt(1));
    row->SetHuge(query->ColumnType(2) == Database::Null ? std::nullopt : std::optional{query->GetInt(2)});
    row->SetLarge(query->ColumnType(3) == Database::Null ? std::nullopt : std::optional{query->GetInt(3)});
    row->SetMapArgument(query->GetInt(4));
    row->SetSmall(query->ColumnType(5) == Database::Null ? std::nullopt : std::optional{query->GetInt(5)});
    row->SetStandard(query->ColumnType(6) == Database::Null ? std::nullopt : std::optional{query->GetInt(6)});
    row->SetTiny(query->ColumnType(7) == Database::Null ? std::nullopt : std::optional{query->GetInt(7)});
    return row.release();
}

// Linux XP2 RVA 0x2216230
const char* Resource_SeaLuxuryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_SeaLuxuries";
}

// Linux XP2 RVA 0x2216240
const char* Resource_SeaLuxuryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Duel, Huge, Large, MapArgument, Small, Standard, Tiny FROM Resource_SeaLuxuries ORDER "
           "BY rowid";
}

} // namespace GameCore::Definition

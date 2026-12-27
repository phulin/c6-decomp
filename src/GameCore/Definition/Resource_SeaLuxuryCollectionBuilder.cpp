#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource_SeaLuxuryCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_SeaLuxury.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216230
const char * Resource_SeaLuxuryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_SeaLuxuries";
}

// Linux XP2 RVA 0x2216240
const char * Resource_SeaLuxuryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Duel, Huge, Large, MapArgument, Small, Standard, Tiny FROM Resource_SeaLuxuries ORDER "
           "BY rowid";
}

// Linux XP2 RVA 0x2215fa0
Resource_SeaLuxury * Resource_SeaLuxuryCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226cc00
    // Linux XP2 RVA 0x227fea0
    auto* row = new Resource_SeaLuxury();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDuel(query->GetInt(1));
    row->SetHuge(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(2)));
    row->SetLarge(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(3)));
    row->SetMapArgument(query->GetInt(4));
    row->SetSmall(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(5)));
    row->SetStandard(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(6)));
    row->SetTiny(query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(7)));
    return row;
}

} // namespace GameCore::Definition

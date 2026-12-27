#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource_SeaStrategicCollectionBuilder.hpp"
#include "GameCore/Definition/Resource_SeaStrategic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22164e0
const char * Resource_SeaStrategicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_SeaStrategics";
}

// Linux XP2 RVA 0x22164f0
const char * Resource_SeaStrategicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Duel, Huge, Large, MapArgument, Small, Standard, Tiny FROM Resource_SeaStrategics "
           "ORDER BY rowid";
}

// Linux XP2 RVA 0x2216250
Resource_SeaStrategic * Resource_SeaStrategicCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226ccd0
    // Linux XP2 RVA 0x227fec0
    auto* row = new Resource_SeaStrategic();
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

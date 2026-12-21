#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Map_GreatPersonClassCollectionBuilder.hpp"
#include "GameCore/Definition/Map_GreatPersonClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202570
const char * Map_GreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Map_GreatPersonClasses";
}

// Linux XP2 RVA 0x2202580
const char * Map_GreatPersonClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatPersonClassType, MapSizeType, MaxWorldInstances FROM Map_GreatPersonClasses ORDER"
           " BY rowid";
}

// Linux XP2 RVA 0x2202460
Map_GreatPersonClass * Map_GreatPersonClassCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223e990
    auto* row = new Map_GreatPersonClass();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatPersonClassType(query->GetText(1));
    row->SetMapSizeType(query->GetText(2));
    row->SetMaxWorldInstances(query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(3)));
    return row;
}

} // namespace GameCore::Definition

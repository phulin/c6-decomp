#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_SeaStrategic.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216250
Resource_SeaStrategic * Resource_SeaStrategicCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226ccd0
    // Linux XP2 RVA 0x227fec0
    auto* row = new Resource_SeaStrategic();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDuel(query->GetInt(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetHuge(nullptr);
    } else {
        row->SetHuge(query->GetInt(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetLarge(nullptr);
    } else {
        row->SetLarge(query->GetInt(3));
    }
    row->SetMapArgument(query->GetInt(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSmall(nullptr);
    } else {
        row->SetSmall(query->GetInt(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetStandard(nullptr);
    } else {
        row->SetStandard(query->GetInt(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTiny(nullptr);
    } else {
        row->SetTiny(query->GetInt(7));
    }
    return row;
}

// Linux XP2 RVA 0x22164e0
const char * Resource_SeaStrategicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_SeaStrategics";
}

// Linux XP2 RVA 0x22164f0
const char * Resource_SeaStrategicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Duel, Huge, Large, MapArgument, Small, Standard, Tiny FROM Resource_SeaStrategics "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition

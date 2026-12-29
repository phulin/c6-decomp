#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_SeaLuxury.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215fa0
Resource_SeaLuxury * Resource_SeaLuxuryCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226cc00
    // Linux XP2 RVA 0x227fea0
    auto* row = new Resource_SeaLuxury();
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

// Linux XP2 RVA 0x2216230
const char * Resource_SeaLuxuryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resource_SeaLuxuries";
}

// Linux XP2 RVA 0x2216240
const char * Resource_SeaLuxuryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Duel, Huge, Large, MapArgument, Small, Standard, Tiny FROM Resource_SeaLuxuries ORDER "
           "BY rowid";
}

} // namespace GameCore::Definition

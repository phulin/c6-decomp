#include "GameCore/Definition/Building_TourismBomb_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee2a0
GameCore::Definition::Building_TourismBomb_XP2 * Building_TourismBomb_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2227820
    auto* row = new Building_TourismBomb_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetTourismBombValue(query->GetInt(2));
    return row;
}

// Linux XP2 RVA 0x21ee340
const char * Building_TourismBomb_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_TourismBombs_XP2";
}

// Linux XP2 RVA 0x21ee350
const char * Building_TourismBomb_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, TourismBombValue FROM Building_TourismBombs_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition

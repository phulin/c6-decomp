#include "GameCore/Definition/Building_TourismBomb_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building_TourismBomb_XP2.hpp"
#include "au/GameCore/Definition/Building_TourismBomb_XP2CollectionBuilder.cpp.h"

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





} // namespace GameCore::Definition

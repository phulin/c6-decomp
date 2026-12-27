#include "GameCore/Definition/Map_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Map_XP2.hpp"
#include "au/GameCore/Definition/Map_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22025f0
GameCore::Definition::Map_XP2 * Map_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223ec10
    auto* row = new Map_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCO2For1DegreeTempRise(query->GetInt(1));
    row->SetDesertPlotCountToLabel(query->GetInt(2));
    row->SetLakePlotCountToLabel(query->GetInt(3));
    row->SetMapSizeType(query->GetText(4));
    row->SetMountainPlotCountToLabel(query->GetInt(5));
    row->SetOceanPlotCountToLabel(query->GetInt(6));
    row->SetSeaPlotCountToLabel(query->GetInt(7));
    return row;
}





} // namespace GameCore::Definition

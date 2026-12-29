#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ce70
const char * Map_XP2::GetTypeName() const {
    return m_MapSizeType.c_str();
}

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

// Linux XP2 RVA 0x22025b0
void Map_XP2::SetMapSizeType(const char * mapSizeType) {
    if (mapSizeType) {
        m_MapSizeType = mapSizeType;
        m_MapSizeTypeHash = GameCore::Utilities::MakeHash(mapSizeType);
    } else {
        m_MapSizeType.Empty();
        m_MapSizeTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2202720
const char * Map_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Maps_XP2";
}

// Linux XP2 RVA 0x2202730
const char * Map_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CO2For1DegreeTempRise, DesertPlotCountToLabel, LakePlotCountToLabel, MapSizeType, "
           "MountainPlotCountToLabel, OceanPlotCountToLabel, SeaPlotCountToLabel FROM Maps_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition

#include "GameCore/Definition/MapTemperatureCollectionBuilder.hpp"
#include "Database/Interfaces.hpp"
#include "GameCore/Definition/MapTemperature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202270
MapTemperature* MapTemperatureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<MapTemperature>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAverageStartingTemperature(query->ColumnType(1) == Database::Null ? std::nullopt : std::optional{query->GetFloat(1)});
    row->SetDescription(query->GetText(2));
    row->SetMapTemperatureType(query->GetText(3));
    row->SetName(query->GetText(4));
    row->SetScale(query->ColumnType(5) == Database::Null ? std::nullopt : std::optional{query->GetFloat(5)});
    return row.release();
}

// Linux XP2 RVA 0x2202400
const char* MapTemperatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MapTemperatures";
}

// Linux XP2 RVA 0x2202410
const char* MapTemperatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AverageStartingTemperature, Description, MapTemperatureType, Name, Scale FROM "
           "MapTemperatures ORDER BY rowid";
}

} // namespace GameCore::Definition

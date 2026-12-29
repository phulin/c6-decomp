#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MapTemperature.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/MapTemperature.cpp.h"
#include "au/GameCore/Definition/MapTemperatureCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ced0
const char * MapTemperature::GetTypeName() const {
    return m_MapTemperatureType.c_str();
}

// Linux XP2 RVA 0x2202270
MapTemperature * MapTemperatureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223e8d0
    auto* row = new MapTemperature();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAverageStartingTemperature(nullptr);
    } else {
        row->SetAverageStartingTemperature(query->GetFloat(1));
    }
    row->SetDescription(query->GetText(2));
    row->SetMapTemperatureType(query->GetText(3));
    row->SetName(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetScale(nullptr);
    } else {
        row->SetScale(query->GetFloat(5));
    }
    return row;
}

} // namespace GameCore::Definition

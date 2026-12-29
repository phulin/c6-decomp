#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedBuilding.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209840
GameCore::Definition::RandomEvent_PillagedBuilding * RandomEvent_PillagedBuildingCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2245fd0
    auto* row = new RandomEvent_PillagedBuilding();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetRandomEventType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x22097c0
void RandomEvent_PillagedBuilding::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209800
void RandomEvent_PillagedBuilding::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22098e0
const char * RandomEvent_PillagedBuildingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_PillagedBuildings";
}

// Linux XP2 RVA 0x22098f0
const char * RandomEvent_PillagedBuildingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, RandomEventType FROM RandomEvent_PillagedBuildings ORDER BY rowid";
}

} // namespace GameCore::Definition

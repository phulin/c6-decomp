#include "String/BasicT.inl"
#include "GameCore/Definition/RandomEvent_PillagedBuilding.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/RandomEvent_PillagedBuilding.cpp.h"









namespace GameCore::Definition {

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





} // namespace GameCore::Definition

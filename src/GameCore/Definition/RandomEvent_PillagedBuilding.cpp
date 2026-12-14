#include "GameCore/Definition/RandomEvent_PillagedBuilding.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22097c0
void RandomEvent_PillagedBuilding::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x2209800
void RandomEvent_PillagedBuilding::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2245fd0
RandomEvent_PillagedBuilding::RandomEvent_PillagedBuilding() = default;

// Linux XP2 RVA 0x227f780
// Linux XP2 RVA 0x227f7b0
RandomEvent_PillagedBuilding::~RandomEvent_PillagedBuilding() = default;

// Linux XP2 RVA 0x231db40
void RandomEvent_PillagedBuilding::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition

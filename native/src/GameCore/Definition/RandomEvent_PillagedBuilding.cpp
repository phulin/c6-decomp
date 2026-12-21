#include "String/BasicT.inl"
#include "GameCore/Definition/RandomEvent_PillagedBuilding.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2246030
void GameCore::Definition::RandomEvent_PillagedBuilding::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22fa240
void GameCore::Definition::RandomEvent_PillagedBuilding::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2a13910
uint32 GameCore::Definition::RandomEvent_PillagedBuilding::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x2a13920
uint32 GameCore::Definition::RandomEvent_PillagedBuilding::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}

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

// Linux XP2 RVA 0x231db40
void RandomEvent_PillagedBuilding::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2245fd0
RandomEvent_PillagedBuilding::RandomEvent_PillagedBuilding() = default;

// Linux XP2 RVA 0x227f780
// Linux XP2 RVA 0x227f7b0
RandomEvent_PillagedBuilding::~RandomEvent_PillagedBuilding() = default;

} // namespace GameCore::Definition

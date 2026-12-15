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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2246030
    void RandomEvent_PillagedBuilding::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22fa240
    void RandomEvent_PillagedBuilding::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2a13910
    [[nodiscard]] std::uint32_t RandomEvent_PillagedBuilding::GetBuildingTypeHash() const { return m_BuildingTypeHash; }

    // Linux XP2 RVA 0x2a13920
    [[nodiscard]] std::uint32_t RandomEvent_PillagedBuilding::GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

}

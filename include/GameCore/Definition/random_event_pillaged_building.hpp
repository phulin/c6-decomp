#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent_PillagedBuilding : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_BuildingTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};
    std::string m_BuildingType{};
    std::string m_RandomEventType{};

    // Linux XP2 RVA 0x2246030
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22fa240
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2a13910
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x2a13920
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

    void SetBuildingType(const char * buildingType);
    void SetRandomEventType(const char * randomEventType);
    RandomEvent_PillagedBuilding();
    ~RandomEvent_PillagedBuilding() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

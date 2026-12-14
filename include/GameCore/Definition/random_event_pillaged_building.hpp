#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_PillagedBuilding : public IProperties {
public:
    std::uint32_t m_BuildingTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};

    // Linux XP2 RVA 0x2a13910
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x2a13920
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

public:
    // XP2 declaration 0x22097c0
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2209800
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2245fd0
    static void Construct();
    // XP2 declaration 0x2246030
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227f780
    // XP2 declaration 0x227f7b0
    void Destruct();
    // XP2 declaration 0x22fa240
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231db40
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

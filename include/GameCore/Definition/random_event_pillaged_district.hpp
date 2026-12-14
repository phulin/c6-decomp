#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_PillagedDistrict : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x22460a0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22fa540
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    std::uint32_t m_DistrictTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};

    // Linux XP2 RVA 0x2a138e0
    [[nodiscard]] std::uint32_t GetDistrictTypeHash() const { return m_DistrictTypeHash; }
    // Linux XP2 RVA 0x2a138d0
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

    // XP2 declaration 0x2209900
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2209940
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2246040
    static void Construct();
    // XP2 declaration 0x227f7d0
    // XP2 declaration 0x227f800
    void Destruct();
    // XP2 declaration 0x231db70
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

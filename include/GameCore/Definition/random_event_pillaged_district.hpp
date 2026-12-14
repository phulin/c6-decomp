#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent_PillagedDistrict : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DistrictTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};
    std::string m_DistrictType{};
    std::string m_RandomEventType{};

    // Linux XP2 RVA 0x22460a0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22fa540
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2a138e0
    [[nodiscard]] std::uint32_t GetDistrictTypeHash() const { return m_DistrictTypeHash; }
    // Linux XP2 RVA 0x2a138d0
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

    void SetDistrictType(const char * districtType);
    void SetRandomEventType(const char * randomEventType);
    RandomEvent_PillagedDistrict();
    ~RandomEvent_PillagedDistrict() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

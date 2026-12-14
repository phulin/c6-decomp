#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent_Feature : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_FeatureTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};
    std::string m_FeatureType{};
    std::string m_RandomEventType{};

    // Linux XP2 RVA 0x2245de0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f9640
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x29749e0
    [[nodiscard]] std::uint32_t GetFeatureTypeHash() const { return m_FeatureTypeHash; }
    // Linux XP2 RVA 0x29749d0
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

    void SetFeatureType(const char * featureType);
    void SetRandomEventType(const char * randomEventType);
    RandomEvent_Feature();
    ~RandomEvent_Feature() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

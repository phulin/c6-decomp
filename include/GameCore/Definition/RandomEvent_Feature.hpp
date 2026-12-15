#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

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

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);

    [[nodiscard]] std::uint32_t GetFeatureTypeHash() const;
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const;

    void SetFeatureType(const char * featureType);
    void SetRandomEventType(const char * randomEventType);
    RandomEvent_Feature();
    ~RandomEvent_Feature() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

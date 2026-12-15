#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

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

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);

    [[nodiscard]] std::uint32_t GetDistrictTypeHash() const;
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const;

    void SetDistrictType(const char * districtType);
    void SetRandomEventType(const char * randomEventType);
    RandomEvent_PillagedDistrict();
    ~RandomEvent_PillagedDistrict() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent_Frequency : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_RandomEventTypeHash{};
    std::uint32_t m_RealismSettingTypeHash{};
    float m_OccurrencesPerGame{};
    std::string m_RandomEventType{};
    std::string m_RealismSettingType{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetOccurrencesPerGame(float occurrencesPerGame);

    [[nodiscard]] float GetOccurrencesPerGame() const;

    [[nodiscard]] std::uint32_t GetRealismSettingTypeHash() const;

    void SetRandomEventType(const char * randomEventType);
    void SetRealismSettingType(const char * realismSettingType);
    RandomEvent_Frequency();
    ~RandomEvent_Frequency() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

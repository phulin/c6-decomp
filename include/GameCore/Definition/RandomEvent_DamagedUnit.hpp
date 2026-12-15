#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent_DamagedUnit : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_RandomEventTypeHash{};
    std::uint32_t m_UnitTypeHash{};
    std::string m_RandomEventType{};
    std::string m_UnitType{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);

    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const;
    [[nodiscard]] std::uint32_t GetUnitTypeHash() const;

    void SetRandomEventType(const char * randomEventType);
    void SetUnitType(const char * unitType);
    RandomEvent_DamagedUnit();
    ~RandomEvent_DamagedUnit() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

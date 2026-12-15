#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class CityName : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetID(const std::optional<std::int32_t>& iD);
    void SetSortIndex(std::int32_t sortIndex);

    void SetCityName(const char * cityName);
    void SetCivilizationType(const char * civilizationType);
    void SetContinentType(const char * continentType);
    void SetLeaderType(const char * leaderType);
    CityName();
    virtual ~CityName();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::int32_t m_SortIndex;  // 0x18
    std::optional<std::int32_t> m_ID;  // 0x1c
    std::string m_CityName;  // 0x28
    std::optional<std::string> m_CivilizationType;  // 0x30
    std::optional<std::string> m_ContinentType;  // 0x40
    std::optional<std::string> m_LeaderType;  // 0x50
};

} // namespace GameCore::Definition

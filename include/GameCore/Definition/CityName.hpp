#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class CityName : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21eee20
    void SetCityName(const char * cityName);
    // XP2 declaration 0x21eee40
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x21eeea0
    void SetContinentType(const char * continentType);
    // XP2 declaration 0x21eef00
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x2228470
    CityName();
    // XP2 declaration 0x2228510
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2228520
    // DWARF: void SetID(const GameCore::Optional<int> & iD);
    void SetID(const xp2::Type<"GameCore::Optional<int>"> & iD);
    // XP2 declaration 0x2228530
    void SetSortIndex(int32_t sortIndex);
    // XP2 declaration 0x2279910
    // XP2 declaration 0x2279950
    virtual ~CityName();
    // XP2 declaration 0x2289b20
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22b5ba0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b260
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

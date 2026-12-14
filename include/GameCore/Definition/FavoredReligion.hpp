#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class FavoredReligion : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f8740
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x21f87a0
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x21f8800
    void SetReligionType(const char * religionType);
    // XP2 declaration 0x2233670
    FavoredReligion();
    // XP2 declaration 0x22336f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227bc40
    // XP2 declaration 0x227bc80
    virtual ~FavoredReligion();
    // XP2 declaration 0x22ca8e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bef0
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_ReligionType;  // 0x18
    std::optional<std::string> m_CivilizationType;  // 0x20
    std::optional<std::string> m_LeaderType;  // 0x30
};

} // namespace GameCore::Definition

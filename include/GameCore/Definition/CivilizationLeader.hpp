#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class CivilizationLeader : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x222a530
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b8000
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // XP2 declaration 0x21efdd0
    void SetCapitalName(const char * capitalName);
    // XP2 declaration 0x21efdf0
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x21efe10
    void SetLeaderType(const char * leaderType);
    CivilizationLeader();
    virtual ~CivilizationLeader();
    // XP2 declaration 0x231b3c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_CapitalName;  // 0x18
    std::string m_CivilizationType;  // 0x20
    std::string m_LeaderType;  // 0x28
};

} // namespace GameCore::Definition

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class CivilizationLeader : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21efdd0
    void SetCapitalName(const char * capitalName);
    // XP2 declaration 0x21efdf0
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x21efe10
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x222a4b0
    CivilizationLeader();
    // XP2 declaration 0x222a530
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227a000
    // XP2 declaration 0x227a040
    virtual ~CivilizationLeader();
    // XP2 declaration 0x22b8000
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b3c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_CapitalName;  // 0x18
    String::Basic m_CivilizationType;  // 0x20
    String::Basic m_LeaderType;  // 0x28
};

} // namespace xp2::GameCore::Definition

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Leader_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22017b0
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x22017f0
    void SetMinorCivBonusType(const char * minorCivBonusType);
    // XP2 declaration 0x223e0b0
    Leader_XP2();
    // XP2 declaration 0x223e110
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223e120
    void SetIsOceanStart(bool oceanStart);
    // XP2 declaration 0x227dc80
    // XP2 declaration 0x227dcb0
    virtual ~Leader_XP2();
    // XP2 declaration 0x22e2a90
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ccf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231cd20
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_LeaderTypeHash;  // 0x18
    String::Basic m_LeaderType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MinorCivBonusType;  // 0x28
    bool m_OceanStart;  // 0x38
};

} // namespace xp2::GameCore::Definition

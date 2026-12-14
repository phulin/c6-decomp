#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GovernmentBonusName : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fae50
    void SetGovernmentBonusType(const char * governmentBonusType);
    // XP2 declaration 0x2236300
    GovernmentBonusName();
    // XP2 declaration 0x2236340
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227c5b0
    // XP2 declaration 0x227c5e0
    virtual ~GovernmentBonusName();
    // XP2 declaration 0x22d2800
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c3d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c400
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GovernmentBonusTypeHash;  // 0x18
    String::Basic m_GovernmentBonusType;  // 0x20
};

} // namespace xp2::GameCore::Definition

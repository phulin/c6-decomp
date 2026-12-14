#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GovernmentSlot : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21faf30
    void SetGovernmentSlotType(const char * governmentSlotType);
    // XP2 declaration 0x21faf70
    void SetName(const char * name);
    // XP2 declaration 0x2236350
    GovernmentSlot();
    // XP2 declaration 0x22363b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22363c0
    void SetIsAllowsAnyPolicy(bool allowsAnyPolicy);
    // XP2 declaration 0x227c600
    // XP2 declaration 0x227c630
    virtual ~GovernmentSlot();
    // XP2 declaration 0x2294ee0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22d3030
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c430
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x29c6000
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GovernmentSlotTypeHash;  // 0x18
    String::Basic m_GovernmentSlotType;  // 0x20
    String::Basic m_Name;  // 0x28
    bool m_AllowsAnyPolicy;  // 0x30
};

} // namespace xp2::GameCore::Definition

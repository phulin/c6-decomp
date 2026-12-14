#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GovernorCannotAssign : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21d7130
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x21fb740
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x2236c00
    GovernorCannotAssign();
    // XP2 declaration 0x2236c40
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2236c50
    void SetIsCannotAssign(bool cannotAssign);
    // XP2 declaration 0x227c850
    // XP2 declaration 0x227c880
    virtual ~GovernorCannotAssign();
    // XP2 declaration 0x22d50b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c560
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c590
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GovernorTypeHash;  // 0x18
    String::Basic m_GovernorType;  // 0x20
    bool m_CannotAssign;  // 0x28
};

} // namespace xp2::GameCore::Definition

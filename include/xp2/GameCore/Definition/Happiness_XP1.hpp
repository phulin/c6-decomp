#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Happiness_XP1 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fe680
    void SetHappinessType(const char * happinessType);
    // XP2 declaration 0x22398c0
    Happiness_XP1();
    // XP2 declaration 0x2239900
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2239910
    void SetIdentityPerTurnChange(int32_t identityPerTurnChange);
    // XP2 declaration 0x227d150
    // XP2 declaration 0x227d180
    virtual ~Happiness_XP1();
    // XP2 declaration 0x22dc240
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c9a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c9d0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_HappinessTypeHash;  // 0x18
    int32_t m_IdentityPerTurnChange;  // 0x1c
    String::Basic m_HappinessType;  // 0x20
};

} // namespace xp2::GameCore::Definition

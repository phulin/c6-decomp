#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GovernorModifiers : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fb840
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x21fb860
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x2236c60
    GovernorModifiers();
    // XP2 declaration 0x2236cc0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227c8a0
    // XP2 declaration 0x227c8d0
    virtual ~GovernorModifiers();
    // XP2 declaration 0x22d58b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c5c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_GovernorType;  // 0x18
    String::Basic m_ModifierId;  // 0x20
};

} // namespace xp2::GameCore::Definition

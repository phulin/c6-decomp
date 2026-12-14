#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticTriggers_RequiredState : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f3eb0
    void SetRequiredState(const char * requiredState);
    // XP2 declaration 0x21f3ed0
    void SetTriggerType(const char * triggerType);
    // XP2 declaration 0x222da20
    DiplomaticTriggers_RequiredState();
    // XP2 declaration 0x222da80
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227aa90
    // XP2 declaration 0x227aac0
    virtual ~DiplomaticTriggers_RequiredState();
    // XP2 declaration 0x228cc10
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228cc30
    void SetStateReference(const GameCore::Definition::DiplomaticState * stateReference);
    // XP2 declaration 0x22c0ff0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b960
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_RequiredState;  // 0x18
    String::Basic m_TriggerType;  // 0x20
    const GameCore::Definition::DiplomaticState * m_StateReference;  // 0x28
};

} // namespace xp2::GameCore::Definition

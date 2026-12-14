#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GreatWork_ValidSubType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x205adf0
    const GameCore::Definition::GreatWorkSlotType * GetSlotReference() const;
    // XP2 declaration 0x205ae10
    const GameCore::Definition::GreatWorkObjectType * GetObjectReference() const;
    // XP2 declaration 0x21fe120
    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    // XP2 declaration 0x21fe160
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    // XP2 declaration 0x22393d0
    GreatWork_ValidSubType();
    // XP2 declaration 0x2239430
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227d040
    // XP2 declaration 0x227d070
    virtual ~GreatWork_ValidSubType();
    // XP2 declaration 0x2296930
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2296950
    void SetObjectReference(const GameCore::Definition::GreatWorkObjectType * objectReference);
    // XP2 declaration 0x22969e0
    void SetSlotReference(const GameCore::Definition::GreatWorkSlotType * slotReference);
    // XP2 declaration 0x22da0b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c840
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GreatWorkObjectTypeHash;  // 0x18
    uint32_t m_GreatWorkSlotTypeHash;  // 0x1c
    String::Basic m_GreatWorkObjectType;  // 0x20
    String::Basic m_GreatWorkSlotType;  // 0x28
    const GameCore::Definition::GreatWorkObjectType * m_ObjectReference;  // 0x30
    const GameCore::Definition::GreatWorkSlotType * m_SlotReference;  // 0x38
};

} // namespace xp2::GameCore::Definition

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Government_SlotCount : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fb180
    void SetGovernmentSlotType(const char * governmentSlotType);
    // XP2 declaration 0x21fb1a0
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x2236570
    Government_SlotCount();
    // XP2 declaration 0x22365d0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22365e0
    void SetNumSlots(int32_t numSlots);
    // XP2 declaration 0x227c6a0
    // XP2 declaration 0x227c6d0
    virtual ~Government_SlotCount();
    // XP2 declaration 0x2294a60
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2294e60
    void SetGovernmentReference(const GameCore::Definition::Government * governmentReference);
    // XP2 declaration 0x2294ef0
    void SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference);
    // XP2 declaration 0x22d1cc0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c340
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GovernmentTypeHash;  // 0x18
    int32_t m_NumSlots;  // 0x1c
    String::Basic m_GovernmentSlotType;  // 0x20
    String::Basic m_GovernmentType;  // 0x28
    const GameCore::Definition::Government * m_GovernmentReference;  // 0x30
    const GameCore::Definition::GovernmentSlot * m_SlotReference;  // 0x38
};

} // namespace xp2::GameCore::Definition

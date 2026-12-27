#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Government; }
namespace GameCore::Definition { class GovernmentSlot; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Government_SlotCount final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GovernmentTypeHash;
    int32 m_NumSlots;
    ::String::Basic m_GovernmentSlotType;
    ::String::Basic m_GovernmentType;
    const GameCore::Definition::Government * m_GovernmentReference;
    const GameCore::Definition::GovernmentSlot * m_SlotReference;
public:
    // XP2 declaration 0x2236570
    Government_SlotCount() = default;
    // XP2 declaration 0x227c6a0
    // XP2 declaration 0x227c6d0
    virtual ~Government_SlotCount();
    Government_SlotCount(const GameCore::Definition::Government_SlotCount &);
    Government_SlotCount(GameCore::Definition::Government_SlotCount &&);
    GameCore::Definition::Government_SlotCount & operator=(const GameCore::Definition::Government_SlotCount &);
    GameCore::Definition::Government_SlotCount & operator=(GameCore::Definition::Government_SlotCount &&);
    // XP2 declaration 0x2294a60
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22365d0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d1cc0
    void SetCollectionIndex(uint32 index);
    const char * GetGovernmentSlotType() const;
    // XP2 declaration 0x21fb180
    void SetGovernmentSlotType(const char * governmentSlotType);
    const char * GetGovernmentType() const;
    uint32 GetGovernmentTypeHash() const;
    // XP2 declaration 0x21fb1a0
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x21d5ba0
    int32 GetNumSlots() const;
    // XP2 declaration 0x22365e0
    void SetNumSlots(int32 numSlots);
    const GameCore::Definition::Government * GetGovernmentReference() const;
    // XP2 declaration 0x2294e60
    void SetGovernmentReference(const GameCore::Definition::Government * governmentReference);
    // XP2 declaration 0x21d5bb0
    const GameCore::Definition::GovernmentSlot * GetSlotReference() const;
    // XP2 declaration 0x2294ef0
    void SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference);
    // XP2 declaration 0x231c340
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

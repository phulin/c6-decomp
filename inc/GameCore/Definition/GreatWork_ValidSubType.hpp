#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWorkObjectType; }
namespace GameCore::Definition { class GreatWorkSlotType; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GreatWork_ValidSubType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GreatWorkObjectTypeHash;
    uint32 m_GreatWorkSlotTypeHash;
    ::String::Basic m_GreatWorkObjectType;
    ::String::Basic m_GreatWorkSlotType;
    const GameCore::Definition::GreatWorkObjectType * m_ObjectReference;
    const GameCore::Definition::GreatWorkSlotType * m_SlotReference;
public:
    // XP2 declaration 0x22393d0
    GreatWork_ValidSubType() = default;
    // XP2 declaration 0x227d040
    // XP2 declaration 0x227d070
    virtual ~GreatWork_ValidSubType();
    GreatWork_ValidSubType(const GameCore::Definition::GreatWork_ValidSubType &);
    GreatWork_ValidSubType(GameCore::Definition::GreatWork_ValidSubType &&);
    GameCore::Definition::GreatWork_ValidSubType & operator=(const GameCore::Definition::GreatWork_ValidSubType &);
    GameCore::Definition::GreatWork_ValidSubType & operator=(GameCore::Definition::GreatWork_ValidSubType &&);
    // XP2 declaration 0x2296930
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2239430
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22da0b0
    void SetCollectionIndex(uint32 index);
    const char * GetGreatWorkObjectType() const;
    // XP2 declaration 0x297abe0
    uint32 GetGreatWorkObjectTypeHash() const;
    // XP2 declaration 0x21fe120
    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    const char * GetGreatWorkSlotType() const;
    // XP2 declaration 0x297abd0
    uint32 GetGreatWorkSlotTypeHash() const;
    // XP2 declaration 0x21fe160
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    // XP2 declaration 0x205ae10
    const GameCore::Definition::GreatWorkObjectType * GetObjectReference() const;
    // XP2 declaration 0x2296950
    void SetObjectReference(const GameCore::Definition::GreatWorkObjectType * objectReference);
    // XP2 declaration 0x205adf0
    const GameCore::Definition::GreatWorkSlotType * GetSlotReference() const;
    // XP2 declaration 0x22969e0
    void SetSlotReference(const GameCore::Definition::GreatWorkSlotType * slotReference);
    // XP2 declaration 0x231c840
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

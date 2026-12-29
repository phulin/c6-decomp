#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWorkObjectType; }
namespace GameCore::Definition { class GreatWorkSlotType; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWork_ValidSubType; }

namespace GameCore::Definition {

class GreatWork_ValidSubTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fe1a0
    static GameCore::Definition::GreatWork_ValidSubType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe240
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe250
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

inline void GameCore::Definition::GreatWork_ValidSubType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::GreatWork_ValidSubType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GreatWork_ValidSubType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GreatWork_ValidSubType::GetGreatWorkSlotTypeHash() const {
    return m_GreatWorkSlotTypeHash;
}
inline uint32 GameCore::Definition::GreatWork_ValidSubType::GetGreatWorkObjectTypeHash() const {
    return m_GreatWorkObjectTypeHash;
}
namespace GameCore::Definition {
inline const GameCore::Definition::GreatWorkSlotType * GreatWork_ValidSubType::GetSlotReference() const { return m_SlotReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::GreatWorkObjectType * GreatWork_ValidSubType::GetObjectReference() const { return m_ObjectReference; }
}

namespace GameCore::Definition {
inline void GreatWork_ValidSubType::SetObjectReference(const GameCore::Definition::GreatWorkObjectType * objectReference) { m_ObjectReference = objectReference; }
}
namespace GameCore::Definition {
inline void GreatWork_ValidSubType::SetSlotReference(const GameCore::Definition::GreatWorkSlotType * slotReference) { m_SlotReference = slotReference; }
}
namespace GameCore::Definition {
inline void GreatWork_ValidSubType::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21fe260
void ResolveReferences_GreatWork_ValidSubTypeObjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWork_ValidSubTypeCollection & greatWork_ValidSubType, const GameCore::Definition::GreatWorkObjectTypeCollection & greatWorkObjectTypeDefinitions);
// XP2 declaration 0x21fe270
void ResolveReferences_GreatWork_ValidSubTypeSlotReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWork_ValidSubTypeCollection & greatWork_ValidSubType, const GameCore::Definition::GreatWorkSlotTypeCollection & greatWorkSlotTypeDefinitions);

} // namespace GameCore::Definition

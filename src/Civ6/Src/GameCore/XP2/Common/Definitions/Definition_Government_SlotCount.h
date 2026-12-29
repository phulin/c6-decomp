#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Government; }
namespace GameCore::Definition { class GovernmentSlot; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Government_SlotCount; }

namespace GameCore::Definition {

class Government_SlotCountCollectionBuilder {
public:
    // XP2 declaration 0x21fb1e0
    static GameCore::Definition::Government_SlotCount * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb2a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb2b0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

inline int32 GameCore::Definition::Government_SlotCount::GetNumSlots() const {
    return m_NumSlots;
}
inline void GameCore::Definition::Government_SlotCount::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Government_SlotCount::SetNumSlots(int32 numSlots) {
    this->m_NumSlots = numSlots;
}
inline int32 GameCore::Definition::Government_SlotCount::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Government_SlotCount::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::GovernmentSlot * Government_SlotCount::GetSlotReference() const { return m_SlotReference; }
}

namespace GameCore::Definition {
inline void Government_SlotCount::SetGovernmentReference(const GameCore::Definition::Government * governmentReference) { m_GovernmentReference = governmentReference; }
}
namespace GameCore::Definition {
inline void Government_SlotCount::SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference) { m_SlotReference = slotReference; }
}
namespace GameCore::Definition {
inline void Government_SlotCount::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21fb2c0
void ResolveReferences_Government_SlotCountGovernmentReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Government_SlotCountCollection & government_SlotCount, const GameCore::Definition::GovernmentCollection & governmentDefinitions);
// XP2 declaration 0x21fb2d0
void ResolveReferences_Government_SlotCountSlotReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Government_SlotCountCollection & government_SlotCount, const GameCore::Definition::GovernmentSlotCollection & governmentSlotDefinitions);

} // namespace GameCore::Definition

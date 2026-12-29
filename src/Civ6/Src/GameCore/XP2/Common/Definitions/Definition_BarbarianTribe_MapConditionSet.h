#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribe; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class BarbarianTribe_MapConditionSet final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_MapConditionSetTypeHash;
    uint32 m_TestHash;
    uint32 m_TribeTypeHash;
    int32 m_Priority;
    ::String::Basic m_MapConditionSetType;
    ::String::Basic m_Test;
    ::String::Basic m_TribeType;
    const GameCore::Definition::BarbarianTribe * m_TribeTypeReference;
public:
    // XP2 declaration 0x2222b50
    BarbarianTribe_MapConditionSet() = default;
    // XP2 declaration 0x2278a70
    // XP2 declaration 0x2278ab0
    BarbarianTribe_MapConditionSet(const GameCore::Definition::BarbarianTribe_MapConditionSet &);
    BarbarianTribe_MapConditionSet(GameCore::Definition::BarbarianTribe_MapConditionSet &&);
    GameCore::Definition::BarbarianTribe_MapConditionSet & operator=(const GameCore::Definition::BarbarianTribe_MapConditionSet &);
    GameCore::Definition::BarbarianTribe_MapConditionSet & operator=(GameCore::Definition::BarbarianTribe_MapConditionSet &&);
    // XP2 declaration 0x2283c90
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2222bd0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22acf20
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ad450
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231adb0
    const char * GetTypeName() const;
    const char * GetMapConditionSetType() const;
    // XP2 declaration 0x263d020
    uint32 GetMapConditionSetTypeHash() const;
    // XP2 declaration 0x21eab00
    void SetMapConditionSetType(const char * mapConditionSetType);
    // XP2 declaration 0x263cfe0
    int32 GetPriority() const;
    // XP2 declaration 0x2222be0
    void SetPriority(int32 priority);
    const char * GetTest() const;
    uint32 GetTestHash() const;
    // XP2 declaration 0x21eab40
    void SetTest(const char * test);
    const char * GetTribeType() const;
    // XP2 declaration 0x263cfd0
    uint32 GetTribeTypeHash() const;
    // XP2 declaration 0x21eab80
    void SetTribeType(const char * tribeType);
    const GameCore::Definition::BarbarianTribe * GetTribeTypeReference() const;
    // XP2 declaration 0x2283cf0
    void SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference);
    // XP2 declaration 0x231ad80
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribe_MapConditionSet; }

namespace GameCore::Definition {

class BarbarianTribe_MapConditionSetCollectionBuilder {
public:
    // XP2 declaration 0x21eabc0
    static GameCore::Definition::BarbarianTribe_MapConditionSet * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eaca0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eacb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline void GameCore::Definition::BarbarianTribe_MapConditionSet::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BarbarianTribe_MapConditionSet::SetPriority(int32 priority) {
    this->m_Priority = priority;
}
inline int32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BarbarianTribe_MapConditionSet::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetTypeHash() const {
    return m_MapConditionSetTypeHash;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetTribeTypeHash() const {
    return m_TribeTypeHash;
}
inline int32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetPriority() const {
    return m_Priority;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetMapConditionSetTypeHash() const {
    return m_MapConditionSetTypeHash;
}

namespace GameCore::Definition {
inline void BarbarianTribe_MapConditionSet::SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference) { m_TribeTypeReference = tribeTypeReference; }
}
namespace GameCore::Definition {
inline void BarbarianTribe_MapConditionSet::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231adb0
inline const char * BarbarianTribe_MapConditionSet::GetTypeName() const {
    return m_MapConditionSetType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21eacc0
void ResolveReferences_BarbarianTribe_MapConditionSetTribeTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribe_MapConditionSetCollection & barbarianTribe_MapConditionSet, const GameCore::Definition::BarbarianTribeCollection & barbarianTribeDefinitions);

} // namespace GameCore::Definition

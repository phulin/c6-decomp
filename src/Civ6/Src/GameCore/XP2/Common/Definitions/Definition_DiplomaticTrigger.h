#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class DiplomaticTrigger final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TriggerTypeHash;
    ::String::Basic m_TriggerType;
    GameCore::Definition::DiplomaticStateReferenceCollection m_RequiredStateCollection;
public:
    // XP2 declaration 0x222d3f0
    DiplomaticTrigger() = default;
    // XP2 declaration 0x227a9e0
    // XP2 declaration 0x227aa10
    DiplomaticTrigger(const GameCore::Definition::DiplomaticTrigger &);
    DiplomaticTrigger(GameCore::Definition::DiplomaticTrigger &&);
    GameCore::Definition::DiplomaticTrigger & operator=(const GameCore::Definition::DiplomaticTrigger &);
    GameCore::Definition::DiplomaticTrigger & operator=(GameCore::Definition::DiplomaticTrigger &&);
    // XP2 declaration 0x228ca70
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222d440
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2096d50
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c04f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22c0a10
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b940
    const char * GetTypeName() const;
    const char * GetTriggerType() const;
    uint32 GetTriggerTypeHash() const;
    // XP2 declaration 0x21f3c00
    void SetTriggerType(const char * triggerType);
    // XP2 declaration 0x2097240
    const GameCore::Definition::DiplomaticStateReferenceCollection & GetRequiredStateCollection() const;
    // XP2 declaration 0x228ca90
    void SetRequiredStateCollection(GameCore::Definition::DiplomaticStateReferenceCollection && requiredStateCollection);
    // XP2 declaration 0x231b910
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticTrigger; }

namespace GameCore::Definition {

class DiplomaticTriggerCollectionBuilder {
public:
    // XP2 declaration 0x21f3c40
    static GameCore::Definition::DiplomaticTrigger * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3cc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3cd0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline uint32 GameCore::Definition::DiplomaticTrigger::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::DiplomaticTrigger::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::DiplomaticTrigger::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticTrigger::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::DiplomaticTrigger::GetTypeHash() const {
    return m_TriggerTypeHash;
}

namespace GameCore::Definition {
inline void DiplomaticTrigger::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const DiplomaticStateReferenceCollection & DiplomaticTrigger::GetRequiredStateCollection() const {
    return m_RequiredStateCollection;
}
}
namespace GameCore::Definition {
inline void DiplomaticTrigger::SetRequiredStateCollection(DiplomaticStateReferenceCollection && requiredStateCollection) {
    m_RequiredStateCollection = std::move(requiredStateCollection);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231b940
inline const char * DiplomaticTrigger::GetTypeName() const {
    return m_TriggerType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21f3ce0
void ResolveReferences_DiplomaticTriggerRequiredStateCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticTriggerCollection & diplomaticTrigger, const GameCore::Definition::DiplomaticStateCollection & diplomaticStateDefinitions);

} // namespace GameCore::Definition

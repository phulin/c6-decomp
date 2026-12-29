#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticState; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class DiplomaticTriggers_RequiredState final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_RequiredState;
    ::String::Basic m_TriggerType;
    const GameCore::Definition::DiplomaticState * m_StateReference;
public:
    // XP2 declaration 0x222da20
    DiplomaticTriggers_RequiredState() = default;
    // XP2 declaration 0x227aa90
    // XP2 declaration 0x227aac0
    DiplomaticTriggers_RequiredState(const GameCore::Definition::DiplomaticTriggers_RequiredState &);
    DiplomaticTriggers_RequiredState(GameCore::Definition::DiplomaticTriggers_RequiredState &&);
    GameCore::Definition::DiplomaticTriggers_RequiredState & operator=(const GameCore::Definition::DiplomaticTriggers_RequiredState &);
    GameCore::Definition::DiplomaticTriggers_RequiredState & operator=(GameCore::Definition::DiplomaticTriggers_RequiredState &&);
    // XP2 declaration 0x228cc10
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222da80
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c0ff0
    void SetCollectionIndex(uint32 index);
    const char * GetRequiredState() const;
    // XP2 declaration 0x21f3eb0
    void SetRequiredState(const char * requiredState);
    const char * GetTriggerType() const;
    // XP2 declaration 0x21f3ed0
    void SetTriggerType(const char * triggerType);
    const GameCore::Definition::DiplomaticState * GetStateReference() const;
    // XP2 declaration 0x228cc30
    void SetStateReference(const GameCore::Definition::DiplomaticState * stateReference);
    // XP2 declaration 0x231b960
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticTriggers_RequiredState; }

namespace GameCore::Definition {

class DiplomaticTriggers_RequiredStateCollectionBuilder {
public:
    // XP2 declaration 0x21f3ef0
    static GameCore::Definition::DiplomaticTriggers_RequiredState * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3f90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3fa0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::DiplomaticTriggers_RequiredState::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::DiplomaticTriggers_RequiredState::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticTriggers_RequiredState::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void DiplomaticTriggers_RequiredState::SetRequiredState(const char * requiredState) {
    if (requiredState) {
        m_RequiredState = requiredState;
    } else {
        m_RequiredState.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticTriggers_RequiredState::SetTriggerType(const char * triggerType) {
    if (triggerType) {
        m_TriggerType = triggerType;
    } else {
        m_TriggerType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticTriggers_RequiredState::SetStateReference(const GameCore::Definition::DiplomaticState * stateReference) { m_StateReference = stateReference; }
}
namespace GameCore::Definition {
inline void DiplomaticTriggers_RequiredState::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * DiplomaticTriggers_RequiredStateCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticTriggers_RequiredStates";
}
}
namespace GameCore::Definition {
inline const char * DiplomaticTriggers_RequiredStateCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, RequiredState, TriggerType FROM DiplomaticTriggers_RequiredStates ORDER BY rowid";
}
}

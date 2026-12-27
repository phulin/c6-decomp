#pragma once
#include "GameCore/Definition/DiplomaticTriggers_RequiredState.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "Database/IDatabaseQuery1.hpp"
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
inline DiplomaticTriggers_RequiredState::~DiplomaticTriggers_RequiredState() = default;
}

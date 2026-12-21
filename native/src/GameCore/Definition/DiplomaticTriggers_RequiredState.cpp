#include "String/BasicT.inl"
#include "GameCore/Definition/DiplomaticTriggers_RequiredState.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"

// Linux XP2 RVA 0x222da80
void GameCore::Definition::DiplomaticTriggers_RequiredState::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x228cc10
int32 GameCore::Definition::DiplomaticTriggers_RequiredState::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c0ff0
void GameCore::Definition::DiplomaticTriggers_RequiredState::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3eb0
void DiplomaticTriggers_RequiredState::SetRequiredState(const char * requiredState) {
    if (requiredState) {
        m_RequiredState = requiredState;
    } else {
        m_RequiredState.Empty();
    }
}

// Linux XP2 RVA 0x21f3ed0
void DiplomaticTriggers_RequiredState::SetTriggerType(const char * triggerType) {
    if (triggerType) {
        m_TriggerType = triggerType;
    } else {
        m_TriggerType.Empty();
    }
}

// Linux XP2 RVA 0x228cc30
void DiplomaticTriggers_RequiredState::SetStateReference(const GameCore::Definition::DiplomaticState * stateReference) { m_StateReference = stateReference; }

// Linux XP2 RVA 0x231b960
void DiplomaticTriggers_RequiredState::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x222da20
DiplomaticTriggers_RequiredState::DiplomaticTriggers_RequiredState() = default;

// Linux XP2 RVA 0x227aa90
// Linux XP2 RVA 0x227aac0
DiplomaticTriggers_RequiredState::~DiplomaticTriggers_RequiredState() = default;

} // namespace GameCore::Definition

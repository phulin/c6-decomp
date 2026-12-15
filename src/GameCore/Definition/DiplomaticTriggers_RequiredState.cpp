#include "GameCore/Definition/DiplomaticTriggers_RequiredState.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3eb0
void DiplomaticTriggers_RequiredState::SetRequiredState(const char* requiredState) {
    m_RequiredState = requiredState ? requiredState : "";
}

// Linux XP2 RVA 0x21f3ed0
void DiplomaticTriggers_RequiredState::SetTriggerType(const char* triggerType) {
    m_TriggerType = triggerType ? triggerType : "";
}

// Linux XP2 RVA 0x222da20
DiplomaticTriggers_RequiredState::DiplomaticTriggers_RequiredState() = default;

// Linux XP2 RVA 0x227aa90
// Linux XP2 RVA 0x227aac0
DiplomaticTriggers_RequiredState::~DiplomaticTriggers_RequiredState() = default;

// Linux XP2 RVA 0x231b960
void DiplomaticTriggers_RequiredState::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228cc10
    [[nodiscard]] std::int32_t DiplomaticTriggers_RequiredState::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222da80
    void DiplomaticTriggers_RequiredState::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c0ff0
    void DiplomaticTriggers_RequiredState::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x228cc30
    void DiplomaticTriggers_RequiredState::SetStateReference(const DiplomaticState* stateReference) { m_StateReference = stateReference; }

    [[nodiscard]] const DiplomaticState* DiplomaticTriggers_RequiredState::state_reference() const { return m_StateReference; }

}

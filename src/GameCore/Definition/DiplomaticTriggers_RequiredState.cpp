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

// XP2 pending 0x231b960
void DiplomaticTriggers_RequiredState::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b960: ret
    */
    xp2::unimplemented(0x231b960);
}

} // namespace GameCore::Definition

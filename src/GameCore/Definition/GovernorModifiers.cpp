#include "GameCore/Definition/GovernorModifiers.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb840
void GovernorModifiers::SetGovernorType(const char* governorType) {
    m_GovernorType = governorType ? governorType : "";
}

// Linux XP2 RVA 0x21fb860
void GovernorModifiers::SetModifierId(const char* modifierId) {
    m_ModifierId = modifierId ? modifierId : "";
}

// Linux XP2 RVA 0x2236c60
GovernorModifiers::GovernorModifiers() = default;

// Linux XP2 RVA 0x227c8a0
// Linux XP2 RVA 0x227c8d0
GovernorModifiers::~GovernorModifiers() = default;

// XP2 pending 0x231c5c0
void GovernorModifiers::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c5c0: ret
    */
    xp2::unimplemented(0x231c5c0);
}

} // namespace GameCore::Definition

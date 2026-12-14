#include "GameCore/Definition/CommemorationModifiers.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0490
void CommemorationModifiers::SetCommemorationType(const char* commemorationType) {
    m_CommemorationType = commemorationType ? commemorationType : "";
}

// Linux XP2 RVA 0x21f04b0
void CommemorationModifiers::SetModifierId(const char* modifierId) {
    m_ModifierId = modifierId ? modifierId : "";
}

// Linux XP2 RVA 0x222a920
CommemorationModifiers::CommemorationModifiers() = default;

// Linux XP2 RVA 0x227a1b0
// Linux XP2 RVA 0x227a1e0
CommemorationModifiers::~CommemorationModifiers() = default;

// XP2 pending 0x231b4c0
void CommemorationModifiers::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b4c0: ret
    */
    xp2::unimplemented(0x231b4c0);
}

} // namespace GameCore::Definition

#include "GameCore/Definition/ComplimentModifiers.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0a90
void ComplimentModifiers::SetCommemorationType(const char* commemorationType) {
    m_CommemorationType = commemorationType ? commemorationType : "";
}

// Linux XP2 RVA 0x21f0ab0
void ComplimentModifiers::SetModifierId(const char* modifierId) {
    m_ModifierId = modifierId ? modifierId : "";
}

// Linux XP2 RVA 0x222af10
ComplimentModifiers::ComplimentModifiers() = default;

// Linux XP2 RVA 0x227a320
// Linux XP2 RVA 0x227a350
ComplimentModifiers::~ComplimentModifiers() = default;

// XP2 pending 0x231b530
void ComplimentModifiers::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b530: ret
    */
    xp2::unimplemented(0x231b530);
}

} // namespace GameCore::Definition

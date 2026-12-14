#include "GameCore/Definition/GreatWorkModifier.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fd960
void GreatWorkModifier::SetGreatWorkType(const char* greatWorkType) {
    m_GreatWorkType = greatWorkType ? greatWorkType : "";
}

// Linux XP2 RVA 0x21fd980
void GreatWorkModifier::SetModifierID(const char* modifierID) {
    m_ModifierID = modifierID ? modifierID : "";
}

// Linux XP2 RVA 0x2238f20
GreatWorkModifier::GreatWorkModifier() = default;

// Linux XP2 RVA 0x227ce80
// Linux XP2 RVA 0x227ceb0
GreatWorkModifier::~GreatWorkModifier() = default;

// XP2 pending 0x231c880
void GreatWorkModifier::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c880: ret
    */
    xp2::unimplemented(0x231c880);
}

} // namespace GameCore::Definition

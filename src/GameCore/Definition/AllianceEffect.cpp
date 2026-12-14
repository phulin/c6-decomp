#include "GameCore/Definition/AllianceEffect.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8fb0
void AllianceEffect::SetAllianceType(const char* allianceType) {
    if (allianceType) m_AllianceType = allianceType;
    else m_AllianceType.reset();
}

// Linux XP2 RVA 0x21e9010
void AllianceEffect::SetModifierID(const char* modifierID) {
    if (modifierID) m_ModifierID = modifierID;
    else m_ModifierID.reset();
}

// Linux XP2 RVA 0x2221a30
AllianceEffect::AllianceEffect() = default;

// Linux XP2 RVA 0x2278600
// Linux XP2 RVA 0x2278630
AllianceEffect::~AllianceEffect() = default;

// XP2 pending 0x231ac20
void AllianceEffect::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ac20: ret
    */
    xp2::unimplemented(0x231ac20);
}

} // namespace GameCore::Definition

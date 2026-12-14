#include "GameCore/Definition/TraitModifier.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a380
void TraitModifier::SetModifierId(const char* modifierId) {
    m_ModifierId = modifierId ? modifierId : "";
    m_ModifierIdHash = modifierId ? c6::initialization::MakeHash(modifierId) : 0;
}

// Linux XP2 RVA 0x221a3c0
void TraitModifier::SetTraitType(const char* traitType) {
    m_TraitType = traitType ? traitType : "";
}

// Linux XP2 RVA 0x2272b40
TraitModifier::TraitModifier() = default;

// Linux XP2 RVA 0x2280f70
// Linux XP2 RVA 0x2280fa0
TraitModifier::~TraitModifier() = default;

// XP2 pending 0x231eac0
void TraitModifier::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231eac0: ret
    */
    xp2::unimplemented(0x231eac0);
}

} // namespace GameCore::Definition

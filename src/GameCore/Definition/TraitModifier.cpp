#include "GameCore/Definition/TraitModifier.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a380
void TraitModifier::SetModifierId(const char* modifierId) {
    m_ModifierId = modifierId ? modifierId : "";
    m_ModifierIdHash = modifierId ? GameCore::Utilities::MakeHash(modifierId) : 0;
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

// Linux XP2 RVA 0x231eac0
void TraitModifier::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition

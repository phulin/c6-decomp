#include "GameCore/Definition/PolicyModifier.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205730
void PolicyModifier::SetModifierId(const char* modifierId) {
    m_ModifierId = modifierId ? modifierId : "";
}

// Linux XP2 RVA 0x2205750
void PolicyModifier::SetPolicyType(const char* policyType) {
    m_PolicyType = policyType ? policyType : "";
}

// Linux XP2 RVA 0x2241bb0
PolicyModifier::PolicyModifier() = default;

// Linux XP2 RVA 0x227e940
// Linux XP2 RVA 0x227e970
PolicyModifier::~PolicyModifier() = default;

// XP2 pending 0x231d520
void PolicyModifier::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d520: ret
    */
    xp2::unimplemented(0x231d520);
}

} // namespace GameCore::Definition

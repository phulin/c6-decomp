#include "GameCore/Definition/policy_government_exclusive_xp2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205830
void Policy_GovernmentExclusive_XP2::SetGovernmentType(const char* governmentType) {
    if (governmentType) m_GovernmentType = governmentType;
    else m_GovernmentType.reset();
}

// Linux XP2 RVA 0x2205890
void Policy_GovernmentExclusive_XP2::SetPolicyType(const char* policyType) {
    if (policyType) m_PolicyType = policyType;
    else m_PolicyType.reset();
}

// Linux XP2 RVA 0x2241c20
Policy_GovernmentExclusive_XP2::Policy_GovernmentExclusive_XP2() = default;

// Linux XP2 RVA 0x227e990
// Linux XP2 RVA 0x227e9c0
Policy_GovernmentExclusive_XP2::~Policy_GovernmentExclusive_XP2() = default;

// Linux XP2 RVA 0x231d4b0
void Policy_GovernmentExclusive_XP2::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition

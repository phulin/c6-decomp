#include "GameCore/Definition/obsolete_policy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204e80
void ObsoletePolicy::SetObsoletePolicy(const char* obsoletePolicy) {
    if (obsoletePolicy) m_ObsoletePolicy = obsoletePolicy;
    else m_ObsoletePolicy.reset();
}

// Linux XP2 RVA 0x2204ee0
void ObsoletePolicy::SetPolicyType(const char* policyType) {
    m_PolicyType = policyType ? policyType : "";
}

// Linux XP2 RVA 0x2204f00
void ObsoletePolicy::SetRequiresAvailableGreatPersonClass(const char* requiresAvailableGreatPersonClass) {
    if (requiresAvailableGreatPersonClass) m_RequiresAvailableGreatPersonClass = requiresAvailableGreatPersonClass;
    else m_RequiresAvailableGreatPersonClass.reset();
}

// Linux XP2 RVA 0x2241210
ObsoletePolicy::ObsoletePolicy() = default;

// Linux XP2 RVA 0x227e7c0
// Linux XP2 RVA 0x227e800
ObsoletePolicy::~ObsoletePolicy() = default;

// Linux XP2 RVA 0x231d3e0
void ObsoletePolicy::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition

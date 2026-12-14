#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22059f0
void Policy_XP1::SetMaximumGameEra(const char* maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.reset();
}

// Linux XP2 RVA 0x2205a50
void Policy_XP1::SetMinimumGameEra(const char* minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.reset();
}

// Linux XP2 RVA 0x2205ab0
void Policy_XP1::SetPolicyType(const char* policyType) {
    m_PolicyType = policyType ? policyType : "";
    m_PolicyTypeHash = policyType ? GameCore::Utilities::MakeHash(policyType) : 0;
}

// Linux XP2 RVA 0x2241c90
Policy_XP1::Policy_XP1() = default;

// Linux XP2 RVA 0x227e9e0
// Linux XP2 RVA 0x227ea20
Policy_XP1::~Policy_XP1() = default;

// Linux XP2 RVA 0x231d4c0
void Policy_XP1::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d4f0
const char* Policy_XP1::GetTypeName() const {
    return m_PolicyType.c_str();
}

} // namespace GameCore::Definition

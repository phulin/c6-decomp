#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb070
void GovernmentTier::SetTierType(const char* tierType) {
    m_TierType = tierType ? tierType : "";
    m_TierTypeHash = tierType ? GameCore::Utilities::MakeHash(tierType) : 0;
}

// Linux XP2 RVA 0x22363d0
GovernmentTier::GovernmentTier() = default;

// Linux XP2 RVA 0x227c650
// Linux XP2 RVA 0x227c680
GovernmentTier::~GovernmentTier() = default;

// Linux XP2 RVA 0x231c460
void GovernmentTier::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c490
const char* GovernmentTier::GetTypeName() const {
    return m_TierType.c_str();
}

} // namespace GameCore::Definition

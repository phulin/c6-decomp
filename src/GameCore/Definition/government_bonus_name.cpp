#include "GameCore/Definition/government_bonus_name.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fae50
void GovernmentBonusName::SetGovernmentBonusType(const char* governmentBonusType) {
    m_GovernmentBonusType = governmentBonusType ? governmentBonusType : "";
    m_GovernmentBonusTypeHash = governmentBonusType ? c6::initialization::MakeHash(governmentBonusType) : 0;
}

// Linux XP2 RVA 0x2236300
GovernmentBonusName::GovernmentBonusName() = default;

// Linux XP2 RVA 0x227c5b0
// Linux XP2 RVA 0x227c5e0
GovernmentBonusName::~GovernmentBonusName() = default;

// Linux XP2 RVA 0x231c3d0
void GovernmentBonusName::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c400
const char* GovernmentBonusName::GetTypeName() const {
    return m_GovernmentBonusType.c_str();
}

} // namespace GameCore::Definition

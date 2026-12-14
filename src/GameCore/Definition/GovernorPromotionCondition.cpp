#include "GameCore/Definition/GovernorPromotionCondition.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbb20
void GovernorPromotionCondition::SetEarliestGameEra(const char* earliestGameEra) {
    if (earliestGameEra) m_EarliestGameEra = earliestGameEra;
    else m_EarliestGameEra.reset();
}

// Linux XP2 RVA 0x21fbb80
void GovernorPromotionCondition::SetGovernorPromotionType(const char* governorPromotionType) {
    m_GovernorPromotionType = governorPromotionType ? governorPromotionType : "";
    m_GovernorPromotionTypeHash = governorPromotionType ? GameCore::Utilities::MakeHash(governorPromotionType) : 0;
}

// Linux XP2 RVA 0x2237000
GovernorPromotionCondition::GovernorPromotionCondition() = default;

// Linux XP2 RVA 0x227c9a0
// Linux XP2 RVA 0x227c9d0
GovernorPromotionCondition::~GovernorPromotionCondition() = default;

// Linux XP2 RVA 0x231c610
void GovernorPromotionCondition::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c640
const char* GovernorPromotionCondition::GetTypeName() const {
    return m_GovernorPromotionType.c_str();
}

} // namespace GameCore::Definition

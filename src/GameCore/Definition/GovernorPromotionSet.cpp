#include "GameCore/Definition/GovernorPromotionSet.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbee0
void GovernorPromotionSet::SetGovernorPromotion(const char* governorPromotion) {
    m_GovernorPromotion = governorPromotion ? governorPromotion : "";
}

// Linux XP2 RVA 0x21fbf00
void GovernorPromotionSet::SetGovernorType(const char* governorType) {
    m_GovernorType = governorType ? governorType : "";
}

// Linux XP2 RVA 0x2237360
GovernorPromotionSet::GovernorPromotionSet() = default;

// Linux XP2 RVA 0x227ca90
// Linux XP2 RVA 0x227cac0
GovernorPromotionSet::~GovernorPromotionSet() = default;

// XP2 pending 0x231c6b0
void GovernorPromotionSet::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c6b0: ret
    */
    xp2::unimplemented(0x231c6b0);
}

} // namespace GameCore::Definition

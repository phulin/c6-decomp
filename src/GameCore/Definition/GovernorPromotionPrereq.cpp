#include "GameCore/Definition/GovernorPromotionPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbde0
void GovernorPromotionPrereq::SetGovernorPromotionType(const char* governorPromotionType) {
    m_GovernorPromotionType = governorPromotionType ? governorPromotionType : "";
}

// Linux XP2 RVA 0x21fbe00
void GovernorPromotionPrereq::SetPrereqGovernorPromotion(const char* prereqGovernorPromotion) {
    m_PrereqGovernorPromotion = prereqGovernorPromotion ? prereqGovernorPromotion : "";
}

// Linux XP2 RVA 0x22372f0
GovernorPromotionPrereq::GovernorPromotionPrereq() = default;

// Linux XP2 RVA 0x227ca40
// Linux XP2 RVA 0x227ca70
GovernorPromotionPrereq::~GovernorPromotionPrereq() = default;

// XP2 pending 0x231c680
void GovernorPromotionPrereq::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231c680: ret
    */
    xp2::unimplemented(0x231c680);
}

} // namespace GameCore::Definition

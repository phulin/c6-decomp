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

// Linux XP2 RVA 0x231c680
void GovernorPromotionPrereq::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2237350
    void GovernorPromotionPrereq::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22d6ef0
    void GovernorPromotionPrereq::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

}

#include "String/BasicT.inl"
#include "GameCore/Definition/GovernorPromotionPrereq.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x2237350
void GameCore::Definition::GovernorPromotionPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22d6ef0
void GameCore::Definition::GovernorPromotionPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbde0
void GovernorPromotionPrereq::SetGovernorPromotionType(const char * governorPromotionType) {
    if (governorPromotionType) {
        m_GovernorPromotionType = governorPromotionType;
    } else {
        m_GovernorPromotionType.Empty();
    }
}

// Linux XP2 RVA 0x21fbe00
void GovernorPromotionPrereq::SetPrereqGovernorPromotion(const char * prereqGovernorPromotion) {
    if (prereqGovernorPromotion) {
        m_PrereqGovernorPromotion = prereqGovernorPromotion;
    } else {
        m_PrereqGovernorPromotion.Empty();
    }
}

// Linux XP2 RVA 0x231c680
void GovernorPromotionPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x22372f0
GovernorPromotionPrereq::GovernorPromotionPrereq() = default;

// Linux XP2 RVA 0x227ca40
// Linux XP2 RVA 0x227ca70
GovernorPromotionPrereq::~GovernorPromotionPrereq() = default;

} // namespace GameCore::Definition

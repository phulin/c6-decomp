#include "String/BasicT.inl"
#include "GameCore/Definition/GovernorPromotionSet.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x22373c0
void GameCore::Definition::GovernorPromotionSet::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22d71f0
void GameCore::Definition::GovernorPromotionSet::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbee0
void GovernorPromotionSet::SetGovernorPromotion(const char * governorPromotion) {
    if (governorPromotion) {
        m_GovernorPromotion = governorPromotion;
    } else {
        m_GovernorPromotion.Empty();
    }
}

// Linux XP2 RVA 0x21fbf00
void GovernorPromotionSet::SetGovernorType(const char * governorType) {
    if (governorType) {
        m_GovernorType = governorType;
    } else {
        m_GovernorType.Empty();
    }
}

// Linux XP2 RVA 0x231c6b0
void GovernorPromotionSet::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2237360
GovernorPromotionSet::GovernorPromotionSet() = default;

// Linux XP2 RVA 0x227ca90
// Linux XP2 RVA 0x227cac0
GovernorPromotionSet::~GovernorPromotionSet() = default;

} // namespace GameCore::Definition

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

// Linux XP2 RVA 0x231c6b0
void GovernorPromotionSet::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22373c0
    void GovernorPromotionSet::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22d71f0
    void GovernorPromotionSet::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

}

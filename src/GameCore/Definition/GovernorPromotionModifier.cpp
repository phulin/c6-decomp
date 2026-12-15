#include "GameCore/Definition/GovernorPromotionModifier.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbcd0
void GovernorPromotionModifier::SetGovernorPromotionType(const char* governorPromotionType) {
    m_GovernorPromotionType = governorPromotionType ? governorPromotionType : "";
}

// Linux XP2 RVA 0x21fbcf0
void GovernorPromotionModifier::SetModifierId(const char* modifierId) {
    m_ModifierId = modifierId ? modifierId : "";
}

// Linux XP2 RVA 0x2237180
GovernorPromotionModifier::GovernorPromotionModifier() = default;

// Linux XP2 RVA 0x227c9f0
// Linux XP2 RVA 0x227ca20
GovernorPromotionModifier::~GovernorPromotionModifier() = default;

// Linux XP2 RVA 0x231c650
void GovernorPromotionModifier::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2295a80
    [[nodiscard]] std::int32_t GovernorPromotionModifier::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22371e0
    void GovernorPromotionModifier::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22d6bf0
    void GovernorPromotionModifier::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2295aa0
    void GovernorPromotionModifier::SetGovernorPromotionReference(const GovernorPromotion* governorPromotionReference) { m_GovernorPromotionReference = governorPromotionReference; }

    // Linux XP2 RVA 0x242fa80
    [[nodiscard]] const GovernorPromotion* GovernorPromotionModifier::GetGovernorPromotionReference() const { return m_GovernorPromotionReference; }

    // Linux XP2 RVA 0x242fa90
    [[nodiscard]] const char* GovernorPromotionModifier::GetModifierId() const { return m_ModifierId.c_str(); }

}

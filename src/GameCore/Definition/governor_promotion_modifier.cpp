#include "GameCore/Definition/governor_promotion_modifier.hpp"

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

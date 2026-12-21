#include "String/BasicT.inl"
#include "GameCore/Definition/GovernorPromotionModifier.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"

// Linux XP2 RVA 0x22371e0
void GameCore::Definition::GovernorPromotionModifier::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2295a80
int32 GameCore::Definition::GovernorPromotionModifier::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22d6bf0
void GameCore::Definition::GovernorPromotionModifier::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbcd0
void GovernorPromotionModifier::SetGovernorPromotionType(const char * governorPromotionType) {
    if (governorPromotionType) {
        m_GovernorPromotionType = governorPromotionType;
    } else {
        m_GovernorPromotionType.Empty();
    }
}

// Linux XP2 RVA 0x21fbcf0
void GovernorPromotionModifier::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}

// Linux XP2 RVA 0x2295aa0
void GovernorPromotionModifier::SetGovernorPromotionReference(const GameCore::Definition::GovernorPromotion * governorPromotionReference) { m_GovernorPromotionReference = governorPromotionReference; }

// Linux XP2 RVA 0x231c650
void GovernorPromotionModifier::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x242fa80
const GameCore::Definition::GovernorPromotion * GovernorPromotionModifier::GetGovernorPromotionReference() const { return m_GovernorPromotionReference; }

// Linux XP2 RVA 0x242fa90
const char * GovernorPromotionModifier::GetModifierId() const { return m_ModifierId.c_str(); }

// Linux XP2 RVA 0x2237180
GovernorPromotionModifier::GovernorPromotionModifier() = default;

// Linux XP2 RVA 0x227c9f0
// Linux XP2 RVA 0x227ca20
GovernorPromotionModifier::~GovernorPromotionModifier() = default;

} // namespace GameCore::Definition

#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/GovernorPromotionCondition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2237060
void GameCore::Definition::GovernorPromotionCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2237070
void GameCore::Definition::GovernorPromotionCondition::SetIsHiddenWithoutPrereqs(bool hiddenWithoutPrereqs) {
    this->m_HiddenWithoutPrereqs = hiddenWithoutPrereqs;
}

// Linux XP2 RVA 0x2295a20
int32 GameCore::Definition::GovernorPromotionCondition::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22d63e0
void GameCore::Definition::GovernorPromotionCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22d6910
uint32 GameCore::Definition::GovernorPromotionCondition::GetTypeHash() const {
    return m_GovernorPromotionTypeHash;
}

// Linux XP2 RVA 0x2b0d940
uint32 GameCore::Definition::GovernorPromotionCondition::GetGovernorPromotionTypeHash() const {
    return m_GovernorPromotionTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbb20
void GovernorPromotionCondition::SetEarliestGameEra(const char * earliestGameEra) {
    if (earliestGameEra) m_EarliestGameEra = earliestGameEra;
    else m_EarliestGameEra.Clear();
}

// Linux XP2 RVA 0x21fbb80
void GovernorPromotionCondition::SetGovernorPromotionType(const char * governorPromotionType) {
    if (governorPromotionType) {
        m_GovernorPromotionType = governorPromotionType;
        m_GovernorPromotionTypeHash = GameCore::Utilities::MakeHash(governorPromotionType);
    } else {
        m_GovernorPromotionType.Empty();
        m_GovernorPromotionTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2295a40
void GovernorPromotionCondition::SetEarliestGameEraReference(const GameCore::Definition::Era * earliestGameEraReference) { m_EarliestGameEraReference = earliestGameEraReference; }

// Linux XP2 RVA 0x231c610
void GovernorPromotionCondition::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c640
const char * GovernorPromotionCondition::GetTypeName() const {
    return m_GovernorPromotionType.c_str();
}

// Linux XP2 RVA 0x2b0d950
const GameCore::Definition::Era * GovernorPromotionCondition::GetEarliestGameEraReference() const { return m_EarliestGameEraReference; }

// Linux XP2 RVA 0x2237000
GovernorPromotionCondition::GovernorPromotionCondition() = default;

// Linux XP2 RVA 0x227c9a0
// Linux XP2 RVA 0x227c9d0
GovernorPromotionCondition::~GovernorPromotionCondition() = default;

} // namespace GameCore::Definition

#include "GameCore/Definition/GovernorPromotionCondition.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fbb20
void GovernorPromotionCondition::SetEarliestGameEra(const char* earliestGameEra) {
    if (earliestGameEra) m_EarliestGameEra = earliestGameEra;
    else m_EarliestGameEra.reset();
}

// Linux XP2 RVA 0x21fbb80
void GovernorPromotionCondition::SetGovernorPromotionType(const char* governorPromotionType) {
    m_GovernorPromotionType = governorPromotionType ? governorPromotionType : "";
    m_GovernorPromotionTypeHash = governorPromotionType ? GameCore::Utilities::MakeHash(governorPromotionType) : 0;
}

// Linux XP2 RVA 0x2237000
GovernorPromotionCondition::GovernorPromotionCondition() = default;

// Linux XP2 RVA 0x227c9a0
// Linux XP2 RVA 0x227c9d0
GovernorPromotionCondition::~GovernorPromotionCondition() = default;

// Linux XP2 RVA 0x231c610
void GovernorPromotionCondition::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c640
const char* GovernorPromotionCondition::GetTypeName() const {
    return m_GovernorPromotionType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2295a20
    [[nodiscard]] std::int32_t GovernorPromotionCondition::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2237060
    void GovernorPromotionCondition::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22d63e0
    void GovernorPromotionCondition::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22d6910
    [[nodiscard]] std::uint32_t GovernorPromotionCondition::GetTypeHash() const { return m_GovernorPromotionTypeHash; }

    // Linux XP2 RVA 0x2237070
    void GovernorPromotionCondition::SetIsHiddenWithoutPrereqs(bool hiddenWithoutPrereqs) { m_HiddenWithoutPrereqs = hiddenWithoutPrereqs; }

    // Linux XP2 RVA 0x2295a40
    void GovernorPromotionCondition::SetEarliestGameEraReference(const Era* earliestGameEraReference) { m_EarliestGameEraReference = earliestGameEraReference; }

    // Linux XP2 RVA 0x2b0d950
    [[nodiscard]] const Era* GovernorPromotionCondition::GetEarliestGameEraReference() const { return m_EarliestGameEraReference; }

    // Linux XP2 RVA 0x2b0d940
    [[nodiscard]] std::uint32_t GovernorPromotionCondition::GetGovernorPromotionTypeHash() const { return m_GovernorPromotionTypeHash; }

}

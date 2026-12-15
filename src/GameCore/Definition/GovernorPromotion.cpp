#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2104380
const char* GovernorPromotion::GetGovernorPromotionType() const {
    return m_GovernorPromotionType.c_str();
}

// Linux XP2 RVA 0x21fb940
void GovernorPromotion::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21fb960
void GovernorPromotion::SetGovernorPromotionType(const char* governorPromotionType) {
    m_GovernorPromotionType = governorPromotionType ? governorPromotionType : "";
    m_GovernorPromotionTypeHash = governorPromotionType ? GameCore::Utilities::MakeHash(governorPromotionType) : 0;
}

// Linux XP2 RVA 0x21fb9a0
void GovernorPromotion::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2236cd0
GovernorPromotion::GovernorPromotion() = default;

// Linux XP2 RVA 0x227c900
// Linux XP2 RVA 0x227c950
GovernorPromotion::~GovernorPromotion() = default;

// Linux XP2 RVA 0x231c5d0
void GovernorPromotion::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295d3e0
const char* GovernorPromotion::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2294fd0
    [[nodiscard]] std::int32_t GovernorPromotion::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2236d60
    void GovernorPromotion::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22d5bd0
    void GovernorPromotion::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2236d70
    void GovernorPromotion::SetIsBaseAbility(bool baseAbility) { m_BaseAbility = baseAbility; }

    // Linux XP2 RVA 0x2236d80
    void GovernorPromotion::SetColumn(std::int32_t column) { m_Column = column; }

    // Linux XP2 RVA 0x2dcec20
    [[nodiscard]] std::uint32_t GovernorPromotion::GetGovernorPromotionTypeHash() const { return m_GovernorPromotionTypeHash; }

    // Linux XP2 RVA 0x21d5d10
    [[nodiscard]] std::int32_t GovernorPromotion::GetLevel() const { return m_Level; }

    // Linux XP2 RVA 0x2236d90
    void GovernorPromotion::SetLevel(std::int32_t level) { m_Level = level; }

    // Linux XP2 RVA 0x2295920
    void GovernorPromotion::SetGovernorCollection(GovernorReferenceCollection&& governorCollection) { m_GovernorCollection = std::move(governorCollection); }

    // Linux XP2 RVA 0x22959e0
    void GovernorPromotion::SetPrereqGovernorPromotions(GovernorPromotionReferenceCollection&& prereqGovernorPromotions) { m_PrereqGovernorPromotions = std::move(prereqGovernorPromotions); }

    // Linux XP2 RVA 0x21d5cd0
    [[nodiscard]] const DefinitionReferenceCollection<Governor>& GovernorPromotion::GetGovernorCollection() const { return m_GovernorCollection; }

    // Linux XP2 RVA 0x2b0d910
    [[nodiscard]] const DefinitionReferenceCollection<GovernorPromotion>& GovernorPromotion::GetPrereqGovernorPromotions() const { return m_PrereqGovernorPromotions; }

    // Linux XP2 RVA 0x231c600
    [[nodiscard]] const char* GovernorPromotion::GetTypeName() const { return m_GovernorPromotionType.c_str(); }

    // Linux XP2 RVA 0x2b0d850
    [[nodiscard]] bool GovernorPromotion::IsBaseAbility() const { return m_BaseAbility; }

    // Linux XP2 RVA 0x2119360
    [[nodiscard]] std::uint32_t GovernorPromotion::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x21195c0
    [[nodiscard]] std::uint32_t GovernorPromotion::GetTypeHash() const { return m_GovernorPromotionTypeHash; }

}

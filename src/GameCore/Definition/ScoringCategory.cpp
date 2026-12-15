#include "GameCore/Definition/ScoringCategory.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217160
void ScoringCategory::SetCategoryType(const char* categoryType) {
    m_CategoryType = categoryType ? categoryType : "";
    m_CategoryTypeHash = categoryType ? GameCore::Utilities::MakeHash(categoryType) : 0;
}

// Linux XP2 RVA 0x22171a0
void ScoringCategory::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x226dca0
ScoringCategory::ScoringCategory() = default;

// Linux XP2 RVA 0x2280230
// Linux XP2 RVA 0x2280270
ScoringCategory::~ScoringCategory() = default;

// Linux XP2 RVA 0x231e250
void ScoringCategory::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e280
const char* ScoringCategory::GetTypeName() const {
    return m_CategoryType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2320b40
    [[nodiscard]] std::int32_t ScoringCategory::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226dd10
    void ScoringCategory::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2302bf0
    void ScoringCategory::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2303120
    [[nodiscard]] std::uint32_t ScoringCategory::GetTypeHash() const { return m_CategoryTypeHash; }

    // Linux XP2 RVA 0x226dd20
    void ScoringCategory::SetMultiplier(float multiplier) { m_Multiplier = multiplier; }

    // Linux XP2 RVA 0x2320e20
    void ScoringCategory::SetScoringLineItemCollection(ScoringLineItemReferenceCollection&& scoringLineItemCollection) { m_ScoringLineItemCollection = std::move(scoringLineItemCollection); }

    // Linux XP2 RVA 0x2b7c560
    [[nodiscard]] const char* ScoringCategory::GetCategoryType() const { return m_CategoryType.c_str(); }

    // Linux XP2 RVA 0x2b7c580
    [[nodiscard]] float ScoringCategory::GetMultiplier() const { return m_Multiplier; }

    // Linux XP2 RVA 0x2b7c590
    [[nodiscard]] const DefinitionReferenceCollection<ScoringLineItem>& ScoringCategory::GetScoringLineItemCollection() const { return m_ScoringLineItemCollection; }

    // Linux XP2 RVA 0x2b7c570
    [[nodiscard]] std::uint32_t ScoringCategory::GetCollectionIndex() const { return m_CollectionIndex; }

}

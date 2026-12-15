#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0590
void CommemorationType::SetCategoryDescription(const char* categoryDescription) {
    if (categoryDescription) m_CategoryDescription = categoryDescription;
    else m_CategoryDescription.reset();
}

// Linux XP2 RVA 0x21f05f0
void CommemorationType::SetCommemorationType(const char* commemorationType) {
    m_CommemorationType = commemorationType ? commemorationType : "";
    m_CommemorationTypeHash = commemorationType ? GameCore::Utilities::MakeHash(commemorationType) : 0;
}

// Linux XP2 RVA 0x21f0630
void CommemorationType::SetDarkAgeBonusDescription(const char* darkAgeBonusDescription) {
    if (darkAgeBonusDescription) m_DarkAgeBonusDescription = darkAgeBonusDescription;
    else m_DarkAgeBonusDescription.reset();
}

// Linux XP2 RVA 0x21f0690
void CommemorationType::SetGoldenAgeBonusDescription(const char* goldenAgeBonusDescription) {
    if (goldenAgeBonusDescription) m_GoldenAgeBonusDescription = goldenAgeBonusDescription;
    else m_GoldenAgeBonusDescription.reset();
}

// Linux XP2 RVA 0x21f06f0
void CommemorationType::SetMaximumGameEra(const char* maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.reset();
}

// Linux XP2 RVA 0x21f0750
void CommemorationType::SetMinimumGameEra(const char* minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.reset();
}

// Linux XP2 RVA 0x21f07b0
void CommemorationType::SetNormalAgeBonusDescription(const char* normalAgeBonusDescription) {
    if (normalAgeBonusDescription) m_NormalAgeBonusDescription = normalAgeBonusDescription;
    else m_NormalAgeBonusDescription.reset();
}

// Linux XP2 RVA 0x222a990
CommemorationType::CommemorationType() = default;

// Linux XP2 RVA 0x227a220
// Linux XP2 RVA 0x227a2a0
CommemorationType::~CommemorationType() = default;

// Linux XP2 RVA 0x231b4d0
void CommemorationType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b500
const char* CommemorationType::GetTypeName() const {
    return m_CommemorationType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2112860
    [[nodiscard]] std::int32_t CommemorationType::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222aaa0
    void CommemorationType::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b9970
    void CommemorationType::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x228b660
    void CommemorationType::SetCommemorationCollection(CommemorationModifiersReferenceCollection&& commemorationCollection) { m_CommemorationCollection = std::move(commemorationCollection); }

    // Linux XP2 RVA 0x228b9e0
    void CommemorationType::SetComplimentCollection(ComplimentModifiersReferenceCollection&& complimentCollection) { m_ComplimentCollection = std::move(complimentCollection); }

    // Linux XP2 RVA 0x228baa0
    void CommemorationType::SetMaximumGameEraReference(const Era* maximumGameEraReference) { m_MaximumGameEraReference = maximumGameEraReference; }

    // Linux XP2 RVA 0x228bad0
    void CommemorationType::SetMinimumGameEraReference(const Era* minimumGameEraReference) { m_MinimumGameEraReference = minimumGameEraReference; }

    // Linux XP2 RVA 0x2104300
    [[nodiscard]] const char* CommemorationType::GetCommemorationType() const { return m_CommemorationType.c_str(); }

    // Linux XP2 RVA 0x299de90
    [[nodiscard]] const Era* CommemorationType::GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }

    // Linux XP2 RVA 0x299de80
    [[nodiscard]] const Era* CommemorationType::GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }

    // Linux XP2 RVA 0x2112850
    [[nodiscard]] std::uint32_t CommemorationType::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22b9e90
    [[nodiscard]] std::uint32_t CommemorationType::GetTypeHash() const { return m_CommemorationTypeHash; }

}

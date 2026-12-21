#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/CommemorationType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2112850
uint32 GameCore::Definition::CommemorationType::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2112860
int32 GameCore::Definition::CommemorationType::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x222aaa0
void GameCore::Definition::CommemorationType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22b9970
void GameCore::Definition::CommemorationType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22b9e90
uint32 GameCore::Definition::CommemorationType::GetTypeHash() const {
    return m_CommemorationTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2104300
const char * CommemorationType::GetCommemorationType() const { return m_CommemorationType.c_str(); }

// Linux XP2 RVA 0x21f0590
void CommemorationType::SetCategoryDescription(const char * categoryDescription) {
    if (categoryDescription) m_CategoryDescription = categoryDescription;
    else m_CategoryDescription.Clear();
}

// Linux XP2 RVA 0x21f05f0
void CommemorationType::SetCommemorationType(const char * commemorationType) {
    if (commemorationType) {
        m_CommemorationType = commemorationType;
        m_CommemorationTypeHash = GameCore::Utilities::MakeHash(commemorationType);
    } else {
        m_CommemorationType.Empty();
        m_CommemorationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f0630
void CommemorationType::SetDarkAgeBonusDescription(const char * darkAgeBonusDescription) {
    if (darkAgeBonusDescription) m_DarkAgeBonusDescription = darkAgeBonusDescription;
    else m_DarkAgeBonusDescription.Clear();
}

// Linux XP2 RVA 0x21f0690
void CommemorationType::SetGoldenAgeBonusDescription(const char * goldenAgeBonusDescription) {
    if (goldenAgeBonusDescription) m_GoldenAgeBonusDescription = goldenAgeBonusDescription;
    else m_GoldenAgeBonusDescription.Clear();
}

// Linux XP2 RVA 0x21f06f0
void CommemorationType::SetMaximumGameEra(const char * maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.Clear();
}

// Linux XP2 RVA 0x21f0750
void CommemorationType::SetMinimumGameEra(const char * minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.Clear();
}

// Linux XP2 RVA 0x21f07b0
void CommemorationType::SetNormalAgeBonusDescription(const char * normalAgeBonusDescription) {
    if (normalAgeBonusDescription) m_NormalAgeBonusDescription = normalAgeBonusDescription;
    else m_NormalAgeBonusDescription.Clear();
}

// Linux XP2 RVA 0x228baa0
void CommemorationType::SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference) { m_MaximumGameEraReference = maximumGameEraReference; }

// Linux XP2 RVA 0x228bad0
void CommemorationType::SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference) { m_MinimumGameEraReference = minimumGameEraReference; }

// Linux XP2 RVA 0x231b4d0
void CommemorationType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b500
const char * CommemorationType::GetTypeName() const {
    return m_CommemorationType.c_str();
}

// Linux XP2 RVA 0x299de80
const GameCore::Definition::Era * CommemorationType::GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }

// Linux XP2 RVA 0x299de90
const GameCore::Definition::Era * CommemorationType::GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }

// Linux XP2 RVA 0x222a990
CommemorationType::CommemorationType() = default;

// Linux XP2 RVA 0x227a220
// Linux XP2 RVA 0x227a2a0
CommemorationType::~CommemorationType() = default;

// Linux XP2 RVA 0x228b660
void CommemorationType::SetCommemorationCollection(CommemorationModifiersReferenceCollection && commemorationCollection) {
    m_CommemorationCollection = std::move(commemorationCollection);
}

// Linux XP2 RVA 0x228b9e0
void CommemorationType::SetComplimentCollection(ComplimentModifiersReferenceCollection && complimentCollection) {
    m_ComplimentCollection = std::move(complimentCollection);
}

} // namespace GameCore::Definition

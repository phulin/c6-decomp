#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/ScoringCategory.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x226dd10
void GameCore::Definition::ScoringCategory::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226dd20
void GameCore::Definition::ScoringCategory::SetMultiplier(float multiplier) {
    this->m_Multiplier = multiplier;
}

// Linux XP2 RVA 0x2302bf0
void GameCore::Definition::ScoringCategory::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2303120
uint32 GameCore::Definition::ScoringCategory::GetTypeHash() const {
    return m_CategoryTypeHash;
}

// Linux XP2 RVA 0x2320b40
int32 GameCore::Definition::ScoringCategory::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2b7c570
uint32 GameCore::Definition::ScoringCategory::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2b7c580
float GameCore::Definition::ScoringCategory::GetMultiplier() const {
    return m_Multiplier;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217160
void ScoringCategory::SetCategoryType(const char * categoryType) {
    if (categoryType) {
        m_CategoryType = categoryType;
        m_CategoryTypeHash = GameCore::Utilities::MakeHash(categoryType);
    } else {
        m_CategoryType.Empty();
        m_CategoryTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22171a0
void ScoringCategory::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x231e250
void ScoringCategory::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e280
const char * ScoringCategory::GetTypeName() const {
    return m_CategoryType.c_str();
}

// Linux XP2 RVA 0x2b7c560
const char * ScoringCategory::GetCategoryType() const { return m_CategoryType.c_str(); }

// Linux XP2 RVA 0x226dca0
ScoringCategory::ScoringCategory() = default;

// Linux XP2 RVA 0x2280230
// Linux XP2 RVA 0x2280270
ScoringCategory::~ScoringCategory() = default;

// Linux XP2 RVA 0x2b7c590
const ScoringLineItemReferenceCollection & ScoringCategory::GetScoringLineItemCollection() const {
    return m_ScoringLineItemCollection;
}

// Linux XP2 RVA 0x2320e20
void ScoringCategory::SetScoringLineItemCollection(ScoringLineItemReferenceCollection && scoringLineItemCollection) {
    m_ScoringLineItemCollection = std::move(scoringLineItemCollection);
}

} // namespace GameCore::Definition

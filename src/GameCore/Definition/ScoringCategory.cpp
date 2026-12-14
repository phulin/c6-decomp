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

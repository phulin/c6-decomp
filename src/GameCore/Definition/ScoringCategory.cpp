#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/ScoringCategory.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/ScoringCategory.cpp.h"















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





// Linux XP2 RVA 0x231e280
const char * ScoringCategory::GetTypeName() const {
    return m_CategoryType.c_str();
}









} // namespace GameCore::Definition

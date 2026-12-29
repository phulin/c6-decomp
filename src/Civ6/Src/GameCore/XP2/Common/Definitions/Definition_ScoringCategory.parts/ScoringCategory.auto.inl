#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::ScoringCategory::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::ScoringCategory::SetMultiplier(float multiplier) {
    this->m_Multiplier = multiplier;
}
inline void GameCore::Definition::ScoringCategory::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::ScoringCategory::GetTypeHash() const {
    return m_CategoryTypeHash;
}
inline int32 GameCore::Definition::ScoringCategory::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline uint32 GameCore::Definition::ScoringCategory::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline float GameCore::Definition::ScoringCategory::GetMultiplier() const {
    return m_Multiplier;
}
namespace GameCore::Definition {
inline void ScoringCategory::SetCategoryType(const char * categoryType) {
    if (categoryType) {
        m_CategoryType = categoryType;
        m_CategoryTypeHash = GameCore::Utilities::MakeHash(categoryType);
    } else {
        m_CategoryType.Empty();
        m_CategoryTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void ScoringCategory::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ScoringCategory::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * ScoringCategory::GetCategoryType() const { return m_CategoryType.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline const ScoringLineItemReferenceCollection & ScoringCategory::GetScoringLineItemCollection() const {
    return m_ScoringLineItemCollection;
}
}
namespace GameCore::Definition {
inline void ScoringCategory::SetScoringLineItemCollection(ScoringLineItemReferenceCollection && scoringLineItemCollection) {
    m_ScoringLineItemCollection = std::move(scoringLineItemCollection);
}
}

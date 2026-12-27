#pragma once
#include "GameCore/Definition/GovernorPromotionSet.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GovernorPromotionSet::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernorPromotionSet::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void GovernorPromotionSet::SetGovernorPromotion(const char * governorPromotion) {
    if (governorPromotion) {
        m_GovernorPromotion = governorPromotion;
    } else {
        m_GovernorPromotion.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorPromotionSet::SetGovernorType(const char * governorType) {
    if (governorType) {
        m_GovernorType = governorType;
    } else {
        m_GovernorType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorPromotionSet::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline GovernorPromotionSet::~GovernorPromotionSet() = default;
}

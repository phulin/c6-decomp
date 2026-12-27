#pragma once
#include "GameCore/Definition/GovernorPromotionPrereq.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GovernorPromotionPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernorPromotionPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void GovernorPromotionPrereq::SetGovernorPromotionType(const char * governorPromotionType) {
    if (governorPromotionType) {
        m_GovernorPromotionType = governorPromotionType;
    } else {
        m_GovernorPromotionType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorPromotionPrereq::SetPrereqGovernorPromotion(const char * prereqGovernorPromotion) {
    if (prereqGovernorPromotion) {
        m_PrereqGovernorPromotion = prereqGovernorPromotion;
    } else {
        m_PrereqGovernorPromotion.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorPromotionPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline GovernorPromotionPrereq::~GovernorPromotionPrereq() = default;
}

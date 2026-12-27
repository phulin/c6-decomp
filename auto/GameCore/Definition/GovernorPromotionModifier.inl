#pragma once
#include "GameCore/Definition/GovernorPromotionModifier.hpp"
#include "GameCore/Definition/GovernorPromotionModifier.inl"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GovernorPromotionModifier::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::GovernorPromotionModifier::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GovernorPromotionModifier::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void GovernorPromotionModifier::SetGovernorPromotionType(const char * governorPromotionType) {
    if (governorPromotionType) {
        m_GovernorPromotionType = governorPromotionType;
    } else {
        m_GovernorPromotionType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorPromotionModifier::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorPromotionModifier::SetGovernorPromotionReference(const GameCore::Definition::GovernorPromotion * governorPromotionReference) { m_GovernorPromotionReference = governorPromotionReference; }
}
namespace GameCore::Definition {
inline void GovernorPromotionModifier::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * GovernorPromotionModifier::GetModifierId() const { return m_ModifierId.c_str(); }
}
namespace GameCore::Definition {
inline GovernorPromotionModifier::~GovernorPromotionModifier() = default;
}

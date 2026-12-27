#pragma once
#include "GameCore/Definition/GovernorPromotionCondition.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::GovernorPromotionCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernorPromotionCondition::SetIsHiddenWithoutPrereqs(bool hiddenWithoutPrereqs) {
    this->m_HiddenWithoutPrereqs = hiddenWithoutPrereqs;
}
inline int32 GameCore::Definition::GovernorPromotionCondition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GovernorPromotionCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GovernorPromotionCondition::GetTypeHash() const {
    return m_GovernorPromotionTypeHash;
}
inline uint32 GameCore::Definition::GovernorPromotionCondition::GetGovernorPromotionTypeHash() const {
    return m_GovernorPromotionTypeHash;
}
namespace GameCore::Definition {
inline void GovernorPromotionCondition::SetEarliestGameEra(const char * earliestGameEra) {
    if (earliestGameEra) m_EarliestGameEra = earliestGameEra;
    else m_EarliestGameEra.Clear();
}
}
namespace GameCore::Definition {
inline void GovernorPromotionCondition::SetGovernorPromotionType(const char * governorPromotionType) {
    if (governorPromotionType) {
        m_GovernorPromotionType = governorPromotionType;
        m_GovernorPromotionTypeHash = GameCore::Utilities::MakeHash(governorPromotionType);
    } else {
        m_GovernorPromotionType.Empty();
        m_GovernorPromotionTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GovernorPromotionCondition::SetEarliestGameEraReference(const GameCore::Definition::Era * earliestGameEraReference) { m_EarliestGameEraReference = earliestGameEraReference; }
}
namespace GameCore::Definition {
inline void GovernorPromotionCondition::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Era * GovernorPromotionCondition::GetEarliestGameEraReference() const { return m_EarliestGameEraReference; }
}
namespace GameCore::Definition {
inline GovernorPromotionCondition::~GovernorPromotionCondition() = default;
}

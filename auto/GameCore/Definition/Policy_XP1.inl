#pragma once
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::Policy_XP1::GetTypeHash() const {
    return m_PolicyTypeHash;
}
inline void GameCore::Definition::Policy_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Policy_XP1::SetIsRequiresDarkAge(bool requiresDarkAge) {
    this->m_RequiresDarkAge = requiresDarkAge;
}
inline void GameCore::Definition::Policy_XP1::SetIsRequiresGoldenAge(bool requiresGoldenAge) {
    this->m_RequiresGoldenAge = requiresGoldenAge;
}
inline int32 GameCore::Definition::Policy_XP1::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Policy_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Era * Policy_XP1::GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Era * Policy_XP1::GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }
}
namespace GameCore::Definition {
inline void Policy_XP1::SetPolicyType(const char * policyType) {
    if (policyType) {
        m_PolicyType = policyType;
        m_PolicyTypeHash = GameCore::Utilities::MakeHash(policyType);
    } else {
        m_PolicyType.Empty();
        m_PolicyTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Policy_XP1::SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference) { m_MaximumGameEraReference = maximumGameEraReference; }
}
namespace GameCore::Definition {
inline void Policy_XP1::SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference) { m_MinimumGameEraReference = minimumGameEraReference; }
}
namespace GameCore::Definition {
inline void Policy_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Policy_XP1::GetMinimumGameEra() const { return m_MinimumGameEra.IsValid() ? m_MinimumGameEra.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Policy_XP1::GetMaximumGameEra() const { return m_MaximumGameEra.IsValid() ? m_MaximumGameEra.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline Policy_XP1::~Policy_XP1() = default;
}

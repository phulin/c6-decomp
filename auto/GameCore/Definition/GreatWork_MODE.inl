#pragma once
#include "GameCore/Definition/GreatWork_MODE.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::GreatWork_MODE::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GreatWork_MODE::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GreatWork_MODE::GetTypeHash() const {
    return m_GreatWorkTypeHash;
}
inline uint32 GameCore::Definition::GreatWork_MODE::GetRequiredGovernorHash() const {
    return m_RequiredGovernorHash;
}
namespace GameCore::Definition {
inline void GreatWork_MODE::SetGreatWorkType(const char * greatWorkType) {
    if (greatWorkType) {
        m_GreatWorkType = greatWorkType;
        m_GreatWorkTypeHash = GameCore::Utilities::MakeHash(greatWorkType);
    } else {
        m_GreatWorkType.Empty();
        m_GreatWorkTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GreatWork_MODE::SetRequiredGovernor(const char * requiredGovernor) {
    if (requiredGovernor) m_RequiredGovernor = requiredGovernor;
    else m_RequiredGovernor.Clear();
    m_RequiredGovernorHash = requiredGovernor ? GameCore::Utilities::MakeHash(requiredGovernor) : 0;
}
}
namespace GameCore::Definition {
inline void GreatWork_MODE::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline GreatWork_MODE::~GreatWork_MODE() = default;
}

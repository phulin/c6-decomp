#pragma once
#include "GameCore/Definition/Resource_Condition.hpp"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Resource_Condition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Resource_Condition::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    this->m_UnlocksFromEffect = unlocksFromEffect;
}
inline void GameCore::Definition::Resource_Condition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Resource_Condition::GetTypeHash() const {
    return m_ResourceTypeHash;
}
inline int32 GameCore::Definition::Resource_Condition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline uint32 GameCore::Definition::Resource_Condition::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}
inline bool GameCore::Definition::Resource_Condition::IsUnlocksFromEffect() const {
    return m_UnlocksFromEffect;
}
namespace GameCore::Definition {
inline void Resource_Condition::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Empty();
        m_ResourceTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Resource_Condition::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline void Resource_Condition::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }
}
namespace GameCore::Definition {
inline Resource_Condition::~Resource_Condition() = default;
}

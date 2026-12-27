#pragma once
#include "GameCore/Definition/TargetType.hpp"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::TargetType::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline uint32 GameCore::Definition::TargetType::GetTypeHash() const {
    return m_TargetTypeHash;
}
inline void GameCore::Definition::TargetType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::TargetType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const char * TargetType::GetTargetType() const {
    return m_TargetType.c_str();
}
}
namespace GameCore::Definition {
inline void TargetType::SetTargetType(const char * targetType) {
    if (targetType) {
        m_TargetType = targetType;
        m_TargetTypeHash = GameCore::Utilities::MakeHash(targetType);
    } else {
        m_TargetType.Empty();
        m_TargetTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void TargetType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * TargetType::GetTypeName() const {
    return m_TargetType.c_str();
}
}
namespace GameCore::Definition {
inline TargetType::~TargetType() = default;
}

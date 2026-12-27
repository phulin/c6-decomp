#pragma once
#include "GameCore/Definition/Type.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Type::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Type::SetHash(int32 hash) {
    this->m_Hash = hash;
}
inline void GameCore::Definition::Type::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Type::GetTypeHash() const {
    return m_TypeHash;
}
namespace GameCore::Definition {
inline void Type::SetKind(const char * kind) {
    if (kind) {
        m_Kind = kind;
    } else {
        m_Kind.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Type::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Type::~Type() = default;
}

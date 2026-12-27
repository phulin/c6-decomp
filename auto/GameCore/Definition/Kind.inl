#pragma once
#include "GameCore/Definition/Kind.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Kind::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Kind::SetHash(int32 hash) {
    this->m_Hash = hash;
}
inline void GameCore::Definition::Kind::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Kind::SetKind(const char * kind) {
    if (kind) {
        m_Kind = kind;
    } else {
        m_Kind.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Kind::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline Kind::~Kind() = default;
}

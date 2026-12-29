#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Type.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void Type::SetType(const char * type) {
    if (type) {
        m_Type = type;
        m_TypeHash = GameCore::Utilities::MakeHash(type);
    } else {
        m_Type.Empty();
        m_TypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Type::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}

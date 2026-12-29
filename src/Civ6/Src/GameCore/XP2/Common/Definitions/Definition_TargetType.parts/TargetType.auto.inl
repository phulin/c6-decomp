#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
}

#pragma once
#include "GameCore/Definition/AllowedMove.hpp"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::AllowedMove::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline uint32 GameCore::Definition::AllowedMove::GetTypeHash() const {
    return m_AllowedMoveTypeHash;
}
inline void GameCore::Definition::AllowedMove::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AllowedMove::SetIsIsHomeland(bool isHomeland) {
    this->m_IsHomeland = isHomeland;
}
inline void GameCore::Definition::AllowedMove::SetIsIsTactical(bool isTactical) {
    this->m_IsTactical = isTactical;
}
inline void GameCore::Definition::AllowedMove::SetValue(int32 value) {
    this->m_Value = value;
}
inline void GameCore::Definition::AllowedMove::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void AllowedMove::SetAllowedMoveType(const char * allowedMoveType) {
    if (allowedMoveType) {
        m_AllowedMoveType = allowedMoveType;
        m_AllowedMoveTypeHash = GameCore::Utilities::MakeHash(allowedMoveType);
    } else {
        m_AllowedMoveType.Empty();
        m_AllowedMoveTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void AllowedMove::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * AllowedMove::GetTypeName() const {
    return m_AllowedMoveType.c_str();
}
}
namespace GameCore::Definition {
inline AllowedMove::~AllowedMove() = default;
}

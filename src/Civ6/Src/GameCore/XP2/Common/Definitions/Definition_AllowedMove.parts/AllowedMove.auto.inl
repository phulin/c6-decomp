#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
}

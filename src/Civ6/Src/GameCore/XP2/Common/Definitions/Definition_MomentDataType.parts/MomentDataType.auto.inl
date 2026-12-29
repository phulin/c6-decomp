#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentDataType.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::MomentDataType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::MomentDataType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::MomentDataType::GetTypeHash() const {
    return m_MomentDataTypeHash;
}
namespace GameCore::Definition {
inline void MomentDataType::SetMomentDataType(const char * momentDataType) {
    if (momentDataType) {
        m_MomentDataType = momentDataType;
        m_MomentDataTypeHash = GameCore::Utilities::MakeHash(momentDataType);
    } else {
        m_MomentDataType.Empty();
        m_MomentDataTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void MomentDataType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void MomentDataType::SetName(const GameCore::Optional<int> & name) {
    m_Name = name;
}
}

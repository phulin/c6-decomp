#pragma once
#include "GameCore/Definition/MomentDataType.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
inline MomentDataType::~MomentDataType() = default;
}
namespace GameCore::Definition {
inline void MomentDataType::SetName(const GameCore::Optional<int> & name) {
    m_Name = name;
}
}

#pragma once
#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Definition/AiOperationType.inl"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::AiOperationType::GetTypeHash() const {
    return m_OperationTypeHash;
}
inline uint32 GameCore::Definition::AiOperationType::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::AiOperationType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AiOperationType::SetValue(int32 value) {
    this->m_Value = value;
}
inline void GameCore::Definition::AiOperationType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void AiOperationType::SetOperationType(const char * operationType) {
    if (operationType) {
        m_OperationType = operationType;
        m_OperationTypeHash = GameCore::Utilities::MakeHash(operationType);
    } else {
        m_OperationType.Empty();
        m_OperationTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void AiOperationType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline AiOperationType::~AiOperationType() = default;
}

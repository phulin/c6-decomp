#include "String/BasicT.inl"
#include "GameCore/Definition/AiOperationType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x206ddd0
int32 GameCore::Definition::AiOperationType::GetValue() const {
    return m_Value;
}

// Linux XP2 RVA 0x20801f0
uint32 GameCore::Definition::AiOperationType::GetTypeHash() const {
    return m_OperationTypeHash;
}

// Linux XP2 RVA 0x21143a0
uint32 GameCore::Definition::AiOperationType::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x21143b0
int32 GameCore::Definition::AiOperationType::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22217f0
void GameCore::Definition::AiOperationType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2221800
void GameCore::Definition::AiOperationType::SetValue(int32 value) {
    this->m_Value = value;
}

// Linux XP2 RVA 0x22a9280
void GameCore::Definition::AiOperationType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8bf0
void AiOperationType::SetOperationType(const char * operationType) {
    if (operationType) {
        m_OperationType = operationType;
        m_OperationTypeHash = GameCore::Utilities::MakeHash(operationType);
    } else {
        m_OperationType.Empty();
        m_OperationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231aaf0
void AiOperationType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ab20
const char * AiOperationType::GetTypeName() const {
    return m_OperationType.c_str();
}

// Linux XP2 RVA 0x22217b0
AiOperationType::AiOperationType() = default;

// Linux XP2 RVA 0x22784c0
// Linux XP2 RVA 0x22784f0
AiOperationType::~AiOperationType() = default;

} // namespace GameCore::Definition

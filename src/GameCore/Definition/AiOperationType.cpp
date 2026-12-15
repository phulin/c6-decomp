#include "GameCore/Definition/AiOperationType.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8bf0
void AiOperationType::SetOperationType(const char* operationType) {
    m_OperationType = operationType ? operationType : "";
    m_OperationTypeHash = operationType ? GameCore::Utilities::MakeHash(operationType) : 0;
}

// Linux XP2 RVA 0x22217b0
AiOperationType::AiOperationType() = default;

// Linux XP2 RVA 0x22784c0
// Linux XP2 RVA 0x22784f0
AiOperationType::~AiOperationType() = default;

// Linux XP2 RVA 0x231aaf0
void AiOperationType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ab20
const char* AiOperationType::GetTypeName() const {
    return m_OperationType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x21143b0
    [[nodiscard]] std::int32_t AiOperationType::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22217f0
    void AiOperationType::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22a9280
    void AiOperationType::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x206ddd0
    [[nodiscard]] std::int32_t AiOperationType::GetValue() const { return m_Value; }

    // Linux XP2 RVA 0x2221800
    void AiOperationType::SetValue(std::int32_t value) { m_Value = value; }

    // Linux XP2 RVA 0x21143a0
    [[nodiscard]] std::uint32_t AiOperationType::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x20801f0
    [[nodiscard]] std::uint32_t AiOperationType::GetTypeHash() const { return m_OperationTypeHash; }

}

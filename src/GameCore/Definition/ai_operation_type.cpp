#include "GameCore/Definition/ai_operation_type.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8bf0
void AiOperationType::SetOperationType(const char* operationType) {
    m_OperationType = operationType ? operationType : "";
    m_OperationTypeHash = operationType ? c6::initialization::MakeHash(operationType) : 0;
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

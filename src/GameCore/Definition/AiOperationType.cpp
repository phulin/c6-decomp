#include "String/BasicT.inl"
#include "GameCore/Definition/AiOperationType.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/AiOperationType.cpp.h"





// Linux XP2 RVA 0x21143b0
int32 GameCore::Definition::AiOperationType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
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



// Linux XP2 RVA 0x231ab20
const char * AiOperationType::GetTypeName() const {
    return m_OperationType.c_str();
}



} // namespace GameCore::Definition

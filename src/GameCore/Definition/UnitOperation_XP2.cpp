#include "String/BasicT.inl"
#include "GameCore/Definition/UnitOperation_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitOperation_XP2.cpp.h"















namespace GameCore::Definition {

// Linux XP2 RVA 0x221d820
void UnitOperation_XP2::SetOperationType(const char * operationType) {
    if (operationType) {
        m_OperationType = operationType;
        m_OperationTypeHash = GameCore::Utilities::MakeHash(operationType);
    } else {
        m_OperationType.Empty();
        m_OperationTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231f090
const char * UnitOperation_XP2::GetTypeName() const {
    return m_OperationType.c_str();
}



} // namespace GameCore::Definition

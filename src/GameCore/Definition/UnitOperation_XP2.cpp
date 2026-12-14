#include "GameCore/Definition/UnitOperation_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221d820
void UnitOperation_XP2::SetOperationType(const char* operationType) {
    m_OperationType = operationType ? operationType : "";
    m_OperationTypeHash = operationType ? GameCore::Utilities::MakeHash(operationType) : 0;
}

// Linux XP2 RVA 0x2276150
UnitOperation_XP2::UnitOperation_XP2() = default;

// Linux XP2 RVA 0x2281790
// Linux XP2 RVA 0x22817c0
UnitOperation_XP2::~UnitOperation_XP2() = default;

// Linux XP2 RVA 0x231f060
void UnitOperation_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f090
const char* UnitOperation_XP2::GetTypeName() const {
    return m_OperationType.c_str();
}

} // namespace GameCore::Definition

#include "String/BasicT.inl"
#include "GameCore/Definition/UnitOperation_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2276190
void GameCore::Definition::UnitOperation_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22761a0
void GameCore::Definition::UnitOperation_XP2::SetCO2Production(int32 cO2Production) {
    this->m_CO2Production = cO2Production;
}

// Linux XP2 RVA 0x22761b0
void GameCore::Definition::UnitOperation_XP2::SetIsIsDisabled(bool isDisabled) {
    this->m_IsDisabled = isDisabled;
}

// Linux XP2 RVA 0x23146e0
void GameCore::Definition::UnitOperation_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2314c10
uint32 GameCore::Definition::UnitOperation_XP2::GetTypeHash() const {
    return m_OperationTypeHash;
}

// Linux XP2 RVA 0x2c2c240
uint32 GameCore::Definition::UnitOperation_XP2::GetOperationTypeHash() const {
    return m_OperationTypeHash;
}

// Linux XP2 RVA 0x2c2c270
bool GameCore::Definition::UnitOperation_XP2::IsIsDisabled() const {
    return m_IsDisabled;
}

// Linux XP2 RVA 0x2d99a30
int32 GameCore::Definition::UnitOperation_XP2::GetCO2Production() const {
    return m_CO2Production;
}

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

// Linux XP2 RVA 0x231f060
void UnitOperation_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f090
const char * UnitOperation_XP2::GetTypeName() const {
    return m_OperationType.c_str();
}

// Linux XP2 RVA 0x2276150
UnitOperation_XP2::UnitOperation_XP2() = default;

// Linux XP2 RVA 0x2281790
// Linux XP2 RVA 0x22817c0
UnitOperation_XP2::~UnitOperation_XP2() = default;

} // namespace GameCore::Definition

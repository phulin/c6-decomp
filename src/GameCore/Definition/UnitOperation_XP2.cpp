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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2276190
    void UnitOperation_XP2::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x23146e0
    void UnitOperation_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2314c10
    [[nodiscard]] std::uint32_t UnitOperation_XP2::GetTypeHash() const { return m_OperationTypeHash; }

    // Linux XP2 RVA 0x2d99a30
    [[nodiscard]] std::int32_t UnitOperation_XP2::GetCO2Production() const { return m_CO2Production; }

    // Linux XP2 RVA 0x22761a0
    void UnitOperation_XP2::SetCO2Production(std::int32_t cO2Production) { m_CO2Production = cO2Production; }

    // Linux XP2 RVA 0x22761b0
    void UnitOperation_XP2::SetIsIsDisabled(bool isDisabled) { m_IsDisabled = isDisabled; }

    // Linux XP2 RVA 0x2c2c270
    [[nodiscard]] bool UnitOperation_XP2::IsIsDisabled() const { return m_IsDisabled; }

    // Linux XP2 RVA 0x2c2c240
    [[nodiscard]] std::uint32_t UnitOperation_XP2::GetOperationTypeHash() const { return m_OperationTypeHash; }

}

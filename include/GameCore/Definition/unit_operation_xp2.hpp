#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class UnitOperation_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_OperationTypeHash{};
    std::int32_t m_CO2Production{};
    std::string m_OperationType{};
    bool m_IsDisabled{};

    // Linux XP2 RVA 0x2276190
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x23146e0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2314c10
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_OperationTypeHash; }
    // Linux XP2 RVA 0x2d99a30
    [[nodiscard]] std::int32_t GetCO2Production() const { return m_CO2Production; }
    // Linux XP2 RVA 0x22761a0
    void SetCO2Production(std::int32_t cO2Production) { m_CO2Production = cO2Production; }
    // Linux XP2 RVA 0x22761b0
    void SetIsIsDisabled(bool isDisabled) { m_IsDisabled = isDisabled; }

    // Linux XP2 RVA 0x2c2c270
    [[nodiscard]] bool IsIsDisabled() const { return m_IsDisabled; }

    // Linux XP2 RVA 0x2c2c240
    [[nodiscard]] std::uint32_t GetOperationTypeHash() const { return m_OperationTypeHash; }

    void SetOperationType(const char * operationType);
    UnitOperation_XP2();
    ~UnitOperation_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

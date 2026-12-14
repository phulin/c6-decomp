#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitOperation_XP2 : public IProperties {
public:
    bool m_IsDisabled{};

    // Linux XP2 RVA 0x2c2c270
    [[nodiscard]] bool IsIsDisabled() const { return m_IsDisabled; }

    std::uint32_t m_OperationTypeHash{};

    // Linux XP2 RVA 0x2c2c240
    [[nodiscard]] std::uint32_t GetOperationTypeHash() const { return m_OperationTypeHash; }

public:
    // XP2 declaration 0x221d820
    void SetOperationType(const char * operationType);
    // XP2 declaration 0x2276150
    static void Construct();
    // XP2 declaration 0x2276190
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22761a0
    void SetCO2Production(int32_t cO2Production);
    // XP2 declaration 0x22761b0
    void SetIsIsDisabled(bool isDisabled);
    // XP2 declaration 0x2281790
    // XP2 declaration 0x22817c0
    void Destruct();
    // XP2 declaration 0x23146e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x2314c10
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231f060
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231f090
    const char * GetTypeName() const;
    // XP2 declaration 0x2d99a30
    int32_t GetCO2Production() const;
};
}

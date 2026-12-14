#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class UnitOperation_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221d820
    void SetOperationType(const char * operationType);
    // XP2 declaration 0x2276150
    UnitOperation_XP2();
    // XP2 declaration 0x2276190
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22761a0
    void SetCO2Production(int32_t cO2Production);
    // XP2 declaration 0x22761b0
    void SetIsIsDisabled(bool isDisabled);
    // XP2 declaration 0x2281790
    // XP2 declaration 0x22817c0
    virtual ~UnitOperation_XP2();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_OperationTypeHash;  // 0x18
    int32_t m_CO2Production;  // 0x1c
    String::Basic m_OperationType;  // 0x20
    bool m_IsDisabled;  // 0x28
};

} // namespace xp2::GameCore::Definition

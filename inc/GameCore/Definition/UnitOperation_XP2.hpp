#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class UnitOperation_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_OperationTypeHash;
    int32 m_CO2Production;
    ::String::Basic m_OperationType;
    bool m_IsDisabled : 1;
public:
    // XP2 declaration 0x2276150
    UnitOperation_XP2() = default;
    // XP2 declaration 0x2281790
    // XP2 declaration 0x22817c0
    virtual ~UnitOperation_XP2();
    UnitOperation_XP2(const GameCore::Definition::UnitOperation_XP2 &);
    UnitOperation_XP2(GameCore::Definition::UnitOperation_XP2 &&);
    GameCore::Definition::UnitOperation_XP2 & operator=(const GameCore::Definition::UnitOperation_XP2 &);
    GameCore::Definition::UnitOperation_XP2 & operator=(GameCore::Definition::UnitOperation_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2276190
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23146e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2314c10
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231f090
    const char * GetTypeName() const;
    // XP2 declaration 0x2d99a30
    int32 GetCO2Production() const;
    // XP2 declaration 0x22761a0
    void SetCO2Production(int32 cO2Production);
    // XP2 declaration 0x2c2c270
    bool IsIsDisabled() const;
    // XP2 declaration 0x22761b0
    void SetIsIsDisabled(bool isDisabled);
    const char * GetOperationType() const;
    // XP2 declaration 0x2c2c240
    uint32 GetOperationTypeHash() const;
    // XP2 declaration 0x221d820
    void SetOperationType(const char * operationType);
    // XP2 declaration 0x231f060
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

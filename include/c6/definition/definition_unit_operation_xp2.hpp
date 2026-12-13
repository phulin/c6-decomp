#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class UnitOperation_XP2 : public IProperties {
public:
    bool m_IsDisabled{};

    // Linux XP2 RVA 0x2c2c270
    [[nodiscard]] bool IsIsDisabled() const { return m_IsDisabled; }

    std::uint32_t m_OperationTypeHash{};

    // Linux XP2 RVA 0x2c2c240
    [[nodiscard]] std::uint32_t GetOperationTypeHash() const { return m_OperationTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::UnitOperation_XP2
    // XP2 declaration 0x2276150
    UnitOperation_XP2();
    // XP2 declaration 0x2281790
    // XP2 declaration 0x22817c0
    virtual ~UnitOperation_XP2();  // virtual slot 0
    // No separate body
    UnitOperation_XP2(const GameCore::Definition::UnitOperation_XP2 &);
    // No separate body
    UnitOperation_XP2(GameCore::Definition::UnitOperation_XP2 &&);
    // No separate body
    GameCore::Definition::UnitOperation_XP2 & operator=(const GameCore::Definition::UnitOperation_XP2 &);
    // No separate body
    GameCore::Definition::UnitOperation_XP2 & operator=(GameCore::Definition::UnitOperation_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2276190
    void SetDatabaseRowId(int32 rowId);
    // No separate body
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
    // XP2 declaration 0x22761b0
    void SetIsIsDisabled(bool isDisabled);
    // No separate body
    const char * GetOperationType() const;
    // XP2 declaration 0x221d820
    void SetOperationType(const char * operationType);
    // XP2 declaration 0x231f060
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_CO2Production;  // offset 0x1c
    String::Basic m_OperationType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::UnitOperation_XP2CollectionBuilder
namespace GameCore::Definition {
class UnitOperation_XP2CollectionBuilder {
public:
    // XP2 declaration 0x221d860
    static GameCore::Definition::UnitOperation_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221d920
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221d930
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

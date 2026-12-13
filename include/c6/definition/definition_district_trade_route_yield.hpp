#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::District_TradeRouteYield
namespace GameCore::Definition {
class District_TradeRouteYield : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2230b90
    District_TradeRouteYield();
    // XP2 declaration 0x227b280
    // XP2 declaration 0x227b2b0
    virtual ~District_TradeRouteYield();  // virtual slot 0
    // No separate body
    District_TradeRouteYield(const GameCore::Definition::District_TradeRouteYield &);
    // No separate body
    District_TradeRouteYield(GameCore::Definition::District_TradeRouteYield &&);
    // No separate body
    GameCore::Definition::District_TradeRouteYield & operator=(const GameCore::Definition::District_TradeRouteYield &);
    // No separate body
    GameCore::Definition::District_TradeRouteYield & operator=(GameCore::Definition::District_TradeRouteYield &&);
    // XP2 declaration 0x228f650
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2230bf0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c4250
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f5a70
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2c0d6f0  stock definition
    float GetYieldChangeAsDomesticDestination() const;
    // XP2 declaration 0x2230c00
    void SetYieldChangeAsDomesticDestination(float yieldChangeAsDomesticDestination);
    // XP2 declaration 0x2c0d700  stock definition
    float GetYieldChangeAsInternationalDestination() const;
    // XP2 declaration 0x2230c10
    void SetYieldChangeAsInternationalDestination(float yieldChangeAsInternationalDestination);
    // XP2 declaration 0x2c0d6e0  stock definition
    float GetYieldChangeAsOrigin() const;
    // XP2 declaration 0x2230c20
    void SetYieldChangeAsOrigin(float yieldChangeAsOrigin);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x21f5a90
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2c0d6d0  stock definition
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x228fc70
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x2c0d6c0  stock definition
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x228fca0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231bad0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    float m_YieldChangeAsDomesticDestination;  // offset 0x18
    float m_YieldChangeAsInternationalDestination;  // offset 0x1c
    float m_YieldChangeAsOrigin;  // offset 0x20
    String::Basic m_DistrictType;  // offset 0x28
    String::Basic m_YieldType;  // offset 0x30
    const GameCore::Definition::District * m_DistrictReference;  // offset 0x38
    const GameCore::Definition::Yield * m_YieldReference;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_TradeRouteYieldCollectionBuilder
namespace GameCore::Definition {
class District_TradeRouteYieldCollectionBuilder {
public:
    // XP2 declaration 0x21f5ab0
    static GameCore::Definition::District_TradeRouteYield * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5ba0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5bb0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_TradeRouteYieldDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class District_TradeRouteYieldDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_TradeRouteYieldDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fc30
    static const char * GetPropertySql();
    // XP2 declaration 0x228fc60
    static void AssignProperty(GameCore::Definition::District_TradeRouteYield * district_TradeRouteYield, const GameCore::Definition::District * districtReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::District_TradeRouteYieldYieldReferencePropertyBuilder
namespace GameCore::Definition {
class District_TradeRouteYieldYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_TradeRouteYieldYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fc80
    static const char * GetPropertySql();
    // XP2 declaration 0x228fc90
    static void AssignProperty(GameCore::Definition::District_TradeRouteYield * district_TradeRouteYield, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold

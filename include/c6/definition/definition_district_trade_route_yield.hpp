#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class District_TradeRouteYield : public IProperties {
public:
    float m_YieldChangeAsDomesticDestination{};
    float m_YieldChangeAsInternationalDestination{};
    float m_YieldChangeAsOrigin{};
    const District* m_DistrictReference{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2c0d6d0
    [[nodiscard]] const District* GetDistrictReference() const { return m_DistrictReference; }
    // Linux XP2 RVA 0x2c0d6f0
    [[nodiscard]] float GetYieldChangeAsDomesticDestination() const { return m_YieldChangeAsDomesticDestination; }
    // Linux XP2 RVA 0x2c0d700
    [[nodiscard]] float GetYieldChangeAsInternationalDestination() const { return m_YieldChangeAsInternationalDestination; }
    // Linux XP2 RVA 0x2c0d6e0
    [[nodiscard]] float GetYieldChangeAsOrigin() const { return m_YieldChangeAsOrigin; }
    // Linux XP2 RVA 0x2c0d6c0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::District_TradeRouteYield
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
    // XP2 declaration 0x2230c00
    void SetYieldChangeAsDomesticDestination(float yieldChangeAsDomesticDestination);
    // XP2 declaration 0x2230c10
    void SetYieldChangeAsInternationalDestination(float yieldChangeAsInternationalDestination);
    // XP2 declaration 0x2230c20
    void SetYieldChangeAsOrigin(float yieldChangeAsOrigin);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x21f5a90
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x228fc70
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x228fca0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231bad0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_DistrictType;  // offset 0x28
    String::Basic m_YieldType;  // offset 0x30
#endif // XP2 scaffold
};
}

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

#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_TradeRouteYield
namespace GameCore::Definition {
class Resource_TradeRouteYield : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226cda0
    Resource_TradeRouteYield();
    // XP2 declaration 0x227fee0
    // XP2 declaration 0x227ff10
    virtual ~Resource_TradeRouteYield();  // virtual slot 0
    // No separate body
    Resource_TradeRouteYield(const GameCore::Definition::Resource_TradeRouteYield &);
    // No separate body
    Resource_TradeRouteYield(GameCore::Definition::Resource_TradeRouteYield &&);
    // No separate body
    GameCore::Definition::Resource_TradeRouteYield & operator=(const GameCore::Definition::Resource_TradeRouteYield &);
    // No separate body
    GameCore::Definition::Resource_TradeRouteYield & operator=(GameCore::Definition::Resource_TradeRouteYield &&);
    // XP2 declaration 0x231fde0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226ce00
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ff0f0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetResourceType() const;
    // XP2 declaration 0x2216500
    void SetResourceType(const char * resourceType);
    // No separate body
    int32 GetYieldChange() const;
    // XP2 declaration 0x226ce10
    void SetYieldChange(int32 yieldChange);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x2216520
    void SetYieldType(const char * yieldType);
    // No separate body
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x23205a0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231df50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_YieldChange;  // offset 0x18
    String::Basic m_ResourceType;  // offset 0x20
    String::Basic m_YieldType;  // offset 0x28
    const GameCore::Definition::Yield * m_YieldReference;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_TradeRouteYieldCollectionBuilder
namespace GameCore::Definition {
class Resource_TradeRouteYieldCollectionBuilder {
public:
    // XP2 declaration 0x2216540
    static GameCore::Definition::Resource_TradeRouteYield * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216600
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216610
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_TradeRouteYieldYieldReferencePropertyBuilder
namespace GameCore::Definition {
class Resource_TradeRouteYieldYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_TradeRouteYieldYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320580
    static const char * GetPropertySql();
    // XP2 declaration 0x2320590
    static void AssignProperty(GameCore::Definition::Resource_TradeRouteYield * resource_TradeRouteYield, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold

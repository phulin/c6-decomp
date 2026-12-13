#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::TradeManager
namespace GameCore::Exports {
class TradeManager : public GameCore::Interfaces::ITradeManager1 {
public:
    // XP2 declaration 0x2c92e70
    TradeManager(GameCore::Trade::Manager * pkTradeManager);
    // XP2 declaration 0x2c92ea0
    ~TradeManager();
    // XP2 declaration 0x2c92eb0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c92f20
    virtual bool CanStartRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID) const;  // virtual slot 2
    // XP2 declaration 0x2c92fa0
    virtual bool CanStartRouteWithResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::ResourceTypes resourceType) const;  // virtual slot 3
    // XP2 declaration 0x2c93020
    virtual GameCore::FixedPoint CalculateOriginYieldFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const;  // virtual slot 4
    // XP2 declaration 0x2c930b0
    virtual GameCore::FixedPoint CalculateDestinationYieldFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const;  // virtual slot 5
    // XP2 declaration 0x2c93140
    virtual GameCore::FixedPoint CalculateOriginYieldFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const;  // virtual slot 6
    // XP2 declaration 0x2c931d0
    virtual GameCore::FixedPoint CalculateDestinationYieldFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const;  // virtual slot 7
    // XP2 declaration 0x2c93260
    virtual GameCore::FixedPoint CalculateOriginYieldFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const;  // virtual slot 8
    // XP2 declaration 0x2c932f0
    virtual GameCore::FixedPoint CalculateDestinationYieldFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const;  // virtual slot 9
    // XP2 declaration 0x2c93380
    virtual GameCore::FixedPoint CalculateOriginYieldFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const;  // virtual slot 10
    // XP2 declaration 0x2c93420
    virtual GameCore::FixedPoint CalculateDestinationYieldFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const;  // virtual slot 11
    // XP2 declaration 0x2c934c0
    virtual GameCore::FixedPoint CalculateYieldFromOutgoingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const;  // virtual slot 12
    // XP2 declaration 0x2c93520
    virtual GameCore::FixedPoint CalculateYieldFromIncomingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const;  // virtual slot 13
    // XP2 declaration 0x2c93580
    virtual bool HasActiveRoute(GameCore::PlotCoord plotLocation) const;  // virtual slot 14
    // XP2 declaration 0x2c935b0
    virtual uint64 GetPlotRouteConnectivity(GameCore::PlotCoord plotLocation) const;  // virtual slot 15
    // XP2 declaration 0x2c935e0
    virtual void FillCache(GameCore::TradeManager::Reflection::Constants1 * pkData) const;  // virtual slot 16
    // XP2 declaration 0x2c935f0
    virtual void FillCache(GameCore::TradeManager::Reflection::Variants1 * pkData, bool bOnlyChanged) const;  // virtual slot 17
protected:
    GameCore::Trade::Manager * m_pkTradeManager;  // offset 0x8
    // XP2 declaration 0x2c92f10
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x10
protected:
    // XP2 declaration 0x2c93640
    unsigned int IncrementReference();
    // XP2 declaration 0x2c93650
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c92e50
    static void operator delete(void * p);
    // XP2 declaration 0x2c92e60
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold

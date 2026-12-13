#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::ITradeManager1
namespace GameCore::Interfaces {
class ITradeManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c93600
    ITradeManager1();
    // XP2 declaration 0x2c93620
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool CanStartRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int) const = 0;  // virtual slot 2
    // No separate body
    virtual bool CanStartRouteWithResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes) const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::FixedPoint CalculateOriginYieldFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const = 0;  // virtual slot 4
    // No separate body
    virtual GameCore::FixedPoint CalculateDestinationYieldFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const = 0;  // virtual slot 5
    // No separate body
    virtual GameCore::FixedPoint CalculateOriginYieldFromAttachingResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const = 0;  // virtual slot 6
    // No separate body
    virtual GameCore::FixedPoint CalculateDestinationYieldFromAttachingResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const = 0;  // virtual slot 7
    // No separate body
    virtual GameCore::FixedPoint CalculateOriginYieldFromPath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const = 0;  // virtual slot 8
    // No separate body
    virtual GameCore::FixedPoint CalculateDestinationYieldFromPath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const = 0;  // virtual slot 9
    // No separate body
    virtual GameCore::FixedPoint CalculateOriginYieldFromModifiers(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const = 0;  // virtual slot 10
    // No separate body
    virtual GameCore::FixedPoint CalculateDestinationYieldFromModifiers(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const = 0;  // virtual slot 11
    // No separate body
    virtual GameCore::FixedPoint CalculateYieldFromOutgoingRoutes(GameCore::PlayerTypes, int, GameCore::YieldTypes) const = 0;  // virtual slot 12
    // No separate body
    virtual GameCore::FixedPoint CalculateYieldFromIncomingRoutes(GameCore::PlayerTypes, int, GameCore::YieldTypes) const = 0;  // virtual slot 13
    // No separate body
    virtual bool HasActiveRoute(GameCore::PlotCoord) const = 0;  // virtual slot 14
    // No separate body
    virtual uint64 GetPlotRouteConnectivity(GameCore::PlotCoord) const = 0;  // virtual slot 15
    // No separate body
    virtual void FillCache(GameCore::TradeManager::Reflection::Constants1 *) const = 0;  // virtual slot 16
    // No separate body
    virtual void FillCache(GameCore::TradeManager::Reflection::Variants1 *, bool) const = 0;  // virtual slot 17
};
}
#endif // XP2 scaffold

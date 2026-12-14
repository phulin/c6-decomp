#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::TradeManager::Reflection {
struct Constants1;
struct Variants1;
}

namespace GameCore::Interfaces {

class ITradeManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    ITradeManager1();
    static ::Types::GUID GetInterfaceId();

    virtual bool CanStartRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID) const = 0;
    virtual bool CanStartRouteWithResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::ResourceTypes resourceType) const = 0;
    virtual GameCore::FixedPoint CalculateOriginYieldFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const = 0;
    virtual GameCore::FixedPoint CalculateDestinationYieldFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const = 0;
    virtual GameCore::FixedPoint CalculateOriginYieldFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const = 0;
    virtual GameCore::FixedPoint CalculateDestinationYieldFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const = 0;
    virtual GameCore::FixedPoint CalculateOriginYieldFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const = 0;
    virtual GameCore::FixedPoint CalculateDestinationYieldFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const = 0;
    virtual GameCore::FixedPoint CalculateOriginYieldFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const = 0;
    virtual GameCore::FixedPoint CalculateDestinationYieldFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const = 0;
    virtual GameCore::FixedPoint CalculateYieldFromOutgoingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const = 0;
    virtual GameCore::FixedPoint CalculateYieldFromIncomingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const = 0;
    virtual bool HasActiveRoute(GameCore::PlotCoord plotLocation) const = 0;
    virtual uint64_t GetPlotRouteConnectivity(GameCore::PlotCoord plotLocation) const = 0;
    virtual void FillCache(GameCore::TradeManager::Reflection::Constants1 * pkData) const = 0;
    virtual void FillCache(GameCore::TradeManager::Reflection::Variants1 * pkData, bool bOnlyChanged) const = 0;
};

} // namespace GameCore::Interfaces

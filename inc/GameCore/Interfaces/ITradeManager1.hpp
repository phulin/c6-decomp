#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::TradeManager::Reflection { struct Constants1; }
namespace GameCore::TradeManager::Reflection { struct Variants1; }

#include "GameCore/FixedPoint.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Types/GUID.hpp"
#include "uint64.hpp"

namespace GameCore::Interfaces {

class ITradeManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c93620
    static ::Types::GUID GetInterfaceId();
    virtual bool CanStartRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int) const = 0;
    virtual bool CanStartRouteWithResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes) const = 0;
    virtual GameCore::FixedPoint CalculateOriginYieldFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const = 0;
    virtual GameCore::FixedPoint CalculateDestinationYieldFromPotentialRoute(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const = 0;
    virtual GameCore::FixedPoint CalculateOriginYieldFromAttachingResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const = 0;
    virtual GameCore::FixedPoint CalculateDestinationYieldFromAttachingResource(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const = 0;
    virtual GameCore::FixedPoint CalculateOriginYieldFromPath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const = 0;
    virtual GameCore::FixedPoint CalculateDestinationYieldFromPath(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const = 0;
    virtual GameCore::FixedPoint CalculateOriginYieldFromModifiers(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const = 0;
    virtual GameCore::FixedPoint CalculateDestinationYieldFromModifiers(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const = 0;
    virtual GameCore::FixedPoint CalculateYieldFromOutgoingRoutes(GameCore::PlayerTypes, int, GameCore::YieldTypes) const = 0;
    virtual GameCore::FixedPoint CalculateYieldFromIncomingRoutes(GameCore::PlayerTypes, int, GameCore::YieldTypes) const = 0;
    virtual bool HasActiveRoute(GameCore::PlotCoord) const = 0;
    virtual uint64 GetPlotRouteConnectivity(GameCore::PlotCoord) const = 0;
    virtual void FillCache(GameCore::TradeManager::Reflection::Constants1 *) const = 0;
    virtual void FillCache(GameCore::TradeManager::Reflection::Variants1 *, bool) const = 0;
};

} // namespace GameCore::Interfaces

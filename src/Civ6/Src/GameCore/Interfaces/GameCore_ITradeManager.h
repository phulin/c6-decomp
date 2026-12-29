#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::TradeManager::Reflection { struct Constants1; }
namespace GameCore::TradeManager::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

#include "Civ6/Src/GameCore/Interfaces/GameCore_TradeManager_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID ITradeManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0x2fc63efd, 0xa7ea, 0x41c5,
            {0xa6, 0xd8, 0xeb, 0xfa, 0x33, 0x3e, 0x65, 0xde}};
    return id;
}
}

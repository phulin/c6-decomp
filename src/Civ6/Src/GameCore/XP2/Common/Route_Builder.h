#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Map::Route { class Connections; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Map::Route {

class Builder {
    using RouteConnectivity = GameCore::Map::Route::Connections;
public:
    // XP2 declaration 0x2bcd420
    void SetRouteType(int iX, int iY, GameCore::RouteTypes eNewValue, GameCore::PlayerTypes eResponsiblePlayer);
    // XP2 declaration 0x2bcd5c0
    void SetRouteType(const GameCore::PlotCoord & kLocation, GameCore::RouteTypes eNewValue, GameCore::PlayerTypes eResponsiblePlayer);
    // XP2 declaration 0x2bcd460
    void SetRouteType(GameCore::Map::Plot::Instance * pkPlot, GameCore::RouteTypes eNewValue, GameCore::PlayerTypes eResponsiblePlayer);
    // XP2 declaration 0x2bcd8d0
    void SetRoutePillaged(int iX, int iY, bool bPillaged);
    // XP2 declaration 0x2bcd910
    void SetRoutePillaged(const GameCore::PlotCoord & kLocation, bool bPillaged);
    // XP2 declaration 0x2bcd600
    void SetRoutePillaged(GameCore::Map::Plot::Instance * pkPlot, bool bPillaged);
    // XP2 declaration 0x2bcdb40
    bool CanHaveRoute(const GameCore::PlotCoord & kLocation, GameCore::RouteTypes eRoute) const;
    // XP2 declaration 0x2bcdb70
    bool CanHaveRoute(const GameCore::Map::Plot::Instance * pkPlot, GameCore::RouteTypes eRoute) const;
    // XP2 declaration 0x2bcdc10
    GameCore::RouteTypes GetBestRouteToBuild(const GameCore::PlotCoord & kLocation, GameCore::PlayerTypes ePlayer, GameCore::UnitTypes eBuildUnit) const;
    // XP2 declaration 0x2bcdc40
    GameCore::RouteTypes GetBestRouteToBuild(const GameCore::Map::Plot::Instance * pkPlot, GameCore::PlayerTypes ePlayer, GameCore::UnitTypes eBuildUnit) const;
    // XP2 declaration 0x2bcdf00
    GameCore::RouteTypes GetBestRoutePossibleInGame() const;
    // XP2 declaration 0x2bcdf80
    void PlaceRouteForPlayer(GameCore::City::Instance * pkFromCity, GameCore::City::Instance * pkToCity, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2bce120
    void UpgradePlayerRoutes(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2bcd940
    GameCore::Map::Route::Builder::RouteConnectivity CalculateRouteConnectivity(const GameCore::Map::Plot::Instance * pkPlot, const uint32 NeighborsToUpdate);
    // XP2 declaration 0x2bce230
    bool RestoreVisualState();
    // XP2 declaration 0x2bcd6c0
    bool RestoreVisualState(const GameCore::Map::Plot::Instance * pkPlot, const bool bFull);
    // XP2 declaration 0x2bce340
    bool RestoreVisibility();
    // XP2 declaration 0x2bce280
    bool RestoreVisibility(const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2bce390
    bool SwapVisibility(GameCore::PlayerTypes ePrevPlayer);
    // XP2 declaration 0x2bce500
    bool HasTwoCitiesConnectedByRoute(const GameCore::PlotCoord kLocation, const GameCore::RouteTypes eNeededRouteType, const GameCore::PlayerTypes eCitiesOwner, eastl::pair<GameCore::PlotCoord, GameCore::PlotCoord> & foundCities) const;
private:
    // XP2 declaration 0x2bce5f0
    bool FindTwoCitiesConnectedByRoute(const GameCore::PlotCoord kLocation, const GameCore::RouteTypes eNeededRouteType, const GameCore::PlayerTypes eCitiesOwner, eastl::pair<GameCore::PlotCoord, GameCore::PlotCoord> & foundCities, eastl::hash_set<int, eastl::hash<int>, eastl::equal_to<int>, eastl::allocator, false> & visited, const GameCore::Map::Instance * pkMap) const;
};

} // namespace GameCore::Map::Route

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
namespace GameCore::Map::Route {
inline bool Builder::RestoreVisibility(const GameCore::Map::Plot::Instance* pkPlot) {
    const GameCore::RouteTypes eRoute = pkPlot->GetRouteType();
    if (eRoute == static_cast<GameCore::RouteTypes>(-1)) return true;

    auto& kVisManager = Context::Globals::EditMap()->GetPlayerVisibility();
    if (kVisManager.AreVisibilityUpdateMessagesDisabled()) return true;
    const GameCore::PlayerTypes ePlayer = Context::Globals::GetLocalObserver();
    if (kVisManager.GetRevealedRouteType(ePlayer, pkPlot->GetIndex()) != eRoute)
        return true;

    GameCore::Reporting::Event::Type event(0x33d8725a);
    const GameCore::PlotCoord location = pkPlot->GetLocation();
    const GameCore::PlayerTypes eCurrentPlayer = Context::Globals::GetLocalObserver();
    const auto state = kVisManager.GetVisibility(eCurrentPlayer).GetRevealedState(
        static_cast<unsigned int>(pkPlot->GetIndex()));
    GameCore::Reporting::Event::Send(event, location, static_cast<int>(state));
    return true;
}
}
namespace GameCore::Map::Route {
inline void Builder::SetRouteType(int iX, int iY, GameCore::RouteTypes eNewValue,
                           GameCore::PlayerTypes eResponsiblePlayer) {
    SetRouteType(Context::Globals::EditMap()->EditPlot(iX, iY), eNewValue, eResponsiblePlayer);
}
}
namespace GameCore::Map::Route {
inline void Builder::SetRoutePillaged(int iX, int iY, bool bPillaged) {
    SetRoutePillaged(Context::Globals::EditMap()->EditPlot(iX, iY), bPillaged);
}
}
namespace GameCore::Map::Route {
inline bool Builder::CanHaveRoute(const GameCore::PlotCoord& kLocation,
                           GameCore::RouteTypes eRoute) const {
    return CanHaveRoute(Context::Globals::GetMap()->GetPlot(kLocation), eRoute);
}
}

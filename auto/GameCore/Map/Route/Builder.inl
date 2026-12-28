#pragma once
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Route_XP2.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Connections.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "GameCore/Trade/Graph.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Message/Signal.inl"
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

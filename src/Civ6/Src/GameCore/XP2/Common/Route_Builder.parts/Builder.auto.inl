#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Route.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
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

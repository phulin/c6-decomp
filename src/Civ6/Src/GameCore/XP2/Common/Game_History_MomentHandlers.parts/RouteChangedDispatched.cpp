#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/RouteChangedDispatched.hpp"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.inl"
#endif
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/IHistoricMomentDispatcher.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "au/GameCore/Game/History/RouteChangedDispatched.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6f00
bool RouteChangedDispatched::Initialize() {
    const auto railroad = static_cast<RouteTypes>(
        Definitions::GetRouteDefinitions().FindIndex("ROUTE_RAILROAD"));
    auto* dispatcher = this;
    // Linux XP2 RVA 0x29eb070
    auto handler = [dispatcher, railroad](const PlotCoord& location, RouteTypes route, PlayerTypes player) {
        if (!location.IsValid()) return;
        if (route == RouteTypes::NO_ROUTE || player == PlayerTypes::NO_PLAYER) return;

        MomentTypes moment_type = static_cast<MomentTypes>(0x7dbce35d);
        if (dispatcher->HasMoment(moment_type, PlayerTypes::NO_PLAYER)) {
            if (dispatcher->HasMoment(moment_type, player)) return;
            moment_type = static_cast<MomentTypes>(0x435e2210);
            if (dispatcher->HasMoment(moment_type, player)) return;
        }

        const auto* map = Context::Globals::GetMap();
        if (!map) return;

        eastl::pair<PlotCoord, PlotCoord> cities;
        const auto& builder = map->GetRouteBuilder();
        if (!builder.HasTwoCitiesConnectedByRoute(location, railroad, player, cities)) return;

        const auto* first = City::CManager::GetCityAt(cities.first);
        const auto* second = City::CManager::GetCityAt(cities.second);
        if (!first || !second) return;

        Moment moment(moment_type, player, location);
        {
            LocalizationString city_name(first->GetName());
            moment.SetCityName(city_name);
        }
        {
            LocalizationString city_name(second->GetName());
            moment.SetOtherCityName(city_name);
        }
        dispatcher->HandleMoment(moment);
    };
    if (railroad != RouteTypes::NO_ROUTE) {
        if (auto* game = Context::Globals::EditGame()) {
            Listen(game->GetSignals().OnRouteChanged, handler);
        }
    }
    return true;
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::RouteChangedDispatched> autoregRouteChangedDispatched;
}

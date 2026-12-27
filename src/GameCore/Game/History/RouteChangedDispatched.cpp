#include "GameCore/Game/History/RouteChangedDispatched.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/History/IHistoricMomentDispatcher.inl"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "au/GameCore/Game/History/RouteChangedDispatched.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6f00
bool RouteChangedDispatched::Initialize() {
    const auto railroad = static_cast<RouteTypes>(
        Definitions::GetRouteDefinitions().FindIndex("ROUTE_RAILROAD"));
    if (railroad != RouteTypes::NO_ROUTE) {
        if (auto* game = Context::Globals::EditGame()) {
            // Linux XP2 RVA 0x29eb070
            auto* dispatcher = this;
            Listen(game->GetSignals().OnRouteChanged,
                   [dispatcher, railroad](const PlotCoord& location, RouteTypes route, PlayerTypes player) {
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
                   });
        }
    }
    return true;
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::RouteChangedDispatched> autoregRouteChangedDispatched;
}

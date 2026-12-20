#include "GameCore/City/Instance.hpp"
#include "GameCore/City/WorkerCityID.hpp"
#include "GameCore/Game/History/ClimateTrade.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Player/Trade.hpp"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5410
bool CoastalFloodMitigated::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().coastal_flood_mitigated,
            [dispatcher = *this](Simulation::WorkerCityID city, Simulation::History::Id lowland) { dispatcher.OnSignal(city, lowland); });
    return true;
}

// Linux XP2 RVA 0x29e5480
void CoastalFloodMitigated::OnSignal(Simulation::WorkerCityID key, Simulation::History::Id lowland) const {
    if (!Simulation::PowerCity::IsValidID(key) || lowland == -1) return;
    const auto* city = manager.cities.GetCity(key.owner, key.id);
    if (!city || HasMoment(0xa2307f6a, city->GetOwner())) return;
    Moment moment(0xa2307f6a, city->GetOwner(), city->GetLocation());
    moment.SetCityName(city->name);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e6e00
bool RiverFloodMitigated::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().river_flood_mitigated,
            [dispatcher = *this](Simulation::History::Id player, Simulation::History::Id river, Simulation::History::Id event) { dispatcher.OnSignal(player, river, event); });
    return true;
}

// Linux XP2 RVA 0x29e6e70
void RiverFloodMitigated::OnSignal(Simulation::History::Id player, Simulation::History::Id river, Simulation::History::Id /*event*/) const {
    if (player == -1 || river == -1 || HasMoment(0x978039a6, player)) return;
    Moment moment(0x978039a6, player, Simulation::PlotCoord::Default());
    moment.SetExtraData(0x26009007, river);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e6b80
bool RandomEventSeaLevelDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().random_event_sea_level,
            [dispatcher = *this](Simulation::History::Id event) { dispatcher.OnSignal(event); });
    return true;
}

// Linux XP2 RVA 0x29e6bf0
void RandomEventSeaLevelDispatcher::OnSignal(Simulation::History::Id event) const {
    if (event == -1) return;
    for (Simulation::History::Id player : manager.eras.game.GetAliveMajorIDs()) {
        Moment moment(0xb1d48314, player, Simulation::PlotCoord::Default());
        moment.SetExtraData(0x35283dd0, event);
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

namespace Simulation::History {

namespace {
// These three callbacks use the same world-first and player-first checks.
std::optional<Hash> milestone(const GameCore::Game::History::IHistoricMomentDispatcher& dispatcher, Id player, Hash first, Hash later) {
    if (!dispatcher.HasMoment(first, -1)) return first;
    if (dispatcher.HasMoment(first, player) || dispatcher.HasMoment(later, player)) return std::nullopt;
    return later;
}
} // namespace

}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e4de0
bool CityPowerGeneratedFromResource::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().city_power_generated_from_resource,
            [dispatcher = *this](const GameCore::City::Instance* city, Simulation::History::Id resource) {
                dispatcher.OnSignal(city, resource);
            });
    return true;
}

// Linux XP2 RVA 0x29e4e50
void CityPowerGeneratedFromResource::OnSignal(const GameCore::City::Instance* city, Simulation::History::Id resource) const {
    if (!city || resource == -1) return;
    const auto& builder = manager.cities.terrain.builder;
    const Simulation::GrowthPlots area{*city, builder.yields, builder.game.plots};
    if (!area.FindResource(Simulation::History::Hash(resource))) return;
    const auto type = Simulation::History::milestone(*this, city->GetOwner(), 0x302c8cfb, 0x91e2bb8c);
    if (!type) return;
    Moment moment(*type, city->GetOwner(), city->GetLocation());
    moment.SetCityName(city->name);
    moment.SetExtraData(0x3bda8bb9, resource);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e7240
bool TradingPostChangedDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().trading_post_changed,
            [dispatcher = *this](Simulation::WorkerCityID key, Simulation::History::Id player, bool constructed) {
                if (const auto* city = dispatcher.manager.cities.GetCity(key.owner, key.id))
                    dispatcher.OnSignal(*city, player, constructed);
            });
    return true;
}

// Linux XP2 RVA 0x29e72b0
void TradingPostChangedDispatcher::OnSignal(
    const GameCore::City::Instance& city, Simulation::History::Id player, bool constructed) const {
    auto& game = manager.eras.game;
    if (!constructed || city.GetOwner() == player || city.IsCityState(game)) return;
    const auto* trade = game.GetSignals().trade;
    if (!trade) return;
    for (const auto* entry : trade->CityTrades()) {
        const auto& other = *entry;
        if (other.key.owner != city.GetOwner() || other.key == city.key) continue;
        if (other.HasActiveTradingPost(player, *trade) || other.HasInactiveTradingPost(player, *trade)) return;
    }

    bool complete = false;
    for (Simulation::History::Id id : game.GetAliveMajors()) {
        const auto* candidate = game.GetPlayer(id);
        if (!candidate) continue;
        bool all = true;
        for (Simulation::History::Id opponent : game.GetAliveMajorIDs()) {
            if (candidate->GetID() != opponent &&
                !Simulation::Contact::HasTradingPostInOpponentCity(*trade, candidate->GetID(), opponent, false)) {
                all = false;
                break;
            }
        }
        if (all && candidate->GetID() == player) complete = true;
    }

    if (complete) {
        const auto type = Simulation::History::milestone(*this, player, 0x1859a943, 0x53fd2135);
        if (!type) return;
        Moment moment(*type, player, city.GetLocation());
        HandleMoment(moment);
    } else if (!HasMomentWithData(0x8c22ce24, Simulation::History::other_player, city.GetOwner(), player)) {
        Moment moment(0x8c22ce24, player, city.GetLocation());
        moment.SetExtraData(Simulation::History::other_player, city.GetOwner());
        HandleMoment(moment);
    }
}

// Linux XP2 RVA 0x29e6f00
bool RouteChangedDispatched::Initialize() {
    auto& game = manager.eras.game;
    const auto* routes = game.GetSignals().routes;
    railroad = routes ? routes->GetIndex(GameCore::Utilities::MakeHash("ROUTE_RAILROAD")) : -1;
    if (railroad != -1 && game.game_attached)
        Listen(game.GetSignals().route_changed,
            [dispatcher = *this](Simulation::PlotCoord location, Simulation::History::Id route, Simulation::History::Id player) {
                dispatcher.OnSignal(location, route, player);
            });
    return true;
}

// Linux XP2 RVA 0x29eb070
void RouteChangedDispatched::OnSignal(Simulation::PlotCoord location, Simulation::History::Id route, Simulation::History::Id player) const {
    if (!location.IsValid() || route == -1 || player == -1) return;
    const auto type = Simulation::History::milestone(*this, player, 0x7dbce35d, 0x435e2210);
    auto& game = manager.eras.game;
    if (!type || !game.map) return;
    const auto* routes = game.GetSignals().routes;
    GameCore::Map::Route::Builder::CityPair endpoints;
    // The signal's route only gates removal. Connectivity always uses the captured railroad index.
    if (!routes || !routes->HasTwoCitiesConnectedByRoute(location, railroad, player, endpoints)) return;
    const auto* first = manager.cities.GetCityAt(endpoints.first);
    const auto* second = manager.cities.GetCityAt(endpoints.second);
    if (!first || !second) return;
    Moment moment(*type, player, location);
    moment.SetCityName(first->name);
    moment.SetOtherCityName(second->name);
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

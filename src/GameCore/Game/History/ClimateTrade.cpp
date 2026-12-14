#include "GameCore/Game/History/ClimateTrade.hpp"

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
        manager.dispatcher_listeners.push_back(game.GetSignals().coastal_flood_mitigated.Subscribe(
            [dispatcher = *this](Simulation::WorkerCityID city, Simulation::History::Id lowland) { dispatcher.OnSignal(city, lowland); }));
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
        manager.dispatcher_listeners.push_back(game.GetSignals().river_flood_mitigated.Subscribe(
            [dispatcher = *this](Simulation::History::Id player, Simulation::History::Id river, Simulation::History::Id event) { dispatcher.OnSignal(player, river, event); }));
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
        manager.dispatcher_listeners.push_back(game.GetSignals().random_event_sea_level.Subscribe(
            [dispatcher = *this](Simulation::History::Id event) { dispatcher.OnSignal(event); }));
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
        manager.dispatcher_listeners.push_back(game.GetSignals().city_power_generated_from_resource.Subscribe(
            [dispatcher = *this](const GameCore::City::Instance* city, Simulation::History::Id resource) {
                dispatcher.OnSignal(city, resource);
            }));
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
        manager.dispatcher_listeners.push_back(game.GetSignals().trading_post_changed.Subscribe(
            [dispatcher = *this](Simulation::WorkerCityID key, Simulation::History::Id player, bool constructed) {
                if (const auto* city = dispatcher.manager.cities.GetCity(key.owner, key.id))
                    dispatcher.OnSignal(*city, player, constructed);
            }));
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
        manager.dispatcher_listeners.push_back(game.GetSignals().route_changed.Subscribe(
            [dispatcher = *this](Simulation::PlotCoord location, Simulation::History::Id route, Simulation::History::Id player) {
                dispatcher.OnSignal(location, route, player);
            }));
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

// XP2 pending 0x29ed630
void CityPowerGeneratedFromResource::Destruct() {
    /* XP2 assembly
    0x29ed630: push   rbx
    0x29ed631: mov    rbx,rdi
    0x29ed634: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed639: mov    rdi,rbx
    0x29ed63c: pop    rbx
    0x29ed63d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29ed630);
}

// XP2 pending 0x29f0450
void CityPowerGeneratedFromResource::Construct() {
    /* XP2 assembly
    0x29f0450: push   rbx
    0x29f0451: mov    rbx,rdi
    0x29f0454: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f0459: mov    rax,QWORD PTR [rip+0x111ea30]        # 3b0ee90 <vtable for GameCore::Game::History::CityPowerGeneratedFromResource+0x3e858>
    0x29f0460: add    rax,0x10
    0x29f0464: mov    QWORD PTR [rbx],rax
    0x29f0467: pop    rbx
    0x29f0468: ret
    */
    ::xp2::unimplemented(0x29f0450);
}

// XP2 pending 0x29ed690
void CoastalFloodMitigated::Destruct() {
    /* XP2 assembly
    0x29ed690: push   rbx
    0x29ed691: mov    rbx,rdi
    0x29ed694: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed699: mov    rdi,rbx
    0x29ed69c: pop    rbx
    0x29ed69d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29ed690);
}

// XP2 pending 0x29f0c90
void CoastalFloodMitigated::Construct() {
    /* XP2 assembly
    0x29f0c90: push   rbx
    0x29f0c91: mov    rbx,rdi
    0x29f0c94: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f0c99: mov    rax,QWORD PTR [rip+0x1129108]        # 3b19da8 <vtable for GameCore::Game::History::CoastalFloodMitigated+0x49680>
    0x29f0ca0: add    rax,0x10
    0x29f0ca4: mov    QWORD PTR [rbx],rax
    0x29f0ca7: pop    rbx
    0x29f0ca8: ret
    */
    ::xp2::unimplemented(0x29f0c90);
}

// XP2 pending 0x29ed870
void RandomEventSeaLevelDispatcher::Destruct() {
    /* XP2 assembly
    0x29ed870: push   rbx
    0x29ed871: mov    rbx,rdi
    0x29ed874: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed879: mov    rdi,rbx
    0x29ed87c: pop    rbx
    0x29ed87d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29ed870);
}

// XP2 pending 0x29f2bf0
void RandomEventSeaLevelDispatcher::Construct() {
    /* XP2 assembly
    0x29f2bf0: push   rbx
    0x29f2bf1: mov    rbx,rdi
    0x29f2bf4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f2bf9: mov    rax,QWORD PTR [rip+0x11235a0]        # 3b161a0 <vtable for GameCore::Game::History::RandomEventSeaLevelDispatcher+0x45618>
    0x29f2c00: add    rax,0x10
    0x29f2c04: mov    QWORD PTR [rbx],rax
    0x29f2c07: pop    rbx
    0x29f2c08: ret
    */
    ::xp2::unimplemented(0x29f2bf0);
}

// XP2 pending 0x29ed8b0
void RiverFloodMitigated::Destruct() {
    /* XP2 assembly
    0x29ed8b0: push   rbx
    0x29ed8b1: mov    rbx,rdi
    0x29ed8b4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed8b9: mov    rdi,rbx
    0x29ed8bc: pop    rbx
    0x29ed8bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29ed8b0);
}

// XP2 pending 0x29f31c0
void RiverFloodMitigated::Construct() {
    /* XP2 assembly
    0x29f31c0: push   rbx
    0x29f31c1: mov    rbx,rdi
    0x29f31c4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f31c9: mov    rax,QWORD PTR [rip+0x1129840]        # 3b1ca10 <vtable for GameCore::Game::History::RiverFloodMitigated+0x4bde8>
    0x29f31d0: add    rax,0x10
    0x29f31d4: mov    QWORD PTR [rbx],rax
    0x29f31d7: pop    rbx
    0x29f31d8: ret
    */
    ::xp2::unimplemented(0x29f31c0);
}

// XP2 pending 0x29ed8d0
void RouteChangedDispatched::Destruct() {
    /* XP2 assembly
    0x29ed8d0: push   rbx
    0x29ed8d1: mov    rbx,rdi
    0x29ed8d4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed8d9: mov    rdi,rbx
    0x29ed8dc: pop    rbx
    0x29ed8dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29ed8d0);
}

// XP2 pending 0x29f3520
void RouteChangedDispatched::Construct() {
    /* XP2 assembly
    0x29f3520: push   rbx
    0x29f3521: mov    rbx,rdi
    0x29f3524: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f3529: mov    rax,QWORD PTR [rip+0x111d3a0]        # 3b108d0 <vtable for GameCore::Game::History::RouteChangedDispatched+0x3fc58>
    0x29f3530: add    rax,0x10
    0x29f3534: mov    QWORD PTR [rbx],rax
    0x29f3537: pop    rbx
    0x29f3538: ret
    */
    ::xp2::unimplemented(0x29f3520);
}

// XP2 pending 0x29ed910
void TradingPostChangedDispatcher::Destruct() {
    /* XP2 assembly
    0x29ed910: push   rbx
    0x29ed911: mov    rbx,rdi
    0x29ed914: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed919: mov    rdi,rbx
    0x29ed91c: pop    rbx
    0x29ed91d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x29ed910);
}

// XP2 pending 0x29f39f0
void TradingPostChangedDispatcher::Construct() {
    /* XP2 assembly
    0x29f39f0: push   rbx
    0x29f39f1: mov    rbx,rdi
    0x29f39f4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f39f9: mov    rax,QWORD PTR [rip+0x1113498]        # 3b06e98 <vtable for GameCore::Game::History::TradingPostChangedDispatcher+0x36180>
    0x29f3a00: add    rax,0x10
    0x29f3a04: mov    QWORD PTR [rbx],rax
    0x29f3a07: pop    rbx
    0x29f3a08: ret
    */
    ::xp2::unimplemented(0x29f39f0);
}

} // namespace GameCore::Game::History

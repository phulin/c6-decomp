#include "c6/history_cities.hpp"

#include "c6/city_transfer.hpp"
#include "c6/eras.hpp"
#include "c6/player_events.hpp"
#include "c6/relation_requirements.hpp"
#include "c6/relations.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/terrain.hpp"
#include "c6/visibility.hpp"
#include "c6/volcano.hpp"

#include <algorithm>

namespace c6::history {

// Linux XP2 RVA 0x29e4b80
bool CityPopulationChangedMomentDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().city_population_changed.Subscribe(
            [dispatcher = *this](const found_city::Record* city, Id delta) {
                dispatcher.OnSignal(city, delta);
            }));
    return true;
}

// Linux XP2 RVA 0x29e4bf0
void CityPopulationChangedMomentDispatcher::OnSignal(const found_city::Record* city, Id delta) const {
    if (!city) return; // Native signal requires a live city.
    const Id population = city->city.GetPopulation();
    const Id previous = Id(Hash(population) - Hash(delta));
    const Id owner = city->GetOwner();
    struct Milestone { Id size; Hash first, later; };
    constexpr Milestone milestones[] = {
        {25, 0x8f851c6d, 0xe508e5a9}, {20, 0x39c745d4, 0x25f1ce6c},
        {15, 0x69376be4, 0x02c108a0}, {10, 0xe9831509, 0x5f7c39de}
    };
    for (const auto& [size, first, later] : milestones) {
        if (population < size || previous >= size) continue;
        Hash type = first;
        if (HasMoment(first, -1)) {
            if (HasMoment(first, owner) || HasMoment(later, owner)) return;
            type = later;
        }
        Moment moment(type, owner, PlotCoord::Default());
        moment.SetCityName(city->name);
        HandleMoment(moment);
        return;
    }
}

namespace {
constexpr Hash reclaimed = 0x7b80ed95;

Hash city_count(const Manager& history, Id owner) {
    const auto& players = history.cities.terrain.builder.game.players;
    const auto it = players.find(owner);
    return it == players.end() ? 0 : it->second.Size();
}
} // namespace

// Linux XP2 RVA 0x29e4fa0
bool CityTransferredMomentDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().city_transferred.Subscribe(
            [dispatcher = *this](const found_city::Record* city, Id recipient, Hash transfer) {
                dispatcher.OnSignal(city, recipient, transfer);
            }));
    return true;
}

// Linux XP2 RVA 0x29e5010
void CityTransferredMomentDispatcher::OnSignal(
    const found_city::Record* city, Id recipient, Hash transfer) const {
    if (!city || recipient == -1) return;
    const Id owner = city->GetOwner();
    if (city_transfer::GetOriginalOwner(*city) == recipient && transfer != city_transfer::cultural &&
        !HasMomentWithActionPlot(reclaimed, city->GetLocation(), recipient)) {
        Moment moment(reclaimed, recipient, city->GetLocation());
        HandleMoment(moment);
    }
    if (!manager.eras.game.IsMajor(owner)) return;
    Hash type = UINT32_MAX;
    if (city_transfer::IsOriginalCapital(*city) && city_transfer::GetOriginalOwner(*city) == owner &&
        city_transfer::GetOriginalOwner(*city) != recipient)
        type = 0x3f73a78b;
    // The source still owns the city. Losing its last city supersedes the capital case.
    if (city_count(manager, owner) < 2) type = 0x0d747809;
    if (type == UINT32_MAX) return;
    Moment moment(type, recipient, city->GetLocation());
    moment.SetExtraData(other_player, owner);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e5820
bool DisloyalCityKeptMomentDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().disloyal_city_kept.Subscribe(
            [dispatcher = *this](Id player, const found_city::Record* city) {
                dispatcher.OnSignal(player, city);
            }));
    return true;
}

// Linux XP2 RVA 0x29e5890
void DisloyalCityKeptMomentDispatcher::OnSignal(Id player, const found_city::Record* city) const {
    if (!city) return;
    if (city_transfer::GetOriginalOwner(*city) == player &&
        !HasMomentWithActionPlot(reclaimed, city->GetLocation(), player)) {
        Moment moment(reclaimed, player, city->GetLocation());
        HandleMoment(moment);
    }
    Moment moment(0x6c173686, player, city->GetLocation());
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e3ef0
bool CityBuiltMomentDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().city_built.Subscribe(
            [dispatcher = *this](const found_city::Record* city, bool transfer) {
                dispatcher.OnSignal(city, transfer);
            }));
    return true;
}

// Linux XP2 RVA 0x29e8d70
void CityBuiltMomentDispatcher::VisitWonder(const Map::Plot* plot, Id& feature) const {
    if (!plot) return;
    const auto& rules = manager.cities.terrain.builder.yields;
    const auto& tile = rules.plots.at(plot->index);
    if (tile.IsNaturalWonder(rules.defs)) feature = teleport_operations::GetFeatureType(tile);
}

// Linux XP2 RVA 0x29e8e70
void CityBuiltMomentDispatcher::VisitCity(const Map::Plot* plot, Id owner, NotificationTarget& nearby) const {
    if (!plot) return;
    const auto& rules = manager.cities.terrain.builder.yields;
    const auto& tile = rules.plots.at(plot->index);
    if (!tile.IsCity(rules.defs) || tile.GetOwner() == owner) return;
    const auto& game = manager.eras.game;
    const auto* sight = game.visibility ? game.visibility : rules.visibility;
    if (!sight || !sight->GetVisibility(owner).IsRevealed(plot->GetLocation())) return;
    const Id other = tile.GetOwner();
    const auto& relations = manager.diplomacy.relations;
    if (game.IsMajor(other) && relations.player(other).HasMet(owner, relations) && nearby.IsInvalid())
        nearby = teleport_operations::GetOwningCity(tile);
}

// Linux XP2 RVA 0x29e9020
void CityBuiltMomentDispatcher::VisitRiver(const Map::Plot* plot, Id& river) const {
    if (!plot) return;
    const auto* rivers = manager.rivers;
    if (!rivers && manager.volcanoes) rivers = &manager.volcanoes->rivers;
    if (rivers && rivers->CanBeFlooded(plot->index))
        river = rivers->GetRiverForFloodplain(plot->index);
}

// Linux XP2 RVA 0x29e9140
void CityBuiltMomentDispatcher::VisitVolcano(const Map::Plot* plot, Id& volcano) const {
    const auto* features = manager.volcanoes;
    if (plot && features && features->terrain.IsVolcano(plot->index))
        volcano = features->GetVolcanoType(plot->index);
}

// Linux XP2 RVA 0x29e3f60
void CityBuiltMomentDispatcher::OnSignal(const found_city::Record* city, bool transfer) const {
    auto& game = manager.eras.game;
    if (!city || !game.game_attached || transfer) return;
    const Id owner = city->GetOwner();
    const Id count = Id(city_count(manager, owner));
    Id rival = -1, largest = 0;
    for (Id player : game.GetAliveMajors()) {
        if (!game.GetPlayer(player) || player == owner) continue;
        const Id other = Id(city_count(manager, player));
        if (other > largest) {
            rival = player;
            largest = other;
        }
    }
    if (rival != -1 && Id(Hash(count) - 3) >= largest && !HasMoment(0x23dc6db5, owner)) {
        Moment moment(0x23dc6db5, owner, city->GetLocation());
        moment.SetExtraData(other_player, rival);
        HandleMoment(moment);
    }
    const auto* map = game.map;
    if (!map) return;
    const auto* center = city->GetPlot(*map);
    if (!center) return;

    Id wonder = -1;
    map->IterateNeighbors(center, 2, [&](const auto* p) { VisitWonder(p, wonder); });
    if (wonder != -1 && !HasMomentWithData(0x4ff93421, 0x536178f1, wonder, owner)) {
        Moment moment(0x4ff93421, owner, city->GetLocation());
        moment.SetExtraData(0x536178f1, wonder);
        HandleMoment(moment);
    }

    NotificationTarget nearby;
    map->IterateNeighbors(center, 5, [&](const auto* p) { VisitCity(p, owner, nearby); });
    if (nearby.IsValid()) {
        Moment moment(0xf01373a2, owner, city->GetLocation());
        moment.SetExtraData(other_player, nearby.owner);
        moment.SetCityName(city->name);
        if (const auto* other = manager.cities.GetCity(nearby.owner, nearby.id))
            moment.SetOtherCityName(other->name);
        HandleMoment(moment);
    }

    Id river = -1;
    map->IterateNeighbors(center, 2, [&](const auto* p) { VisitRiver(p, river); });
    if (river != -1 && !HasMoment(0xc76a2ec5, owner)) {
        Moment moment(0xc76a2ec5, owner, city->GetLocation());
        moment.SetExtraData(0x26009007, river);
        moment.SetCityName(city->name);
        HandleMoment(moment);
    }

    Id volcano = -1;
    map->IterateNeighbors(center, 2, [&](const auto* p) { VisitVolcano(p, volcano); });
    if (volcano != -1 && !HasMoment(0x9598d6ba, owner)) {
        Moment moment(0x9598d6ba, owner, city->GetLocation());
        moment.SetExtraData(0x049a17d1, volcano);
        moment.SetCityName(city->name);
        HandleMoment(moment);
    }

    const auto& builder = manager.cities.terrain.builder;
    const auto& plots = builder.yields.plots;
    const auto& tile = plots.at(center->index);
    const Id continent = tile.GetContinentType();
    if (continent != -1 && city_count(manager, owner) >= 2) {
        const auto& cities = builder.game.players.at(owner).GetList();
        const auto same_continent = [&](const auto& entry) {
            const auto& other = entry.second;
            if (other.GetComponentID() == city->GetComponentID()) return false;
            const auto* plot = other.GetPlot(*map);
            return plot && plots.at(plot->index).GetContinentType() == continent;
        };
        if (std::ranges::none_of(cities, same_continent)) {
            Moment moment(0x93f514e1, owner, center->GetLocation());
            moment.SetExtraData(0xc345363f, continent);
            HandleMoment(moment);
        }
    }
    // Each pair is checked independently after any earlier moment callbacks.
    const auto terrain = [&](Id first, Id second, Hash type) {
        if (tile.GetTerrainType() == first || tile.GetTerrainType() == second) {
            Moment moment(type, owner, center->GetLocation());
            HandleMoment(moment);
        }
    };
    terrain(6, 7, 0xf24cd299);
    terrain(12, 13, 0xb28f2afd);
    terrain(9, 10, 0x5f16461e);
}

} // namespace c6::history

#if 0 // XP2 scaffold
// GameCore::Game::History::CityBuiltMomentDispatcher
// XP2 pending 0x29ef810
c6::history::CityBuiltMomentDispatcher::CityBuiltMomentDispatcher() {
    /* XP2 assembly
    0x29ef810: push   rbx
    0x29ef811: mov    rbx,rdi
    0x29ef814: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29ef819: mov    rax,QWORD PTR [rip+0x11196a8]        # 3b08ec8 <vtable for GameCore::Game::History::CityBuiltMomentDispatcher+0x38980>
    0x29ef820: add    rax,0x10
    0x29ef824: mov    QWORD PTR [rbx],rax
    0x29ef827: pop    rbx
    0x29ef828: ret
    */
    throw "TODO: reconstruct 0x29ef810";
}
// XP2 pending 0x29ed5d0
c6::history::CityBuiltMomentDispatcher::~CityBuiltMomentDispatcher() {
    /* XP2 assembly
    0x29ed5d0: push   rbx
    0x29ed5d1: mov    rbx,rdi
    0x29ed5d4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed5d9: mov    rdi,rbx
    0x29ed5dc: pop    rbx
    0x29ed5dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::CityPopulationChangedMomentDispatcher
// XP2 pending 0x29f01e0
c6::history::CityPopulationChangedMomentDispatcher::CityPopulationChangedMomentDispatcher() {
    /* XP2 assembly
    0x29f01e0: push   rbx
    0x29f01e1: mov    rbx,rdi
    0x29f01e4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f01e9: mov    rax,QWORD PTR [rip+0x1124d28]        # 3b14f18 <vtable for GameCore::Game::History::CityPopulationChangedMomentDispatcher+0x44930>
    0x29f01f0: add    rax,0x10
    0x29f01f4: mov    QWORD PTR [rbx],rax
    0x29f01f7: pop    rbx
    0x29f01f8: ret
    */
    throw "TODO: reconstruct 0x29f01e0";
}
// XP2 pending 0x29ed610
c6::history::CityPopulationChangedMomentDispatcher::~CityPopulationChangedMomentDispatcher() {
    /* XP2 assembly
    0x29ed610: push   rbx
    0x29ed611: mov    rbx,rdi
    0x29ed614: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed619: mov    rdi,rbx
    0x29ed61c: pop    rbx
    0x29ed61d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::CityTransferredMomentDispatcher
// XP2 pending 0x29f07b0
c6::history::CityTransferredMomentDispatcher::CityTransferredMomentDispatcher() {
    /* XP2 assembly
    0x29f07b0: push   rbx
    0x29f07b1: mov    rbx,rdi
    0x29f07b4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f07b9: mov    rax,QWORD PTR [rip+0x1128d18]        # 3b194d8 <vtable for GameCore::Game::History::CityTransferredMomentDispatcher+0x48e50>
    0x29f07c0: add    rax,0x10
    0x29f07c4: mov    QWORD PTR [rbx],rax
    0x29f07c7: pop    rbx
    0x29f07c8: ret
    */
    throw "TODO: reconstruct 0x29f07b0";
}
// XP2 pending 0x29ed650
c6::history::CityTransferredMomentDispatcher::~CityTransferredMomentDispatcher() {
    /* XP2 assembly
    0x29ed650: push   rbx
    0x29ed651: mov    rbx,rdi
    0x29ed654: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed659: mov    rdi,rbx
    0x29ed65c: pop    rbx
    0x29ed65d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::DisloyalCityKeptMomentDispatcher
// XP2 pending 0x29f1510
c6::history::DisloyalCityKeptMomentDispatcher::DisloyalCityKeptMomentDispatcher() {
    /* XP2 assembly
    0x29f1510: push   rbx
    0x29f1511: mov    rbx,rdi
    0x29f1514: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f1519: mov    rax,QWORD PTR [rip+0x1119658]        # 3b0ab78 <vtable for GameCore::Game::History::DisloyalCityKeptMomentDispatcher+0x3a360>
    0x29f1520: add    rax,0x10
    0x29f1524: mov    QWORD PTR [rbx],rax
    0x29f1527: pop    rbx
    0x29f1528: ret
    */
    throw "TODO: reconstruct 0x29f1510";
}
// XP2 pending 0x29ed6f0
c6::history::DisloyalCityKeptMomentDispatcher::~DisloyalCityKeptMomentDispatcher() {
    /* XP2 assembly
    0x29ed6f0: push   rbx
    0x29ed6f1: mov    rbx,rdi
    0x29ed6f4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed6f9: mov    rdi,rbx
    0x29ed6fc: pop    rbx
    0x29ed6fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed6f0";
}
#endif // XP2 scaffold

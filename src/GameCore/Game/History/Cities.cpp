#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/History/Cities.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "Simulation/MapTurn/VolcanoManager.hpp"

#include <algorithm>

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e4b80
bool CityPopulationChangedMomentDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().city_population_changed,
            [dispatcher = *this](const GameCore::City::Instance* city, Simulation::History::Id delta) {
                dispatcher.OnSignal(city, delta);
            });
    return true;
}

// Linux XP2 RVA 0x29e4bf0
void CityPopulationChangedMomentDispatcher::OnSignal(const GameCore::City::Instance* city, Simulation::History::Id delta) const {
    if (!city) return; // Native signal requires a live city.
    const Simulation::History::Id population = city->city.GetPopulation();
    const Simulation::History::Id previous = Simulation::History::Id(Simulation::History::Hash(population) - Simulation::History::Hash(delta));
    const Simulation::History::Id owner = city->GetOwner();
    struct Milestone { Simulation::History::Id size; Simulation::History::Hash first, later; };
    constexpr Milestone milestones[] = {
        {25, 0x8f851c6d, 0xe508e5a9}, {20, 0x39c745d4, 0x25f1ce6c},
        {15, 0x69376be4, 0x02c108a0}, {10, 0xe9831509, 0x5f7c39de}
    };
    for (const auto& [size, first, later] : milestones) {
        if (population < size || previous >= size) continue;
        Simulation::History::Hash type = first;
        if (HasMoment(first, -1)) {
            if (HasMoment(first, owner) || HasMoment(later, owner)) return;
            type = later;
        }
        Moment moment(type, owner, Simulation::PlotCoord::Default());
        moment.SetCityName(city->name);
        HandleMoment(moment);
        return;
    }
}

} // namespace GameCore::Game::History

namespace Simulation::History {

namespace {
constexpr Hash reclaimed = 0x7b80ed95;

Hash city_count(const GameCore::Game::History::Manager& history, Id owner) {
    const auto& players = history.cities.terrain.builder.game.players;
    const auto it = players.find(owner);
    return it == players.end() ? 0 : it->second.Size();
}
} // namespace

}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e4fa0
bool CityTransferredMomentDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().city_transferred,
            [dispatcher = *this](const GameCore::City::Instance* city, Simulation::History::Id recipient, Simulation::History::Hash transfer) {
                dispatcher.OnSignal(city, recipient, transfer);
            });
    return true;
}

// Linux XP2 RVA 0x29e5010
void CityTransferredMomentDispatcher::OnSignal(
    const GameCore::City::Instance* city, Simulation::History::Id recipient, Simulation::History::Hash transfer) const {
    if (!city || recipient == -1) return;
    const Simulation::History::Id owner = city->GetOwner();
    if (Simulation::CityTransfer::GetOriginalOwner(*city) == recipient && transfer != Simulation::CityTransfer::cultural &&
        !HasMomentWithActionPlot(Simulation::History::reclaimed, city->GetLocation(), recipient)) {
        Moment moment(Simulation::History::reclaimed, recipient, city->GetLocation());
        HandleMoment(moment);
    }
    if (!manager.eras.game.IsMajor(owner)) return;
    Simulation::History::Hash type = UINT32_MAX;
    if (Simulation::CityTransfer::IsOriginalCapital(*city) && Simulation::CityTransfer::GetOriginalOwner(*city) == owner &&
        Simulation::CityTransfer::GetOriginalOwner(*city) != recipient)
        type = 0x3f73a78b;
    // The source still owns the city. Losing its last city supersedes the capital case.
    if (Simulation::History::city_count(manager, owner) < 2) type = 0x0d747809;
    if (type == UINT32_MAX) return;
    Moment moment(type, recipient, city->GetLocation());
    moment.SetExtraData(Simulation::History::other_player, owner);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e5820
bool DisloyalCityKeptMomentDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().disloyal_city_kept,
            [dispatcher = *this](Simulation::History::Id player, const GameCore::City::Instance* city) {
                dispatcher.OnSignal(player, city);
            });
    return true;
}

// Linux XP2 RVA 0x29e5890
void DisloyalCityKeptMomentDispatcher::OnSignal(Simulation::History::Id player, const GameCore::City::Instance* city) const {
    if (!city) return;
    if (Simulation::CityTransfer::GetOriginalOwner(*city) == player &&
        !HasMomentWithActionPlot(Simulation::History::reclaimed, city->GetLocation(), player)) {
        Moment moment(Simulation::History::reclaimed, player, city->GetLocation());
        HandleMoment(moment);
    }
    Moment moment(0x6c173686, player, city->GetLocation());
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e3ef0
bool CityBuiltMomentDispatcher::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        Listen(game.GetSignals().city_built,
            [dispatcher = *this](const GameCore::City::Instance* city, bool transfer) {
                dispatcher.OnSignal(city, transfer);
            });
    return true;
}

// Linux XP2 RVA 0x29e8d70
void CityBuiltMomentDispatcher::VisitWonder(const GameCore::Map::IInstance::Plot* plot, Simulation::History::Id& feature) const {
    if (!plot) return;
    const auto& rules = manager.cities.terrain.builder.yields;
    const auto& tile = rules.plots.at(plot->index);
    if (tile.IsNaturalWonder(rules.defs)) feature = Simulation::TeleportOperations::GetFeatureType(tile);
}

// Linux XP2 RVA 0x29e8e70
void CityBuiltMomentDispatcher::VisitCity(const GameCore::Map::IInstance::Plot* plot, Simulation::History::Id owner, GameCore::Player::ComponentID& nearby) const {
    if (!plot) return;
    const auto& rules = manager.cities.terrain.builder.yields;
    const auto& tile = rules.plots.at(plot->index);
    if (!tile.IsCity(rules.defs) || tile.GetOwner() == owner) return;
    const auto& game = manager.eras.game;
    const auto* sight = game.visibility ? game.visibility : rules.visibility;
    if (!sight || !sight->GetVisibility(owner).IsRevealed(plot->GetLocation())) return;
    const Simulation::History::Id other = tile.GetOwner();
    const auto& relations = manager.diplomacy.relations;
    if (game.IsMajor(other) && relations.player(other).HasMet(owner, relations) && nearby.IsInvalid())
        nearby = Simulation::TeleportOperations::GetOwningCity(tile);
}

// Linux XP2 RVA 0x29e9020
void CityBuiltMomentDispatcher::VisitRiver(const GameCore::Map::IInstance::Plot* plot, Simulation::History::Id& river) const {
    if (!plot) return;
    const auto* rivers = manager.rivers;
    if (!rivers && manager.volcanoes) rivers = &manager.volcanoes->rivers;
    if (rivers && rivers->CanBeFlooded(plot->index))
        river = rivers->GetRiverForFloodplain(plot->index);
}

// Linux XP2 RVA 0x29e9140
void CityBuiltMomentDispatcher::VisitVolcano(const GameCore::Map::IInstance::Plot* plot, Simulation::History::Id& volcano) const {
    const auto* features = manager.volcanoes;
    if (plot && features && features->terrain.IsVolcano(plot->index))
        volcano = features->GetVolcanoType(plot->index);
}

// Linux XP2 RVA 0x29e3f60
void CityBuiltMomentDispatcher::OnSignal(const GameCore::City::Instance* city, bool transfer) const {
    auto& game = manager.eras.game;
    if (!city || !game.game_attached || transfer) return;
    const Simulation::History::Id owner = city->GetOwner();
    const Simulation::History::Id count = Simulation::History::Id(Simulation::History::city_count(manager, owner));
    Simulation::History::Id rival = -1, largest = 0;
    for (Simulation::History::Id player : game.GetAliveMajors()) {
        if (!game.GetPlayer(player) || player == owner) continue;
        const Simulation::History::Id other = Simulation::History::Id(Simulation::History::city_count(manager, player));
        if (other > largest) {
            rival = player;
            largest = other;
        }
    }
    if (rival != -1 && Simulation::History::Id(Simulation::History::Hash(count) - 3) >= largest && !HasMoment(0x23dc6db5, owner)) {
        Moment moment(0x23dc6db5, owner, city->GetLocation());
        moment.SetExtraData(Simulation::History::other_player, rival);
        HandleMoment(moment);
    }
    const auto* map = game.map;
    if (!map) return;
    const auto* center = city->GetPlot(*map);
    if (!center) return;

    Simulation::History::Id wonder = -1;
    map->IterateNeighbors(center, 2, [&](const auto* p) { VisitWonder(p, wonder); });
    if (wonder != -1 && !HasMomentWithData(0x4ff93421, 0x536178f1, wonder, owner)) {
        Moment moment(0x4ff93421, owner, city->GetLocation());
        moment.SetExtraData(0x536178f1, wonder);
        HandleMoment(moment);
    }

    GameCore::Player::ComponentID nearby;
    map->IterateNeighbors(center, 5, [&](const auto* p) { VisitCity(p, owner, nearby); });
    if (nearby.IsValid()) {
        Moment moment(0xf01373a2, owner, city->GetLocation());
        moment.SetExtraData(Simulation::History::other_player, int(nearby.GetOwner()));
        moment.SetCityName(city->name);
        if (const auto* other = manager.cities.GetCity(int(nearby.GetOwner()), nearby.GetID()))
            moment.SetOtherCityName(other->name);
        HandleMoment(moment);
    }

    Simulation::History::Id river = -1;
    map->IterateNeighbors(center, 2, [&](const auto* p) { VisitRiver(p, river); });
    if (river != -1 && !HasMoment(0xc76a2ec5, owner)) {
        Moment moment(0xc76a2ec5, owner, city->GetLocation());
        moment.SetExtraData(0x26009007, river);
        moment.SetCityName(city->name);
        HandleMoment(moment);
    }

    Simulation::History::Id volcano = -1;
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
    const Simulation::History::Id continent = tile.GetContinentType();
    if (continent != -1 && Simulation::History::city_count(manager, owner) >= 2) {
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
    const auto terrain = [&](Simulation::History::Id first, Simulation::History::Id second, Simulation::History::Hash type) {
        if (tile.GetTerrainType() == first || tile.GetTerrainType() == second) {
            Moment moment(type, owner, center->GetLocation());
            HandleMoment(moment);
        }
    };
    terrain(6, 7, 0xf24cd299);
    terrain(12, 13, 0xb28f2afd);
    terrain(9, 10, 0x5f16461e);
}

} // namespace GameCore::Game::History

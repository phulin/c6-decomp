#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Game/NationalParks/Candidates.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/City/Culture/TourismSort.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::CultureOperations {
namespace {

Id add(Id a, Id b) { return Id(Hash(a) + Hash(b)); }
Id q8(Id value) { return Id(Hash(value) << 8); }

template<class K>
Id lookup(const std::map<K, Id>& values, K key) {
    const auto it = values.find(key);
    return it == values.end() ? 0 : it->second;
}

GameCore::Unit::Instance* actor(GameCore::Map::Improvement::Builder& world, const GameCore::Unit::Operations::Manager& manager) {
    auto& players = world.game.grants.players;
    auto it = players.find(manager.context.owner);
    if (it == players.end()) return nullptr;
    auto& player = it->second;
    const auto found = player.units.find(manager.context.unit_id);
    auto* unit = found == player.units.end() ? nullptr : &found->second;
    if (unit && (&unit->operations != &manager.operations ||
                 &player.movement.units.at(unit->id) != &manager.unit))
        throw std::invalid_argument("culture operation requires the live unit and queue");
    return unit;
}

GameCore::City::Instance* city_at(GameCore::Map::Improvement::Builder& world, const PlotYield::Plot& plot) {
    const auto it = world.game.players.find(plot.owner);
    if (it == world.game.players.end()) return nullptr;
    const auto city = it->second.cities.find(plot.city_id);
    return city == it->second.cities.end() ? nullptr : &city->second;
}

std::array<const Plot*, 4> diamond(const GameCore::Map::IInstance& map, const Plot* base) {
    if (!base) return {};
    const auto* nw = map.GetAdjacentPlot(base->location, 5);
    return {base, nw, map.GetAdjacentPlot(base->location, 0),
            nw ? map.GetAdjacentPlot(nw->location, 0) : nullptr};
}

void finish(GameCore::Map::Improvement::Builder& world, const GameCore::Unit::Instance& unit) {
    auto& grants = world.game.grants;
    grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
}

} // namespace

// Linux XP2 RVA 0x290b9f0
const GameCore::Map::Player::Visibility::Instance& GetLocalPlayerVisibility(
    const Initialization::Initializer& game, const GameCore::Map::Player::Visibility::Manager& sight) {
    const Id local = game.processor.local_player;
    return sight.GetVisibility(local == -1 ? game.local_observer : local);
}

bool ReportStart(GameCore::Unit::Operations::Manager& manager, GameCore::Unit::Instance& unit, const Initialization::Initializer& game,
                 const GameCore::Map::Player::Visibility::Manager* sight, Hash operation, Hash subtype) {
    if (game.local_observer == unit.owner || game.local_observer == 1000)
        manager.Send({ops::EventType(0xb6b48d9c), 0, unit.operations.location.x, unit.operations.location.y});
    manager.Send({ops::EventType::started, operation, 0});
    if (!sight) return false;
    TurnUnit view{manager.unit, unit.health, unit.operations};
    view.location = unit.operations.location;
    view.type = unit.type;
    if (!GetLocalPlayerVisibility(game, *sight).IsVisible(&view)) return false;
    manager.Send({ops::EventType(0x981a9186), subtype});
    return true;
}

}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a04a30
ParkData::ParkData() : founder(-1), turn(-1) {}

// Linux XP2 RVA 0x2a04b60
GameCore::Player::ComponentID ParkData::GetID() const {
    return {std::int16_t(founder), 0x48, plots.empty() ? 0u : Simulation::CultureOperations::Hash(plots.front())};
}

// Linux XP2 RVA 0x2a06730
const ParkData* NationalParks::FindParkID(GameCore::Player::ComponentID id) const {
    if (!id.IsValid()) return nullptr;
    for (const auto& park : parks)
        if (park.GetID() == id) return &park;
    return nullptr;
}

// Linux XP2 RVA 0x2a067b0
Simulation::CultureOperations::Hash NationalParks::GetCount() const { return Simulation::CultureOperations::Hash(parks.size()); }

// Linux XP2 RVA 0x2a067c0
const ParkData* NationalParks::GetAtIndex(Simulation::CultureOperations::Hash index) const {
    return index < parks.size() ? &parks[index] : nullptr;
}

// Linux XP2 RVA 0x2a067f0
const ParkData* NationalParks::GetAtLocation(Simulation::PlotCoord coord) const { return FindPark(coord); }

// Linux XP2 RVA 0x2a06820
std::string NationalParks::GetNationalParkName(Simulation::PlotCoord coord) const {
    const auto* park = FindPark(coord);
    return park ? park->name : std::string{};
}

// Linux XP2 RVA 0x2a06670
const ParkData* NationalParks::FindPark(Simulation::PlotCoord location) const {
    if (!location.IsValid()) return nullptr;
    const Simulation::CultureOperations::Id index = world.yields.map.GetPlotIndex(location);
    if (index < 0) return nullptr;
    for (const auto& park : parks)
        if (std::ranges::find(park.plots, index) != park.plots.end()) return &park;
    return nullptr;
}

// Linux XP2 RVA 0x2a06410
bool NationalParks::IsNationalPark(Simulation::PlotCoord location) const {
    return FindPark(location) != nullptr;
}

// Linux XP2 RVA 0x2a06030
bool NationalParks::IsValidParkTile(const Simulation::CultureOperations::Plot* p, Simulation::CultureOperations::Id player) const {
    if (!p) return false;
    const auto& plot = world.yields.plots.at(p->index);
    if (plot.owner != player || plot.GetImprovementType() != -1 || plot.GetDistrictType() != -1)
        return false;
    if (!world.tiles.at(p->index).mountain && !plot.IsNaturalWonder(world.yields.defs)
        && world.yields.GetAppeal(*p) < 2) return false;
    return !IsNationalPark(p->location);
}

// Linux XP2 RVA 0x2a060d0
bool NationalParks::HasPassableTile(Simulation::CultureOperations::Id base) const {
    const auto& map = world.yields.map;
    const auto plots = Simulation::CultureOperations::diamond(map, map.GetPlot(base));
    if (std::ranges::find(plots, nullptr) != plots.end()) return false;
    return std::ranges::any_of(plots, [&](const Simulation::CultureOperations::Plot* p) {
        return !world.yields.plots.at(p->index).impassable;
    });
}

} // namespace GameCore::Game

namespace Simulation::CultureOperations {

// Linux XP2 RVA 0x2a076d0
void ParkCandidates::MoveBackwardImpl(Entry* first, Entry* last, Entry* end) {
    std::move_backward(first, last, end);
}

// Linux XP2 RVA 0x2a076c0
void ParkCandidates::MoveBackwardChooser(Entry* first, Entry* last, Entry* end) {
    MoveBackwardImpl(first, last, end);
}

// Linux XP2 RVA 0x2a076b0
void ParkCandidates::MoveBackwardGeneric(Entry* first, Entry* last, Entry* end) {
    MoveBackwardChooser(first, last, end);
}

// Linux XP2 RVA 0x2a075d0
void ParkCandidates::MoveBackward(Entry* first, Entry* last, Entry* end) {
    MoveBackwardGeneric(first, last, end);
}

// Linux XP2 RVA 0x2a07730
PotentialPark* ParkCandidates::UninitializedMoveImpl(const Entry* first, const Entry* last, Entry* out) {
    return std::copy(first, last, out);
}

// Linux XP2 RVA 0x2a07700
PotentialPark* ParkCandidates::UninitializedMoveStart(const Entry* first, const Entry* last, Entry* out) {
    return UninitializedMoveImpl(first, last, out);
}

// Linux XP2 RVA 0x2a07620
PotentialPark* ParkCandidates::UninitializedMove(const Entry* first, const Entry* last, Entry* out) {
    return UninitializedMoveStart(first, last, out);
}

// Linux XP2 RVA 0x2a075e0
Hash ParkCandidates::GetNewCapacity(Hash previous) {
    return previous ? previous * 2 : 1;
}

// Linux XP2 RVA 0x2a074e0
void ParkCandidates::DoInsertValue(Hash index, const Entry& value) {
    auto* first = entries.get();
    if (size < capacity) {
        // The in-place branch receives an interior insertion position.
        if (index >= size) throw std::out_of_range("expected an interior park position");
        const auto saved = value;
        entries[size] = entries[size - 1];
        MoveBackward(first + index, first + size - 1, first + size);
        entries[index] = saved;
    } else {
        if (index > size) throw std::out_of_range("invalid park position");
        const Hash next = GetNewCapacity(size);
        if (next <= size) throw std::length_error("park capacity overflow");
        auto expanded = std::make_unique_for_overwrite<Entry[]>(next);
        auto* at = UninitializedMove(first, first + index, expanded.get());
        *at = value;
        UninitializedMove(first + index, first + size, at + 1);
        entries = std::move(expanded);
        capacity = next;
    }
    ++size;
}

// Linux XP2 RVA 0x2a061c0
void ParkCandidates::PushBack(const Entry& value) {
    if (size < capacity) entries[size++] = value;
    else DoInsertValue(size, value);
}

}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a05c20
std::vector<Simulation::CultureOperations::Id> NationalParks::GetPossibleParks(Simulation::CultureOperations::Id player) const {
    const auto& map = world.yields.map;
    Simulation::CultureOperations::ParkCandidates candidates;
    for (Simulation::CultureOperations::Hash i = 0; i < map.GetPlotCount(); ++i) {
        const auto* base = map.GetPlot(i);
        if (!IsValidParkTile(base, player)) continue;
        const auto plots = Simulation::CultureOperations::diamond(map, base);
        if (!IsValidParkTile(plots[1], player) || !IsValidParkTile(plots[2], player)
            || !IsValidParkTile(plots[3], player)) continue;
        if (!std::ranges::all_of(plots, [&](const Simulation::CultureOperations::Plot* p) {
                return world.yields.plots.at(p->index).city_id == world.yields.plots.at(i).city_id;
            }) || !HasPassableTile(i)) continue;
        Simulation::CultureOperations::Id appeal = 0;
        for (const auto* p : plots) appeal = Simulation::CultureOperations::add(appeal, world.yields.GetAppeal(*p));
        candidates.PushBack({base->index, appeal});
    }

    Simulation::Detail::SortTourismEntries(candidates.Values(), HigherAppeal);
    std::vector<Simulation::CultureOperations::Id> accepted;
    for (const auto& candidate : candidates.Values()) {
        bool overlap = false;
        for (Simulation::CultureOperations::Id prior : accepted) {
            const auto* a = map.GetPlot(candidate.base);
            const auto* b = map.GetPlot(prior);
            if (a->GetX() == b->GetX()) {
                const auto dy = a->GetY() - b->GetY();
                if (dy == 2 || dy == -2) overlap = true;
            }
            if (!overlap && map.GetPlotDistance(candidate.base, prior) < 2) overlap = true;
        }
        if (!overlap) accepted.push_back(candidate.base);
    }
    return accepted;
}

// Linux XP2 RVA 0x2a06230
std::vector<Simulation::CultureOperations::Id> NationalParks::GetPossibleParkTiles(Simulation::CultureOperations::Id player) const {
    const auto& map = world.yields.map;
    std::vector<Simulation::CultureOperations::Id> tiles;
    for (Simulation::CultureOperations::Id base : GetPossibleParks(player))
        for (const auto* p : Simulation::CultureOperations::diamond(map, map.GetPlot(base))) tiles.push_back(p->index);
    return tiles;
}

// Linux XP2 RVA 0x2a06440
const Simulation::CultureOperations::Plot* NationalParks::GetAssociatedBaseTile(const Simulation::CultureOperations::Plot& p, Simulation::CultureOperations::Id player) const {
    const auto& map = world.yields.map;
    const auto tiles = GetPossibleParkTiles(player);
    if (std::ranges::find(tiles, p.index) == tiles.end()) return nullptr;
    for (Simulation::CultureOperations::Id base : GetPossibleParks(player)) {
        if (base == p.index) return &p;
        const auto* b = map.GetPlot(base);
        if (map.GetPlotDistance(p.index, base) == 1 &&
            (map.GetAdjacentPlot(p.location, 2) == b || map.GetAdjacentPlot(p.location, 3) == b))
            return b;
        if (b->location.x == p.location.x && b->location.y + 2 == p.location.y) return b;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a06e60
bool NationalParks::RestoreVisibility(const ParkData* park) const {
    const auto& game = world.game.grants.game;
    const auto* sight = game.visibility;
    if (!park || !sight || sight->AreVisibilityUpdateMessagesDisabled()) return true;
    const auto id = park->GetID();
    const auto& view = sight->GetVisibility(game.local_observer);
    for (Simulation::CultureOperations::Id index : park->plots) {
        const auto coord = world.yields.map.GetPlotXY(index);
        if (report) report({Simulation::CultureOperations::ParkEvent::visibility, coord, id, -1, view.GetRevealedState(coord)});
    }
    return true;
}

// Linux XP2 RVA 0x2a051f0
bool NationalParks::RestoreVisualState(const ParkData* park) const {
    if (!park || park->plots.empty()) return true;
    const auto base = world.yields.map.GetPlotXY(park->plots.front());
    const auto* sight = world.game.grants.game.visibility;
    if (base.IsValid() && sight && !sight->AreVisibilityUpdateMessagesDisabled()) {
        if (report) report({Simulation::CultureOperations::ParkEvent::created, base, park->GetID(), park->founder});
        RestoreVisibility(park);
    }
    return true;
}

// Linux XP2 RVA 0x2a04ea0
void NationalParks::DesignatePark(Simulation::CultureOperations::Id player, Simulation::PlotCoord base) {
    const auto& map = world.yields.map;
    const auto plots = Simulation::CultureOperations::diamond(map, map.GetPlot(base));
    if (std::ranges::find(plots, nullptr) != plots.end()) return;
    ParkData park;
    park.founder = player;
    park.turn = world.game.grants.game.GetCurrentGameTurn();
    for (const auto* plot : plots) {
        const auto& tile = world.yields.plots.at(plot->index);
        if (tile.IsNaturalWonder(world.yields.defs)) park.feature = tile.feature;
    }
    const auto* city = park.feature == -1 ? Simulation::CultureOperations::city_at(world, world.yields.plots.at(plots[0]->index)) : nullptr;
    if (park_name) park.name = park_name(park.feature, city);
    for (const auto* plot : plots) park.plots.push_back(plot->index);
    parks.push_back(park);
    for (Simulation::CultureOperations::Id index : park.plots) world.tiles.at(index).national_park = true;
    park_constructed.Emit(player, base);
    world.game.grants.game.GetSignals().park_constructed.Emit(player, base);
    if (constructed) constructed(player, base);
    if (!parks.empty()) RestoreVisualState(&parks.back());
}

} // namespace GameCore::Game

namespace Simulation::CultureOperations {

namespace {

template<class Matches>
void remove_matching(GameCore::Game::NationalParks& manager, Matches matches) {
    std::vector<GameCore::Game::ParkData> removed;
    auto previous = std::move(manager.parks);
    manager.parks.clear();
    for (auto& park : previous)
        (matches(park) ? removed : manager.parks).push_back(std::move(park));
    for (const auto& park : removed)
        for (Id index : park.plots) manager.world.tiles.at(index).national_park = false;
    for (const auto& park : removed) {
        const Id base = park.plots.front();
        const auto coord = manager.world.yields.map.GetPlotXY(base);
        const Id owner = manager.world.yields.plots.at(base).owner;
        if (manager.report) manager.report({ParkEvent::removed, coord, park.GetID(), owner});
        manager.park_removed.Emit(owner, coord);
        if (manager.removed) manager.removed(owner, coord);
    }
}

} // namespace

}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a05350
void NationalParks::RemoveParks(const GameCore::City::Instance& city) {
    const auto matches = [&](const ParkData& park) {
        const auto& tile = world.yields.plots.at(park.plots.front());
        return tile.owner == city.key.owner && tile.city_id == city.key.id;
    };
    for (const auto& park : parks)
        if (matches(park) && report)
            report({Simulation::CultureOperations::ParkEvent::removing, world.yields.map.GetPlotXY(park.plots.front()), park.GetID(),
                    city.key.owner});
    Simulation::CultureOperations::remove_matching(*this, matches);
}

// Linux XP2 RVA 0x2a057e0
void NationalParks::RemovePark(Simulation::CultureOperations::Id plot) {
    bool found = false;
    for (const auto& park : parks)
        for (Simulation::CultureOperations::Id index : park.plots)
            if (index == plot) {
                if (report) report({Simulation::CultureOperations::ParkEvent::removing, world.yields.map.GetPlotXY(index), park.GetID(),
                                    world.yields.plots.at(index).owner});
                found = true;
            }
    if (found) Simulation::CultureOperations::remove_matching(*this, [plot](const ParkData& park) {
        return std::ranges::find(park.plots, plot) != park.plots.end();
    });
}

void NationalParks::ChangeTourismNationalParksModifier(Simulation::CultureOperations::Id player, Simulation::CultureOperations::Id change) {
    world.game.grants.players.at(player).culture.ChangeTourismNationalParksModifier(change);
}

Simulation::CultureOperations::Id NationalParks::GetTourismNationalParksModifier(Simulation::CultureOperations::Id player) const {
    return world.game.grants.players.at(player).culture.GetTourismNationalParksModifier();
}

// Linux XP2 RVA 0x2a07090
Simulation::CultureOperations::Id NationalParks::GetTourismFromParkAt(Simulation::CultureOperations::Id index) const {
    const auto& yields = world.yields;
    Simulation::CultureOperations::Id total = 0;
    for (const auto* plot : Simulation::CultureOperations::diamond(yields.map, yields.map.GetPlot(index)))
        if (plot) total = Simulation::CultureOperations::add(total, yields.GetAppeal(*plot));
    const auto& base = yields.plots.at(index);
    if (base.owner == -1) return total;
    if (const auto* city = Simulation::CultureOperations::city_at(world, base)) {
        const auto rate = city->GetCulture().park_percent;
        if (rate > 0) total = Simulation::CultureOperations::Id(Simulation::CultureOperations::Hash(total) * Simulation::CultureOperations::Hash(Simulation::CultureOperations::add(100, rate))) / 100;
    }
    const auto factor = GetTourismNationalParksModifier(base.owner);
    return Simulation::CultureOperations::Id(std::int64_t{Simulation::CultureOperations::q8(total)} * factor / 256) >> 8;
}

// Linux XP2 RVA 0x2a06990
Simulation::CultureOperations::Id NationalParks::GetTourismFromPark(const ParkData& park) const {
    Simulation::CultureOperations::Id total = 0;
    for (Simulation::CultureOperations::Id index : park.plots)
        if (const auto* p = world.yields.map.GetPlot(index)) total = Simulation::CultureOperations::add(total, world.yields.GetAppeal(*p));
    if (total > 0 && park.founder != -1)
        total = Simulation::CultureOperations::Id(Simulation::CultureOperations::Hash(total) * Simulation::CultureOperations::Hash(GetTourismNationalParksModifier(park.founder) >> 8));
    return total;
}

// Linux XP2 RVA 0x2a06880
Simulation::CultureOperations::Id NationalParks::GetParkTourismForCity(const GameCore::City::Instance& city) const {
    Simulation::CultureOperations::Id total = 0;
    for (const auto& park : parks) {
        const auto& base = world.yields.plots.at(park.plots.front());
        if (base.owner == city.key.owner && base.city_id == city.key.id)
            total = Simulation::CultureOperations::add(total, GetTourismFromPark(park));
    }
    return total;
}

// Linux XP2 RVA 0x2a06a30
void NationalParks::RecordTourismFromParks(Simulation::CultureOperations::Id player) {
    auto& culture = world.game.grants.players.at(player).culture;
    for (const auto& park : parks) {
        const Simulation::CultureOperations::Id base = park.plots.front();
        if (world.yields.map.GetPlot(base) && world.yields.plots.at(base).owner == player)
            culture.AddTourismAtPlot(base, GetTourismFromPark(park));
    }
}

// Linux XP2 RVA 0x2a06cc0
void NationalParks::ApplyNationalParkAmenityToNearbyCities(
    Simulation::CultureOperations::Id player, const Simulation::CultureOperations::Plot& base, const GameCore::City::Instance& owner) {
    auto& cities = world.game.players.at(player).cities;
    std::vector<Simulation::WorkerCityID> candidates;
    for (const auto& [id, city] : cities)
        if (id != owner.key.id) candidates.push_back(city.key);
    Simulation::Detail::SortTourismEntries(std::span(candidates),
        [&](Simulation::WorkerCityID first, Simulation::WorkerCityID second) { return CloserCity(base, first, second); });
    Simulation::CultureOperations::Id count = 0;
    for (const auto& candidate : candidates) {
        const auto city = cities.find(candidate.id);
        if (city == cities.end()) continue;
        city->second.growth.amenities.ChangeAmenitiesFromNationalParks(1);
        if (++count >= nearby_cities) break;
    }
}

// Linux XP2 RVA 0x2a06b10
void NationalParks::ComputeParkAmenitiesForPlayer(Simulation::CultureOperations::Id player) {
    for (auto& [id, city] : world.game.players.at(player).cities)
        city.growth.amenities.national_parks = 0;
    for (const auto& park : parks) {
        const auto* base = world.yields.map.GetPlot(park.plots.front());
        if (!base) continue;
        const auto& plot = world.yields.plots.at(base->index);
        if (plot.owner != player) continue;
        if (auto* owner = Simulation::CultureOperations::city_at(world, plot)) {
            owner->growth.amenities.ChangeAmenitiesFromNationalParks(owning_amenities);
            ApplyNationalParkAmenityToNearbyCities(player, *base, *owner);
        }
    }
}

} // namespace GameCore::Game

namespace Simulation::CultureOperations {

// Linux XP2 RVA 0x2c28b70
void ChangeParkCharges(GameCore::Unit::Instance& unit, Id change, ops::Effects& effects) {
    const Id old = FormationCommands::GetParkCharges(unit);
    FormationCommands::SetParkCharges(unit, std::max(0, add(old, change)));
    if (change)
        effects.Send(unit.owner, unit.id, {ops::EventType(0xb2176dc4), 0, unit.park_charges, old});
}

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9c520
DesignatePark::DesignatePark(GameCore::Game::NationalParks& state) : BaseHandler(GetOperationHash()), parks(state) {}

// Linux XP2 RVA 0x2d9c4b0
std::unique_ptr<DesignatePark> DesignatePark::Create(GameCore::Game::NationalParks& parks) {
    return std::make_unique<DesignatePark>(parks);
}

// Linux XP2 RVA 0x2d9c480
bool DesignatePark::Register(Simulation::UnitOperations::Registry& registry, GameCore::Game::NationalParks& parks) {
    return registry.Register(Create(parks));
}

// Linux XP2 RVA 0x2d9c9b0
Simulation::CultureOperations::Hash DesignatePark::GetOperationHash() { return 0x3d7d2377; }

// Linux XP2 RVA 0x2d9c4f0
Simulation::CultureOperations::Id DesignatePark::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9c920
std::shared_ptr<Simulation::SkipTurn::Parameters> DesignatePark::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleLocation>();
}

// Linux XP2 RVA 0x2d9c830
Simulation::SkipTurn::Request DesignatePark::MakeRequest(const Simulation::UnitOperations::Registry& registry, Simulation::CultureOperations::Id x, Simulation::CultureOperations::Id y) {
    Simulation::SkipTurn::Request request;
    if (const auto* handler = registry.GetHandlerFromHash(GetOperationHash())) {
        request.runtime_id = handler->GetType();
        request.parameters = handler->MakeParameters();
        static_cast<GameCore::SharedParameters::SingleLocation&>(*request.parameters).SetAsLocation(x, y);
    }
    return request;
}

// Linux XP2 RVA 0x2d9c550
bool DesignatePark::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&,
                             std::optional<Simulation::PlotCoord>, bool visible_only) const {
    auto* unit = Simulation::CultureOperations::actor(parks.world, manager);
    if (!unit || !unit->operations.location.IsValid()) return false;
    if (Simulation::CultureOperations::Hash(unit->type) < parks.world.game.grants.types.size() &&
        Simulation::FormationCommands::GetParkCharges(*unit) <= 0) return false;
    if (visible_only) return true;
    if (!manager.unit.CanMove()) return false;
    const auto tiles = parks.GetPossibleParkTiles(unit->owner);
    const auto* p = parks.world.yields.map.GetPlot(unit->operations.location);
    return p && std::ranges::find(tiles, p->index) != tiles.end();
}

// Linux XP2 RVA 0x2d9c6c0
void DesignatePark::Start(Manager& manager, const Node& node, Simulation::SkipTurn::StartData&) const {
    if (!CanStart(manager, node, manager.operations.location, false)) return;
    auto& world = parks.world;
    auto& unit = *Simulation::CultureOperations::actor(world, manager);
    const auto* p = world.yields.map.GetPlot(unit.operations.location);
    const auto* base = parks.GetAssociatedBaseTile(*p, unit.owner);
    if (!base) throw std::logic_error("missing base for eligible park");
    manager.Send({Simulation::SkipTurn::EventType::started, hash, 0});
    parks.DesignatePark(unit.owner, base->location);
    const Simulation::CultureOperations::Id formation = Simulation::Harvest::GetFormationClass(world.game.grants, unit);
    Simulation::CultureOperations::ChangeParkCharges(unit, -1, manager.effects);
    if (formation == 2 && Simulation::FormationCommands::GetParkCharges(unit) <= 0) {
        manager.Send({Simulation::SkipTurn::EventType(0xc1300ee7), 0, 0});
        world.game.DelayedDestroy(&unit);
    } else {
        Simulation::CultureOperations::finish(world, unit);
    }
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c44fe0
RockBand::RockBand() { Reset(); }

// Linux XP2 RVA 0x2c450d0
void RockBand::Reset() {
    max_level = max_promotions = false;
    level = 1;
    sales = loyalty = range = range_percent = convert = peace = 0;
    yields.clear();
    concerts.clear();
    levels = {};
    tourism = {};
}

// Linux XP2 RVA 0x2c451f0
void RockBand::Initialize(Experience& xp) {
    experience = &xp;
    Reset();
}

// Linux XP2 RVA 0x2808190
Simulation::CultureOperations::Id RockBand::GetLevel() const { return level; }

// Linux XP2 RVA 0x28081a0
bool RockBand::IsMaxLevel() const { return max_level; }

// Linux XP2 RVA 0x28081b0
bool RockBand::IsMaxPromotions() const { return max_promotions; }

// Linux XP2 RVA 0x2c45230
Simulation::CultureOperations::Id RockBand::GetAlbumSales(Simulation::CultureOperations::Id owner, const Simulation::Initialization::StartingGrants& grants) const {
    if (owner == -1) return sales;
    return Simulation::CultureOperations::add(sales, grants.players.at(owner).GetRockBandAlbumSalesModifier());
}

// Linux XP2 RVA 0x2bf3c80
void RockBand::ChangeAlbumSales(Simulation::CultureOperations::Id delta) { sales = Simulation::CultureOperations::add(sales, delta); }

// Linux XP2 RVA 0x2bf3cc0
void RockBand::ChangeLevel(Simulation::CultureOperations::Id delta) { level = Simulation::CultureOperations::add(level, delta); }

// Linux XP2 RVA 0x2bf3cd0
void RockBand::ChangeMaxLevel(bool value) { max_level = value; }

// Linux XP2 RVA 0x2bf3db0
void RockBand::ChangeMaxPromotions(bool value) { max_promotions = value; }

// Linux XP2 RVA 0x2bf3ce0
Simulation::CultureOperations::Id RockBand::GetPostTourismBombForeignLoyalty() const { return loyalty; }

// Linux XP2 RVA 0x2bf3cf0
Simulation::CultureOperations::Id RockBand::GetModifiedTourismBombPlayerRange() const { return range; }

// Linux XP2 RVA 0x2bf3d00
Simulation::CultureOperations::Id RockBand::GetModifiedTourismBombValueAtRange() const { return range_percent; }

// Linux XP2 RVA 0x2dca8f0
Simulation::CultureOperations::Id RockBand::GetModifiedTourismBombValueTargetPeace() const { return peace; }

// Linux XP2 RVA 0x2bf3d20
Simulation::CultureOperations::Id RockBand::GetModifiedYieldPerTourismBomb(Simulation::CultureOperations::Id yield) const { return Simulation::CultureOperations::lookup(yields, yield); }

// Linux XP2 RVA 0x2bf3d10
bool RockBand::IsTourismBombConvertCity() const { return convert > 0; }

// Linux XP2 RVA 0x2bf3d80
Simulation::CultureOperations::Id RockBand::GetModifiedRockbandLevelDistrict(Simulation::CultureOperations::Id district) const {
    return Simulation::CultureOperations::lookup(levels.districts, district);
}

// Linux XP2 RVA 0x203f000
Simulation::CultureOperations::Id RockBand::GetModifiedRockbandLevelImprovement(Simulation::CultureOperations::Id improvement) const {
    return Simulation::CultureOperations::lookup(levels.improvements, improvement);
}

// Linux XP2 RVA 0x203f030
Simulation::CultureOperations::Id RockBand::GetModifiedRockbandLevelNationaPark() const { return levels.national_park; }

// Linux XP2 RVA 0x203f040
Simulation::CultureOperations::Id RockBand::GetModifiedRockbandLevelNaturalWonder() const { return levels.natural_wonder; }

// Linux XP2 RVA 0x203efd0
Simulation::CultureOperations::Id RockBand::GetModifiedTourismBombValueDistrict(Simulation::CultureOperations::Id district) const {
    return Simulation::CultureOperations::lookup(tourism.districts, district);
}

// Linux XP2 RVA 0x2bf3ba0
Simulation::CultureOperations::Id RockBand::GetModifiedTourismBombValueImprovement(Simulation::CultureOperations::Id improvement) const {
    return Simulation::CultureOperations::lookup(tourism.improvements, improvement);
}

// Linux XP2 RVA 0x2bf3bc0
Simulation::CultureOperations::Id RockBand::GetModifiedTourismBombValueNationalPark() const { return tourism.national_park; }

// Linux XP2 RVA 0x2bf3bd0
Simulation::CultureOperations::Id RockBand::GetModifiedTourismBombValueNaturalWonder() const { return tourism.natural_wonder; }

// Linux XP2 RVA 0x242cb90
void RockBand::ChangeModifiedRockbandLevelDistrict(Simulation::CultureOperations::Id district, Simulation::CultureOperations::Id delta) {
    auto& value = levels.districts[district];
    value = Simulation::CultureOperations::add(value, delta);
}

// Linux XP2 RVA 0x242cbc0
void RockBand::ChangeModifiedRockbandLevelImprovement(Simulation::CultureOperations::Id improvement, Simulation::CultureOperations::Id delta) {
    auto& value = levels.improvements[improvement];
    value = Simulation::CultureOperations::add(value, delta);
}

// Linux XP2 RVA 0x242cbf0
void RockBand::ChangeModifiedRockbandLevelNationalPark(Simulation::CultureOperations::Id delta) {
    levels.national_park = Simulation::CultureOperations::add(levels.national_park, delta);
}

// Linux XP2 RVA 0x242cc10
void RockBand::ChangeModifiedRockbandLevelNaturalWonder(Simulation::CultureOperations::Id delta) {
    levels.natural_wonder = Simulation::CultureOperations::add(levels.natural_wonder, delta);
}

// Linux XP2 RVA 0x242cd00
void RockBand::ChangeModifiedTourismBombValueDistrict(Simulation::CultureOperations::Id district, Simulation::CultureOperations::Id delta) {
    auto& value = tourism.districts[district];
    value = Simulation::CultureOperations::add(value, delta);
}

// Linux XP2 RVA 0x242cda0
void RockBand::ChangeModifiedTourismBombValueImprovement(Simulation::CultureOperations::Id improvement, Simulation::CultureOperations::Id delta) {
    auto& value = tourism.improvements[improvement];
    value = Simulation::CultureOperations::add(value, delta);
}

// Linux XP2 RVA 0x242cd30
void RockBand::ChangeModifiedTourismBombValueNationalPark(Simulation::CultureOperations::Id delta) {
    tourism.national_park = Simulation::CultureOperations::add(tourism.national_park, delta);
}

// Linux XP2 RVA 0x242cd50
void RockBand::ChangeModifiedTourismBombValueNaturalWonder(Simulation::CultureOperations::Id delta) {
    tourism.natural_wonder = Simulation::CultureOperations::add(tourism.natural_wonder, delta);
}

// Linux XP2 RVA 0x242cc30
void RockBand::ChangeModifiedTourismBombValueTargetPeace(Simulation::CultureOperations::Id delta) { peace = Simulation::CultureOperations::add(peace, delta); }

// Linux XP2 RVA 0x242cd70
void RockBand::ChangeModifiedTourismBombPlayerRange(Simulation::CultureOperations::Id delta) { range = Simulation::CultureOperations::add(range, delta); }

// Linux XP2 RVA 0x242cd80
void RockBand::ChangeModifiedTourismBombValueAtRange(Simulation::CultureOperations::Id delta) {
    range_percent = Simulation::CultureOperations::add(range_percent, delta);
}

// Linux XP2 RVA 0x242cfc0
void RockBand::ChangePostTourismBombForeignLoyalty(Simulation::CultureOperations::Id delta) { loyalty = Simulation::CultureOperations::add(loyalty, delta); }

// Linux XP2 RVA 0x242d080
void RockBand::ChangeModifiedYieldPerTourismBomb(Simulation::CultureOperations::Id yield, Simulation::CultureOperations::Id delta) {
    auto& value = yields[yield];
    value = Simulation::CultureOperations::add(value, delta);
}

// Linux XP2 RVA 0x242ccd0
void RockBand::AddTourismBombCityConvertCity() { convert = Simulation::CultureOperations::add(convert, 1); }

// Linux XP2 RVA 0x242cce0
void RockBand::RemoveTourismBombCityConvertCity() { convert = Simulation::CultureOperations::add(convert, -1); }

// Linux XP2 RVA 0x2c45280
void RockBand::AddConcertPlot(Simulation::CultureOperations::Id plot) { concerts.push_back(plot); }

// Linux XP2 RVA 0x2c452a0
bool RockBand::GetRockBandPlayedAtPlot(Simulation::CultureOperations::Id plot) const {
    return std::ranges::find(concerts, plot) != concerts.end();
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x26b1000
GameCore::Unit::Movement::PlotEntry::PlotEntry(int plot) : index(plot) {}

namespace Simulation::CultureOperations {

// Linux XP2 RVA 0x203efc0
const GameCore::Unit::RockBand& Tourism::GetRockBand(const GameCore::Unit::Instance& unit) const {
    return bands.at({unit.owner, unit.id});
}

// Linux XP2 RVA 0x242cb80
GameCore::Unit::RockBand& Tourism::EditRockBand(const GameCore::Unit::Instance& unit) {
    return bands.at({unit.owner, unit.id});
}

// Linux XP2 RVA 0x2c45410
void Tourism::VisitActivationPlot(const GameCore::Unit::Instance& unit, const GameCore::Map::Player::Visibility::Instance& sight,
                                  const Plot* plot, std::vector<ActivationPlot>& out) const {
    if (!plot || !sight.IsRevealed(plot->location)) return;
    Requirement result;
    if (CanTourismBomb(plot, &unit, result)) out.emplace_back(plot->index);
}

// Linux XP2 RVA 0x2c45310
void Tourism::GetActivationPlots(const GameCore::Unit::Instance& unit, std::vector<ActivationPlot>& out,
                                 Id radius) const {
    out.clear();
    const auto& map = parks.world.yields.map;
    const auto* visibility = parks.world.game.grants.game.visibility;
    if (!visibility) throw std::logic_error("concert search requires player visibility");
    const auto& sight = visibility->GetVisibility(unit.owner);
    const auto visit = [&](const Plot* plot) { VisitActivationPlot(unit, sight, plot, out); };
    if (radius == -1) {
        for (Id i = 0; i < Id(map.GetPlotCount()); ++i) visit(map.GetPlot(i));
    } else {
        const auto* center = map.GetPlot(unit.operations.location);
        if (!center) throw std::logic_error("local concert search requires a placed unit");
        map.IterateNeighbors(center, Hash(radius), visit);
    }
}

// Linux XP2 RVA 0x2bf2450
bool Tourism::CanEverTourismBomb(const GameCore::Unit::Instance* unit) const {
    if (!unit) return false;
    const auto* type = parks.world.game.grants.FindUnitDefinition(unit->type);
    if (!type) return false;
    const auto it = units.find(type->hash);
    return it != units.end() && it->second.possible;
}

// Linux XP2 RVA 0x2bf24c0
bool Tourism::CanTourismBomb(const Plot* p, const GameCore::Unit::Instance* unit, Requirement& result) const {
    result = Requirement::hidden;
    if (!p || !unit) return false;
    auto& world = parks.world;
    const auto& grants = world.game.grants;
    const auto& plot = world.yields.plots.at(p->index);
    if (plot.IsCity(world.yields.defs) || plot.impassable || Hash(unit->type) >= grants.types.size()
        || !grants.IsValidLocation(*unit, p->location, 0, nullptr, INT32_MAX)
        || !CanEverTourismBomb(unit)) return false;
    if (!(has_name ? has_name(*unit) : unit->citizen_name != -1)) {
        result = Requirement::unnamed;
        return false;
    }
    if (plot.owner == -1 || plot.owner == unit->owner || !grants.game.IsMajor(plot.owner)) {
        result = Requirement::territory;
        return false;
    }
    const auto& band = GetRockBand(*unit);
    if (band.GetRockBandPlayedAtPlot(p->index)) {
        result = Requirement::played;
        return false;
    }
    result = Requirement::venue;
    const auto* city = city_at(world, plot);
    if (!city) return false;
    std::vector<Id> here;
    // XP2 queries the same location twice. Each call clears the destination.
    (void)world.yields.GetBuildingsAtLocation(city->buildings, p->index, here);
    (void)world.yields.GetBuildingsAtLocation(city->buildings, p->index, here);
    const Id improvement = plot.GetImprovementType();
    if (std::ranges::any_of(here, [&](Id building) {
            return !city->buildings.IsPillaged(building) && GetTourismBombValueBuilding(building) > 0;
        }) || (plot.IsDistrictComplete() && !plot.IsDistrictPillaged()
               && band.GetModifiedTourismBombValueDistrict(plot.GetDistrictType()) > 0)
        || (improvement != -1 && !plot.IsImprovementPillaged()
            && band.GetModifiedTourismBombValueImprovement(improvement) > 0)
        || (parks.IsNationalPark(p->location) && band.GetModifiedTourismBombValueNationalPark() > 0)
        || (plot.IsNaturalWonder(world.yields.defs) && band.GetModifiedTourismBombValueNaturalWonder() > 0)
        || (!plot.IsDistrictPillaged() && world.yields.IsWonderComplete(plot)
            && GetTourismBombValueWonders() > 0)) {
        result = Requirement::eligible;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bf28a0
Id Tourism::GetTourismBombValueBuilding(Id building) const {
    const auto& definitions = parks.world.yields.defs.buildings;
    if (Hash(building) < definitions.size()) return lookup(buildings, definitions[building].hash);
    const auto it = std::ranges::find(definitions, Hash(building), &PlotYield::Building::hash);
    return it == definitions.end() ? 0 : lookup(buildings, it->hash);
}

// Linux XP2 RVA 0x2bf2900
Id Tourism::GetTourismBombValueWonders() const { return wonder_value; }

// Linux XP2 RVA 0x2bf2910
Id Tourism::GetTourismBombValue(const Plot* p, const GameCore::Unit::Instance* unit) const {
    if (!p || !CanEverTourismBomb(unit)) return 0;
    auto& world = parks.world;
    const auto* type = world.game.grants.FindUnitDefinition(unit->type);
    Id value = units.at(type->hash).tourism;
    const auto& plot = world.yields.plots.at(p->index);
    const auto* city = city_at(world, plot);
    if (!city) return value;
    const auto& band = GetRockBand(*unit);
    std::vector<Id> here;
    (void)world.yields.GetBuildingsAtLocation(city->buildings, p->index, here);
    // Only admission excludes pillaged buildings and completed pillaged districts.
    for (Id building : here) value = add(value, GetTourismBombValueBuilding(building));
    if (plot.IsDistrictComplete())
        value = add(value, band.GetModifiedTourismBombValueDistrict(plot.GetDistrictType()));
    if (plot.GetImprovementType() != -1 && !plot.IsImprovementPillaged())
        value = add(value, band.GetModifiedTourismBombValueImprovement(plot.GetImprovementType()));
    if (parks.IsNationalPark(p->location)) value = add(value, band.GetModifiedTourismBombValueNationalPark());
    if (plot.IsNaturalWonder(world.yields.defs))
        value = add(value, band.GetModifiedTourismBombValueNaturalWonder());
    if (!plot.IsDistrictPillaged() && world.yields.IsWonderComplete(plot))
        value = add(value, GetTourismBombValueWonders());
    return value;
}

// Linux XP2 RVA 0x2bf3aa0
Id Tourism::CalculateLevel(const GameCore::Unit::Instance& unit, PlotCoord location) const {
    const auto& yields = parks.world.yields;
    const auto* p = yields.map.GetPlot(location);
    if (!p) throw std::invalid_argument("missing concert plot");
    const auto& plot = yields.plots.at(p->index);
    const auto& band = GetRockBand(unit);
    Id level = band.GetLevel();
    if (plot.GetDistrictType() != -1)
        level = add(level, band.GetModifiedRockbandLevelDistrict(plot.GetDistrictType()));
    if (plot.GetImprovementType() != -1)
        level = add(level, band.GetModifiedRockbandLevelImprovement(plot.GetImprovementType()));
    if (parks.IsNationalPark(location)) level = add(level, band.GetModifiedRockbandLevelNationaPark());
    if (plot.IsNaturalWonder(yields.defs)) level = add(level, band.GetModifiedRockbandLevelNaturalWonder());
    return level;
}

// Linux XP2 RVA 0x2bf3a30
Id Tourism::ComputeDieRollModifier(const GameCore::Unit::Instance& unit, PlotCoord location) const {
    if (!parks.world.yields.map.GetPlot(unit.operations.location)) return 0;
    return add(CalculateLevel(unit, location), -1);
}

// Linux XP2 RVA 0x2bf3a70
Id Tourism::GetNumRollsForResult(Id low, Id high) {
    static constexpr auto counts = [] {
        std::array<Id, 19> rolls{};
        for (Id a = 1; a <= 6; ++a)
            for (Id b = 1; b <= 6; ++b)
                for (Id c = 1; c <= 6; ++c) ++rolls[a + b + c];
        return rolls;
    }();
    Id count = 0;
    for (Id i = low; i <= high; ++i) count += counts.at(i);
    return count;
}

// Linux XP2 RVA 0x2bf37a0
std::vector<Id> Tourism::GetResultsArray(const GameCore::Unit::Instance& unit, PlotCoord location) const {
    const Id count = Id(results.size());
    std::vector<Id> weights(count);
    Id previous = 19;
    for (Id i = 0; i < count; ++i) {
        const Id modifier = ComputeDieRollModifier(unit, location);
        const Id threshold = Id(Hash(results[i].base_probability) - Hash(modifier));
        const Id high = previous - 1;
        const Id low = std::max(count + 2 - i, std::min(threshold, high));
        weights[i] = GetNumRollsForResult(low, high);
        previous = low;
    }
    return weights;
}

// Linux XP2 RVA 0x2bf38d0
Id Tourism::GetProbabilityUnitDies(const GameCore::Unit::Instance& unit, PlotCoord location) const {
    const auto weights = GetResultsArray(unit, location);
    Id surviving = 0;
    for (std::size_t i = 0; i < weights.size(); ++i)
        if (!results[i].dies) surviving += weights[i];
    return (q8(100) - (q8(surviving) / 216) * 100) >> 8;
}

// Linux XP2 RVA 0x2bf3690
Id Tourism::GetConcertResult(const GameCore::Unit::Instance& unit) const {
    const auto weights = GetResultsArray(unit, unit.operations.location);
    World::EventChoices choices;
    for (std::size_t i = 0; i < weights.size(); ++i)
        choices.weights.push_back({Id(i), weights[i]});
    return choices.ChooseByWeight(parks.world.game.grants.game.gameplay);
}

// Linux XP2 RVA 0x2bf3670
Id Tourism::CalculateTourismBonusYield(Id tourism, Id percent) {
    return Id(Hash(tourism) * (Hash(percent) + 100)) / 100;
}

// Linux XP2 RVA 0x2bf3600
void Tourism::LevelUpRockBand(GameCore::Unit::Instance& unit) {
    auto& band = EditRockBand(unit);
    auto* xp = band.experience;
    if (!xp || &xp->unit != &unit) throw std::logic_error("missing rock band experience");
    if (xp->GetLevel() < max_promotions) xp->ChangeExperience(xp->GetExperienceForNextLevel());
    else band.ChangeMaxPromotions(true);
}

namespace {

void award_tourism(Tourism& rules, Id owner, Id target, Id amount) {
    const auto& players = rules.players(owner);
    const auto other = std::ranges::find(players.alive_majors, target, &Simulation::Civics::Major::id);
    auto& grants = rules.parks.world.game.grants;
    auto& culture = grants.players.at(owner).culture;
    if (other == players.alive_majors.end() || &players.owner.culture != &culture)
        throw std::logic_error("concert requires the live tourism roster");
    culture.ChangeTourismOn(target, q8(amount));
    culture.RecomputeTourismOn(grants.civics, players, *other);
}

} // namespace

// Linux XP2 RVA 0x2bf2b90
void Tourism::ResolveAdditionalTourismBombEffects(Id result, GameCore::Unit::Instance& unit,
                                                   PlotCoord location, Id amount, ops::Effects* reports) {
    auto& world = parks.world;
    const auto& map = world.yields.map;
    const auto* p = map.GetPlot(unit.operations.location);
    if (Hash(result) >= results.size() || !p) return;
    const auto& row = results[result];
    auto& band = EditRockBand(unit);
    if (row.sales > 0) band.ChangeAlbumSales(row.sales);
    if (row.extra_promotion) LevelUpRockBand(unit);
    if (row.gains_level) {
        if (band.GetLevel() < max_level) band.ChangeLevel(1);
        else band.ChangeMaxLevel(true);
    }
    const auto& plot = world.yields.plots.at(p->index);
    auto& grants = world.game.grants;
    const auto& game = grants.game;
    if (const Id loyalty = band.GetPostTourismBombForeignLoyalty()) {
        if (auto* city = city_at(world, plot)) {
            if (!world.game.identities) throw std::logic_error("missing concert loyalty context");
            city->identity.ChangeLoyalty(*world.game.identities, q8(loyalty));
            if (reports && game.visibility &&
                GetLocalPlayerVisibility(game, *game.visibility).IsVisible(unit.operations.location))
                reports->Send(unit.owner, unit.id,
                              {ops::EventType(0x45b517d6), 0, loyalty, {}, unit.operations.location});
        }
    }
    const Id range = band.GetModifiedTourismBombPlayerRange();
    const Id percent_at_range = band.GetModifiedTourismBombValueAtRange();
    if (range > 0) {
        const Id bonus = CalculateTourismBonusYield(amount, percent_at_range);
        for (const auto& other : players(unit.owner).alive_majors) {
            if (other.id == unit.owner || other.id == plot.owner) continue;
            const auto it = world.game.players.find(other.id);
            if (it == world.game.players.end()) continue;
            for (const auto& [id, city] : it->second.cities) {
                if (map.GetPlotDistance(map.GetPlotIndex(location), map.GetPlotIndex(city.identity.location))
                    <= range) {
                    award_tourism(*this, unit.owner, other.id, bonus);
                    break;
                }
            }
        }
    }
    if (band.IsTourismBombConvertCity() && unit.owner != -1) {
        if (auto* city = city_at(world, plot)) {
            auto& religions = world.game.religions;
            const auto& religion = grants.players.at(unit.owner).religion;
            if (religion.HasCreatedReligion(religions)) {
                const auto type = religion.GetReligionTypeCreated(religions);
                if (type != city->faith.GetMajorityReligion())
                    city->faith.AddReligiousPressure(type, city->faith.PressureNeededForMajority(type),
                                                     -1, religions);
            }
        }
    }
    const auto& types = world.yields.defs.types;
    // XP2 reads these two entries but awards neither.
    (void)band.GetModifiedYieldPerTourismBomb(types.production);
    (void)band.GetModifiedYieldPerTourismBomb(types.food);
    for (Id yield : {types.culture, types.faith, types.gold, types.science}) {
        const Id percent = band.GetModifiedYieldPerTourismBomb(yield);
        if (!percent) continue;
        const Id bonus = CalculateTourismBonusYield(amount, percent);
        grants.GrantYield(unit.owner, yield, q8(bonus), types);
        if (reports && bonus > 0 && (game.local_observer == unit.owner || game.local_observer == 1000))
            reports->Send(unit.owner, unit.id,
                          {ops::EventType(0x45b517d6), Hash(yield), bonus, {}, unit.operations.location});
    }
}

}

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc9fb0
TourismBomb::TourismBomb(Simulation::CultureOperations::Tourism& tourism) : GameCore::Unit::Operations::BaseHandler(GetOperationHash()), rules(tourism) {}

// Linux XP2 RVA 0x2dc9f40
std::unique_ptr<TourismBomb> TourismBomb::Create(Simulation::CultureOperations::Tourism& rules) {
    return std::make_unique<TourismBomb>(rules);
}

// Linux XP2 RVA 0x2dc9f10
bool TourismBomb::Register(Simulation::UnitOperations::Registry& registry, Simulation::CultureOperations::Tourism& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2dca8d0
Simulation::CultureOperations::Hash TourismBomb::GetOperationHash() { return 0x852ce4df; }

// Linux XP2 RVA 0x2dc9f80
Simulation::CultureOperations::Id TourismBomb::GetOperationType(const Simulation::UnitOperations::Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dca760
std::shared_ptr<Simulation::SkipTurn::Parameters> TourismBomb::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleLocation>();
}

// Linux XP2 RVA 0x2dca7f0
Simulation::SkipTurn::Request TourismBomb::MakeRequest(const Simulation::UnitOperations::Registry& registry, Simulation::PlotCoord location) {
    Simulation::SkipTurn::Request request;
    if (const auto* handler = registry.GetHandlerFromHash(GetOperationHash())) {
        request.runtime_id = GetOperationType(registry);
        request.parameters = handler->MakeParameters();
        static_cast<GameCore::SharedParameters::SingleLocation&>(*request.parameters).SetAsLocation(location.x, location.y);
    }
    return request;
}

// Linux XP2 RVA 0x2dc9fe0
bool TourismBomb::CanStart(const GameCore::Unit::Operations::Manager& manager, const Simulation::SkipTurn::Operation& request,
                           std::optional<Simulation::PlotCoord> location, bool visible_only) const {
    const auto* unit = Simulation::CultureOperations::actor(rules.parks.world, manager);
    if (!rules.CanEverTourismBomb(unit)) return false;
    if (request.parameters && request.parameters->target.IsValid()
        && request.parameters->target != unit->operations.location) return false;
    if (!manager.unit.CanMove()) return false;
    const auto* p = location ? rules.parks.world.yields.map.GetPlot(*location) : nullptr;
    if (preview && p) {
        preview->death_percent = rules.GetProbabilityUnitDies(*unit, p->location);
        preview->tourism = rules.GetTourismBombValue(p, unit);
    }
    Simulation::CultureOperations::Requirement result;
    const bool legal = rules.CanTourismBomb(p, unit, result);
    const bool allowed = legal || (visible_only && result != Simulation::CultureOperations::Requirement::hidden);
    if (preview) preview->result = allowed ? Simulation::CultureOperations::Requirement::eligible : result;
    return allowed;
}

// Linux XP2 RVA 0x2dca2a0
void TourismBomb::Start(GameCore::Unit::Operations::Manager& manager, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData& data) const {
    auto& world = rules.parks.world;
    auto* unit = Simulation::CultureOperations::actor(world, manager);
    if (!rules.CanEverTourismBomb(unit)) {
        data.remove = true;
        return;
    }
    auto& game = world.game.grants.game;
    const bool visible = Simulation::CultureOperations::ReportStart(manager, *unit, game, game.visibility, hash, 0x47cab1cd);
    if (visible) manager.Send({Simulation::SkipTurn::EventType(0xe9615c9b), 0, {}, {}, unit->operations.location});
    const auto* p = world.yields.map.GetPlot(unit->operations.location);
    const Simulation::CultureOperations::Id target = p ? world.yields.plots.at(p->index).owner : -1;
    if (target == -1 || !world.game.grants.FindUnitDefinition(unit->type)) {
        data.remove = true;
        return;
    }
    const Simulation::CultureOperations::Id value = rules.GetTourismBombValue(p, unit);
    const Simulation::CultureOperations::Id result = rules.GetConcertResult(*unit);
    if (Simulation::CultureOperations::Hash(result) < rules.results.size()) {
        const auto& row = rules.results[result];
        const auto& band = rules.GetRockBand(*unit);
        const Simulation::CultureOperations::Id sales = band.GetAlbumSales(unit->owner, world.game.grants);
        Simulation::CultureOperations::Id amount = Simulation::CultureOperations::Tourism::CalculateTourismBonusYield(value, Simulation::CultureOperations::add(sales, row.tourism_percent));
        const Simulation::CultureOperations::Id peace = band.GetModifiedTourismBombValueTargetPeace();
        if (peace && !rules.at_war_with_major(target))
            amount = Simulation::CultureOperations::Tourism::CalculateTourismBonusYield(amount, peace);
        Simulation::CultureOperations::award_tourism(rules, unit->owner, target, amount);
        rules.EditRockBand(*unit).AddConcertPlot(p->index);
        rules.ResolveAdditionalTourismBombEffects(result, *unit, unit->operations.location, amount,
                                                   &manager.effects);
        if (visible) {
            manager.Send({Simulation::SkipTurn::EventType(0x90cac3df), 0, result, amount, unit->operations.location});
            if (unit->owner != game.processor.local_player)
                manager.Send({Simulation::SkipTurn::EventType(0x45b517d6), 0, amount, {}, unit->operations.location});
        }
        if (game.game_attached) {
            game.GetSignals().unit_tourism_bomb.Emit(unit, unit->operations.location, amount, result);
            if (rules.performed) rules.performed(*unit, unit->operations.location, amount, result);
        }
        if (row.dies) rules.lifetime.Kill(unit, true, -1);
        else Simulation::CultureOperations::finish(world, *unit);
    }
    data.action = true;
    data.remove = true;
}

} // namespace GameCore::Unit::Operations::XP2

namespace Simulation::CultureOperations {

GameCore::Game::NationalParks& Tourism::SharedParks() const {
    if (&lifetime.world != &parks.world.game)
        throw std::invalid_argument("culture operations require a shared city and unit world");
    return parks;
}

void RegisterAvailable(Registry& registry, Tourism& rules) {
    GameCore::Unit::Operations::DesignatePark::Register(registry, rules.SharedParks());
    GameCore::Unit::Operations::XP2::TourismBomb::Register(registry, rules);
}

} // namespace Simulation::CultureOperations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9c9f0
GameCore::SharedParameters::SingleLocation* DesignatePark::EditParameters(Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<GameCore::SharedParameters::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2d9ca00
const GameCore::SharedParameters::SingleLocation* DesignatePark::GetParameters(const Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<const GameCore::SharedParameters::SingleLocation*>(parameters);
}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dca9c0
GameCore::SharedParameters::SingleLocation* TourismBomb::EditParameters(Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<GameCore::SharedParameters::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2dca9d0
const GameCore::SharedParameters::SingleLocation* TourismBomb::GetParameters(const Simulation::SkipTurn::Parameters* parameters) {
    return static_cast<const GameCore::SharedParameters::SingleLocation*>(parameters);
}

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Game {

// XP2 pending 0x2a04bf0
void NationalParks::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2a04bf0: push   r15
    0x2a04bf2: push   r14
    0x2a04bf4: push   r12
    0x2a04bf6: push   rbx
    0x2a04bf7: sub    rsp,0x38
    0x2a04bfb: mov    rbx,rsi
    0x2a04bfe: mov    r14,rdi
    0x2a04c01: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2a04c06: mov    r15,rax
    0x2a04c09: mov    r12,rsp
    0x2a04c0c: mov    rdi,r12
    0x2a04c0f: mov    rsi,rbx
    0x2a04c12: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x2a04c17: mov    rdi,r15
    0x2a04c1a: mov    rsi,r14
    0x2a04c1d: mov    rdx,r12
    0x2a04c20: call   1eac6d0 <GameCore::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x2a04c25: mov    rcx,QWORD PTR [rip+0x11109b4]        # 3b155e0 <GameCore::Game::NationalParks::ms_uiComponentIndex-0xeae80>
    0x2a04c2c: mov    DWORD PTR [rcx],eax
    0x2a04c2e: mov    rdi,rsp
    0x2a04c31: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2a04c36: mov    rdi,r14
    0x2a04c39: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2a04c3e: mov    rcx,QWORD PTR [rip+0x110ac43]        # 3b0f888 <GameCore::Game::NationalParks::ms_uiComponentID-0xf6220>
    0x2a04c45: mov    DWORD PTR [rcx],eax
    0x2a04c47: add    rsp,0x38
    0x2a04c4b: pop    rbx
    0x2a04c4c: pop    r12
    0x2a04c4e: pop    r14
    0x2a04c50: pop    r15
    0x2a04c52: ret
    0x2a04c53: mov    rbx,rax
    0x2a04c56: mov    rdi,rsp
    0x2a04c59: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2a04c5e: mov    rdi,rbx
    0x2a04c61: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2a04bf0);
}

// XP2 pending 0x2a04de0
// XP2 pending 0x2a04e10
void NationalParks::Destruct() {
    /* XP2 assembly
    0x2a04de0: push   rbx
    0x2a04de1: mov    rbx,rdi
    0x2a04de4: mov    rax,QWORD PTR [rip+0x110de35]        # 3b12c20 <vtable for GameCore::Game::NationalParks+0x3f920>
    0x2a04deb: add    rax,0x10
    0x2a04def: mov    QWORD PTR [rbx],rax
    0x2a04df2: lea    rdi,[rbx+0xb0]
    0x2a04df9: call   1e0a320 <FAutoVariable<eastl::vector<GameCore::Game::ParkData, eastl::allocator>, GameCore::Game::NationalParks>::~FAutoVariable()@plt>
    0x2a04dfe: lea    rdi,[rbx+0x18]
    0x2a04e02: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a04e07: mov    rdi,rbx
    0x2a04e0a: pop    rbx
    0x2a04e0b: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2a04e10: push   rbx
    0x2a04e11: mov    rbx,rdi
    0x2a04e14: call   1e0c1d0 <GameCore::Game::NationalParks::~NationalParks()@plt>
    0x2a04e19: mov    rdi,rbx
    0x2a04e1c: pop    rbx
    0x2a04e1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2a04de0);
}

// XP2 pending 0x2a06ff0
bool NationalParks::RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x2a06ff0: push   r15
    0x2a06ff2: push   r14
    0x2a06ff4: push   rbx
    0x2a06ff5: mov    r14,rdi
    0x2a06ff8: test   esi,esi
    0x2a06ffa: jne    2a07034
    0x2a06ffc: lea    r15,[r14+0xc0]
    0x2a07003: mov    rdi,r15
    0x2a07006: call   1f9dd60 <eastl::vector<GameCore::Game::ParkData, eastl::allocator>::begin() const@plt>
    0x2a0700b: mov    rbx,rax
    0x2a0700e: mov    rdi,r15
    0x2a07011: call   1e1c700 <eastl::vector<GameCore::Game::ParkData, eastl::allocator>::end() const@plt>
    0x2a07016: mov    r15,rax
    0x2a07019: cmp    rbx,r15
    0x2a0701c: je     2a07034
    0x2a0701e: xchg   ax,ax
    0x2a07020: mov    rdi,r14
    0x2a07023: mov    rsi,rbx
    0x2a07026: call   1f75330 <GameCore::Game::NationalParks::RestoreVisualState(GameCore::Game::ParkData const*)@plt>
    0x2a0702b: add    rbx,0x30
    0x2a0702f: cmp    r15,rbx
    0x2a07032: jne    2a07020
    0x2a07034: mov    al,0x1
    0x2a07036: pop    rbx
    0x2a07037: pop    r14
    0x2a07039: pop    r15
    0x2a0703b: ret
    */
    ::xp2::unimplemented(0x2a06ff0);
}

// XP2 pending 0x2a07040
bool NationalParks::RestoreVisibility() {
    /* XP2 assembly
    0x2a07040: push   r14
    0x2a07042: push   rbx
    0x2a07043: push   rax
    0x2a07044: mov    r14,rdi
    0x2a07047: add    r14,0xc0
    0x2a0704e: mov    rdi,r14
    0x2a07051: call   1f9dd60 <eastl::vector<GameCore::Game::ParkData, eastl::allocator>::begin() const@plt>
    0x2a07056: mov    rbx,rax
    0x2a07059: mov    rdi,r14
    0x2a0705c: call   1e1c700 <eastl::vector<GameCore::Game::ParkData, eastl::allocator>::end() const@plt>
    0x2a07061: mov    r14,rax
    0x2a07064: cmp    rbx,r14
    0x2a07067: je     2a07081
    0x2a07069: nop    DWORD PTR [rax+0x0]
    0x2a07070: mov    rsi,rbx
    0x2a07073: call   1f14180 <GameCore::Game::NationalParks::RestoreVisibility(GameCore::Game::ParkData const*)@plt>
    0x2a07078: add    rbx,0x30
    0x2a0707c: cmp    r14,rbx
    0x2a0707f: jne    2a07070
    0x2a07081: mov    al,0x1
    0x2a07083: add    rsp,0x8
    0x2a07087: pop    rbx
    0x2a07088: pop    r14
    0x2a0708a: ret
    */
    ::xp2::unimplemented(0x2a07040);
}

// XP2 pending 0x2a07260
void NationalParks::GetCitiesToReceiveExtraAmeneties(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * parkPlot, const GameCore::City::Instance * parkCity, std::vector<GameCore::City::Instance *> & cities) const {
    /* XP2 assembly
    0x2a07260: push   rbp
    0x2a07261: push   r15
    0x2a07263: push   r14
    0x2a07265: push   r13
    0x2a07267: push   r12
    0x2a07269: push   rbx
    0x2a0726a: sub    rsp,0x58
    0x2a0726e: mov    r14,r8
    0x2a07271: mov    r12,rcx
    0x2a07274: mov    QWORD PTR [rsp+0x28],rdx
    0x2a07279: mov    ebx,esi
    0x2a0727b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a07280: mov    QWORD PTR [rsp+0x20],rax
    0x2a07285: mov    edi,ebx
    0x2a07287: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a0728c: mov    rbx,rax
    0x2a0728f: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2a07294: mov    rdi,rax
    0x2a07297: call   1e966a0 <GameCore::Game::GlobalParameters::NATIONAL_PARK_NUM_OTHER_AMENITY_CITIES() const@plt>
    0x2a0729c: mov    ebp,eax
    0x2a0729e: mov    rdi,r14
    0x2a072a1: call   1f661b0 <Types::Vector<GameCore::City::Instance*, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2a072a6: mov    DWORD PTR [rsp+0x14],ebp
    0x2a072aa: movsxd rsi,ebp
    0x2a072ad: mov    QWORD PTR [rsp+0x18],r14
    0x2a072b2: mov    rdi,r14
    0x2a072b5: call   1efa3a0 <Types::Vector<GameCore::City::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2a072ba: lea    rdi,[rsp+0x38]
    0x2a072bf: call   1efdb80 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::vector()@plt>
    0x2a072c4: mov    rdi,rbx
    0x2a072c7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2a072cc: mov    rdi,rax
    0x2a072cf: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x2a072d4: mov    QWORD PTR [rsp+0x8],rax
    0x2a072d9: lea    r14,[rsp+0x8]
    0x2a072de: lea    r15,[rsp+0x30]
    0x2a072e3: lea    rbp,[rsp+0x38]
    0x2a072e8: jmp    2a072f8
    0x2a072ea: nop    WORD PTR [rax+rax*1+0x0]
    0x2a072f0: mov    rdi,r14
    0x2a072f3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2a072f8: mov    rdi,rbx
    0x2a072fb: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2a07300: mov    rdi,rax
    0x2a07303: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2a07308: mov    QWORD PTR [rsp+0x30],rax
    0x2a0730d: mov    rdi,r14
    0x2a07310: mov    rsi,r15
    0x2a07313: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2a07318: test   al,al
    0x2a0731a: je     2a0735c
    0x2a0731c: mov    rdi,r14
    0x2a0731f: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x2a07324: mov    rdi,rax
    0x2a07327: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x2a0732c: mov    r13d,eax
    0x2a0732f: mov    rdi,r12
    0x2a07332: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x2a07337: cmp    r13d,eax
    0x2a0733a: je     2a072f0
    0x2a0733c: mov    rdi,r14
    0x2a0733f: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x2a07344: mov    rdi,r15
    0x2a07347: mov    rsi,rax
    0x2a0734a: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2a0734f: mov    rdi,rbp
    0x2a07352: mov    rsi,r15
    0x2a07355: call   1e31f20 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::push_back(GameCore::Player::ComponentID&&)@plt>
    0x2a0735a: jmp    2a072f0
    0x2a0735c: lea    rbx,[rsp+0x38]
    0x2a07361: mov    rdi,rbx
    0x2a07364: call   1f5f910 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::begin()@plt>
    0x2a07369: mov    rbp,rax
    0x2a0736c: mov    rdi,rbx
    0x2a0736f: call   1e60a00 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end()@plt>
    0x2a07374: mov    rdi,rbp
    0x2a07377: mov    rsi,rax
    0x2a0737a: mov    rdx,QWORD PTR [rsp+0x20]
    0x2a0737f: mov    rcx,QWORD PTR [rsp+0x28]
    0x2a07384: call   2a07430 <void eastl::sort<GameCore::Player::ComponentID*, GameCore::Game::NationalParks::GetCitiesToReceiveExtraAmeneties(GameCore::PlayerTypes, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const*, Types::Vector<GameCore::City::Instance*, Types::LinearAlloc::Default<1u, 0u> >&) const::$_2>(GameCore::Player::ComponentID*, GameCore::Player::ComponentID*, GameCore::Game::NationalParks::GetCitiesToReceiveExtraAmeneties(GameCore::PlayerTypes, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const*, Types::Vector<GameCore::City::Instance*, Types::LinearAlloc::Default<1u, 0u> >&) const::$_2)>
    0x2a07389: lea    rbp,[rsp+0x38]
    0x2a0738e: mov    rdi,rbp
    0x2a07391: call   1f5f910 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::begin()@plt>
    0x2a07396: mov    rbx,rax
    0x2a07399: mov    rdi,rbp
    0x2a0739c: call   1e60a00 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end()@plt>
    0x2a073a1: mov    r15,rax
    0x2a073a4: cmp    rbx,r15
    0x2a073a7: mov    r12,QWORD PTR [rsp+0x18]
    0x2a073ac: je     2a073ef
    0x2a073ae: xor    ebp,ebp
    0x2a073b0: lea    r14,[rsp+0x8]
    0x2a073b5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a073c0: mov    rdi,rbx
    0x2a073c3: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2a073c8: mov    QWORD PTR [rsp+0x8],rax
    0x2a073cd: test   rax,rax
    0x2a073d0: je     2a073e6
    0x2a073d2: mov    rdi,r12
    0x2a073d5: mov    rsi,r14
    0x2a073d8: call   1e45c80 <Types::Vector<GameCore::City::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::City::Instance* const&)@plt>
    0x2a073dd: add    ebp,0x1
    0x2a073e0: cmp    ebp,DWORD PTR [rsp+0x14]
    0x2a073e4: jge    2a073ef
    0x2a073e6: add    rbx,0x8
    0x2a073ea: cmp    r15,rbx
    0x2a073ed: jne    2a073c0
    0x2a073ef: lea    rdi,[rsp+0x38]
    0x2a073f4: call   1fb9608 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::~vector()@plt>
    0x2a073f9: add    rsp,0x58
    0x2a073fd: pop    rbx
    0x2a073fe: pop    r12
    0x2a07400: pop    r13
    0x2a07402: pop    r14
    0x2a07404: pop    r15
    0x2a07406: pop    rbp
    0x2a07407: ret
    0x2a07408: jmp    2a07410
    0x2a0740a: jmp    2a07410
    0x2a0740c: jmp    2a07410
    0x2a0740e: jmp    2a07410
    0x2a07410: mov    rbx,rax
    0x2a07413: lea    rdi,[rsp+0x38]
    0x2a07418: call   1fb9608 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::~vector()@plt>
    0x2a0741d: mov    rdi,rbx
    0x2a07420: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2a07260);
}

// XP2 pending 0x2a04a80
void ParkData::Construct(GameCore::PlayerTypes eFounder, GameCore::PlotCoord kBaseTile) {
    /* XP2 assembly
    0x2a04a80: push   r15
    0x2a04a82: push   r14
    0x2a04a84: push   rbx
    0x2a04a85: mov    rbx,rdi
    0x2a04a88: mov    DWORD PTR [rbx],esi
    0x2a04a8a: lea    r14,[rbx+0x8]
    0x2a04a8e: mov    rdi,r14
    0x2a04a91: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2a04a96: lea    r15,[rbx+0x28]
    0x2a04a9a: mov    rdi,r15
    0x2a04a9d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2a04aa2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2a04aa7: mov    rdi,rax
    0x2a04aaa: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2a04aaf: mov    DWORD PTR [rbx+0x4],eax
    0x2a04ab2: pop    rbx
    0x2a04ab3: pop    r14
    0x2a04ab5: pop    r15
    0x2a04ab7: ret
    0x2a04ab8: mov    rbx,rax
    0x2a04abb: mov    rdi,r15
    0x2a04abe: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a04ac3: jmp    2a04ac8
    0x2a04ac5: mov    rbx,rax
    0x2a04ac8: mov    rdi,r14
    0x2a04acb: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2a04ad0: mov    rdi,rbx
    0x2a04ad3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2a04a80);
}

// XP2 pending 0x2a04ae0
AutoVariableString ParkData::toString() const {
    /* XP2 assembly
    0x2a04ae0: push   rbp
    0x2a04ae1: push   r15
    0x2a04ae3: push   r14
    0x2a04ae5: push   rbx
    0x2a04ae6: push   rax
    0x2a04ae7: mov    rbp,rsi
    0x2a04aea: mov    rbx,rdi
    0x2a04aed: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a04af2: mov    esi,0x200
    0x2a04af7: mov    rdi,rbx
    0x2a04afa: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a04aff: mov    r14d,DWORD PTR [rbp+0x0]
    0x2a04b03: mov    r15d,DWORD PTR [rbp+0x4]
    0x2a04b07: add    rbp,0x28
    0x2a04b0b: mov    rdi,rbp
    0x2a04b0e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a04b13: mov    rbp,rax
    0x2a04b16: lea    rsi,[rip+0x54d993]        # 2f524b0 <typeinfo name for GameCore::Game::NationalParks+0x20>
    0x2a04b1d: xor    eax,eax
    0x2a04b1f: mov    rdi,rbx
    0x2a04b22: mov    edx,r14d
    0x2a04b25: mov    ecx,r15d
    0x2a04b28: mov    r8,rbp
    0x2a04b2b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a04b30: mov    rax,rbx
    0x2a04b33: add    rsp,0x8
    0x2a04b37: pop    rbx
    0x2a04b38: pop    r14
    0x2a04b3a: pop    r15
    0x2a04b3c: pop    rbp
    0x2a04b3d: ret
    0x2a04b3e: mov    rbp,rax
    0x2a04b41: mov    rdi,rbx
    0x2a04b44: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a04b49: mov    rdi,rbp
    0x2a04b4c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2a04ae0);
}

// XP2 pending 0x2a091d0
void ParkData::Destruct() {
    /* XP2 assembly
    0x2a091d0: push   rbx
    0x2a091d1: mov    rbx,rdi
    0x2a091d4: lea    rdi,[rbx+0x28]
    0x2a091d8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a091dd: add    rbx,0x8
    0x2a091e1: mov    rdi,rbx
    0x2a091e4: pop    rbx
    0x2a091e5: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x2a091d0);
}

// XP2 pending 0x2a0a5e0
GameCore::Game::ParkData & ParkData::Assign(GameCore::Game::ParkData &&) {
    /* XP2 assembly
    0x2a0a5e0: push   r14
    0x2a0a5e2: push   rbx
    0x2a0a5e3: push   rax
    0x2a0a5e4: mov    rbx,rsi
    0x2a0a5e7: mov    r14,rdi
    0x2a0a5ea: mov    rax,QWORD PTR [rbx]
    0x2a0a5ed: mov    QWORD PTR [r14],rax
    0x2a0a5f0: lea    rdi,[r14+0x8]
    0x2a0a5f4: lea    rsi,[rbx+0x8]
    0x2a0a5f8: call   1e57ce0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x2a0a5fd: lea    rdi,[r14+0x28]
    0x2a0a601: add    rbx,0x28
    0x2a0a605: mov    rsi,rbx
    0x2a0a608: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2a0a60d: mov    rax,r14
    0x2a0a610: add    rsp,0x8
    0x2a0a614: pop    rbx
    0x2a0a615: pop    r14
    0x2a0a617: ret
    */
    ::xp2::unimplemented(0x2a0a5e0);
}

// XP2 pending 0x2a0ac30
GameCore::Game::ParkData & ParkData::Assign(const GameCore::Game::ParkData &) {
    /* XP2 assembly
    0x2a0ac30: push   r14
    0x2a0ac32: push   rbx
    0x2a0ac33: push   rax
    0x2a0ac34: mov    rbx,rsi
    0x2a0ac37: mov    r14,rdi
    0x2a0ac3a: mov    rax,QWORD PTR [rbx]
    0x2a0ac3d: mov    QWORD PTR [r14],rax
    0x2a0ac40: lea    rdi,[r14+0x8]
    0x2a0ac44: lea    rsi,[rbx+0x8]
    0x2a0ac48: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2a0ac4d: lea    rdi,[r14+0x28]
    0x2a0ac51: add    rbx,0x28
    0x2a0ac55: mov    rsi,rbx
    0x2a0ac58: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2a0ac5d: mov    rax,r14
    0x2a0ac60: add    rsp,0x8
    0x2a0ac64: pop    rbx
    0x2a0ac65: pop    r14
    0x2a0ac67: ret
    */
    ::xp2::unimplemented(0x2a0ac30);
}

// XP2 pending 0x2a816a0
String::Basic ParkData::GetName() const {
    /* XP2 assembly
    0x2a816a0: push   rbx
    0x2a816a1: mov    rbx,rdi
    0x2a816a4: add    rsi,0x28
    0x2a816a8: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2a816ad: mov    rax,rbx
    0x2a816b0: pop    rbx
    0x2a816b1: ret
    */
    ::xp2::unimplemented(0x2a816a0);
}

} // namespace GameCore::Game

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9c9d0
DesignatePark::~DesignatePark() = default;

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dca9a0
TourismBomb::~TourismBomb() = default;

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit {

// XP2 pending 0x2c2d2e0
GameCore::Unit::RockBand & RockBand::Assign(const GameCore::Unit::RockBand &) {
    /* XP2 assembly
    0x2c2d2e0: push   r14
    0x2c2d2e2: push   rbx
    0x2c2d2e3: push   rax
    0x2c2d2e4: mov    rbx,rsi
    0x2c2d2e7: mov    r14,rdi
    0x2c2d2ea: call   1fb0b50 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator=(GameCore::ParentPtr<GameCore::Unit::Instance> const&)@plt>
    0x2c2d2ef: movups xmm0,XMMWORD PTR [rbx+0x8]
    0x2c2d2f3: movups xmm1,XMMWORD PTR [rbx+0x18]
    0x2c2d2f7: movups xmm2,XMMWORD PTR [rbx+0x28]
    0x2c2d2fb: movups XMMWORD PTR [r14+0x8],xmm0
    0x2c2d300: movups XMMWORD PTR [r14+0x18],xmm1
    0x2c2d305: movups XMMWORD PTR [r14+0x28],xmm2
    0x2c2d30a: lea    rdi,[r14+0x38]
    0x2c2d30e: lea    rsi,[rbx+0x38]
    0x2c2d312: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2c2d317: lea    rdi,[r14+0x50]
    0x2c2d31b: lea    rsi,[rbx+0x50]
    0x2c2d31f: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2c2d324: lea    rdi,[r14+0x68]
    0x2c2d328: lea    rsi,[rbx+0x68]
    0x2c2d32c: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2c2d331: mov    rdi,r14
    0x2c2d334: sub    rdi,0xffffffffffffff80
    0x2c2d338: mov    rsi,rbx
    0x2c2d33b: sub    rsi,0xffffffffffffff80
    0x2c2d33f: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2c2d344: lea    rdi,[r14+0x98]
    0x2c2d34b: lea    rsi,[rbx+0x98]
    0x2c2d352: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2c2d357: lea    rdi,[r14+0xb0]
    0x2c2d35e: add    rbx,0xb0
    0x2c2d365: mov    rsi,rbx
    0x2c2d368: call   1f989f0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x2c2d36d: mov    rax,r14
    0x2c2d370: add    rsp,0x8
    0x2c2d374: pop    rbx
    0x2c2d375: pop    r14
    0x2c2d377: ret
    */
    ::xp2::unimplemented(0x2c2d2e0);
}

// XP2 pending 0x2c3d4b0
void RockBand::Destruct() {
    /* XP2 assembly
    0x2c3d4b0: push   rbx
    0x2c3d4b1: mov    rbx,rdi
    0x2c3d4b4: lea    rdi,[rbx+0xb0]
    0x2c3d4bb: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x2c3d4c0: lea    rdi,[rbx+0x98]
    0x2c3d4c7: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c3d4cc: mov    rdi,rbx
    0x2c3d4cf: sub    rdi,0xffffffffffffff80
    0x2c3d4d3: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c3d4d8: lea    rdi,[rbx+0x68]
    0x2c3d4dc: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c3d4e1: lea    rdi,[rbx+0x50]
    0x2c3d4e5: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c3d4ea: lea    rdi,[rbx+0x38]
    0x2c3d4ee: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c3d4f3: mov    rdi,rbx
    0x2c3d4f6: pop    rbx
    0x2c3d4f7: jmp    1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    */
    ::xp2::unimplemented(0x2c3d4b0);
}

// XP2 pending 0x2c3d510
GameCore::Unit::RockBand & RockBand::Assign(GameCore::Unit::RockBand &&) {
    /* XP2 assembly
    0x2c3d510: push   r14
    0x2c3d512: push   rbx
    0x2c3d513: push   rax
    0x2c3d514: mov    rbx,rsi
    0x2c3d517: mov    r14,rdi
    0x2c3d51a: call   1fb0b50 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator=(GameCore::ParentPtr<GameCore::Unit::Instance> const&)@plt>
    0x2c3d51f: movups xmm0,XMMWORD PTR [rbx+0x8]
    0x2c3d523: movups xmm1,XMMWORD PTR [rbx+0x18]
    0x2c3d527: movups xmm2,XMMWORD PTR [rbx+0x28]
    0x2c3d52b: movups XMMWORD PTR [r14+0x8],xmm0
    0x2c3d530: movups XMMWORD PTR [r14+0x18],xmm1
    0x2c3d535: movups XMMWORD PTR [r14+0x28],xmm2
    0x2c3d53a: lea    rdi,[r14+0x38]
    0x2c3d53e: lea    rsi,[rbx+0x38]
    0x2c3d542: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2c3d547: lea    rdi,[r14+0x50]
    0x2c3d54b: lea    rsi,[rbx+0x50]
    0x2c3d54f: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2c3d554: lea    rdi,[r14+0x68]
    0x2c3d558: lea    rsi,[rbx+0x68]
    0x2c3d55c: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2c3d561: mov    rdi,r14
    0x2c3d564: sub    rdi,0xffffffffffffff80
    0x2c3d568: mov    rsi,rbx
    0x2c3d56b: sub    rsi,0xffffffffffffff80
    0x2c3d56f: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2c3d574: lea    rdi,[r14+0x98]
    0x2c3d57b: lea    rsi,[rbx+0x98]
    0x2c3d582: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2c3d587: lea    rdi,[r14+0xb0]
    0x2c3d58e: add    rbx,0xb0
    0x2c3d595: mov    rsi,rbx
    0x2c3d598: call   1ee6210 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>&&)@plt>
    0x2c3d59d: mov    rax,r14
    0x2c3d5a0: add    rsp,0x8
    0x2c3d5a4: pop    rbx
    0x2c3d5a5: pop    r14
    0x2c3d5a7: ret
    */
    ::xp2::unimplemented(0x2c3d510);
}

// XP2 pending 0x2c454e0
AutoVariableString RockBand::toString() const {
    /* XP2 assembly
    0x2c454e0: push   rbp
    0x2c454e1: push   r15
    0x2c454e3: push   r14
    0x2c454e5: push   r13
    0x2c454e7: push   r12
    0x2c454e9: push   rbx
    0x2c454ea: push   rax
    0x2c454eb: mov    rbx,rsi
    0x2c454ee: mov    r14,rdi
    0x2c454f1: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c454f6: mov    esi,0x200
    0x2c454fb: mov    rdi,r14
    0x2c454fe: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c45503: mov    edx,DWORD PTR [rbx+0xc]
    0x2c45506: mov    ecx,DWORD PTR [rbx+0x10]
    0x2c45509: mov    r8d,DWORD PTR [rbx+0x14]
    0x2c4550d: mov    r9d,DWORD PTR [rbx+0x18]
    0x2c45511: mov    r10d,DWORD PTR [rbx+0x1c]
    0x2c45515: mov    r11d,DWORD PTR [rbx+0x20]
    0x2c45519: mov    r15d,DWORD PTR [rbx+0x24]
    0x2c4551d: mov    r12d,DWORD PTR [rbx+0x28]
    0x2c45521: mov    r13d,DWORD PTR [rbx+0x2c]
    0x2c45525: mov    ebp,DWORD PTR [rbx+0x30]
    0x2c45528: mov    ebx,DWORD PTR [rbx+0x34]
    0x2c4552b: sub    rsp,0x8
    0x2c4552f: lea    rsi,[rip+0x32df8f]        # 2f734c5 <typeinfo name for GameCore::Unit::RockBand::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const::$_0+0x95>
    0x2c45536: mov    eax,0x0
    0x2c4553b: mov    rdi,r14
    0x2c4553e: push   rbx
    0x2c4553f: push   rbp
    0x2c45540: push   r13
    0x2c45542: push   r12
    0x2c45544: push   r15
    0x2c45546: push   r11
    0x2c45548: push   r10
    0x2c4554a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c4554f: add    rsp,0x40
    0x2c45553: mov    rax,r14
    0x2c45556: add    rsp,0x8
    0x2c4555a: pop    rbx
    0x2c4555b: pop    r12
    0x2c4555d: pop    r13
    0x2c4555f: pop    r14
    0x2c45561: pop    r15
    0x2c45563: pop    rbp
    0x2c45564: ret
    0x2c45565: mov    rbx,rax
    0x2c45568: mov    rdi,r14
    0x2c4556b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c45570: mov    rdi,rbx
    0x2c45573: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c454e0);
}

} // namespace GameCore::Unit

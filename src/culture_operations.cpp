#include "c6/unit_operations.hpp"
#include "c6/park_candidates.hpp"
#include "c6/culture_operations.hpp"
#include "c6/player_events.hpp"
#include "c6/formation_commands.hpp"
#include "c6/harvest.hpp"
#include "tourism_sort.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::culture_operations {
namespace {

Id add(Id a, Id b) { return Id(Hash(a) + Hash(b)); }
Id q8(Id value) { return Id(Hash(value) << 8); }

template<class K>
Id lookup(const std::map<K, Id>& values, K key) {
    const auto it = values.find(key);
    return it == values.end() ? 0 : it->second;
}

StartingUnit* actor(builder::World& world, const ops::Manager& manager) {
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

found_city::Record* city_at(builder::World& world, const plot_yield::Plot& plot) {
    const auto it = world.game.players.find(plot.owner);
    if (it == world.game.players.end()) return nullptr;
    const auto city = it->second.cities.find(plot.city_id);
    return city == it->second.cities.end() ? nullptr : &city->second;
}

std::array<const Plot*, 4> diamond(const Map& map, const Plot* base) {
    if (!base) return {};
    const auto* nw = map.GetAdjacentPlot(base->location, 5);
    return {base, nw, map.GetAdjacentPlot(base->location, 0),
            nw ? map.GetAdjacentPlot(nw->location, 0) : nullptr};
}

void finish(builder::World& world, const StartingUnit& unit) {
    auto& grants = world.game.grants;
    grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
}

} // namespace

// Linux XP2 RVA 0x290b9f0
const visibility::Instance& GetLocalPlayerVisibility(
    const initialization::Initializer& game, const visibility::Manager& sight) {
    const Id local = game.processor.local_player;
    return sight.GetVisibility(local == -1 ? game.local_observer : local);
}

bool ReportStart(ops::Manager& manager, StartingUnit& unit, const initialization::Initializer& game,
                 const visibility::Manager* sight, Hash operation, Hash subtype) {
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

// Linux XP2 RVA 0x2a04a30
Park::Park() : founder(-1), turn(-1) {}

// Linux XP2 RVA 0x2a04b60
NotificationTarget Park::GetID() const {
    return {std::int16_t(founder), 0x48, plots.empty() ? 0u : Hash(plots.front())};
}

// Linux XP2 RVA 0x2a06730
const Park* NationalParks::FindParkID(NotificationTarget id) const {
    if (!id.IsValid()) return nullptr;
    for (const auto& park : parks)
        if (park.GetID() == id) return &park;
    return nullptr;
}

// Linux XP2 RVA 0x2a067b0
Hash NationalParks::GetCount() const { return Hash(parks.size()); }

// Linux XP2 RVA 0x2a067c0
const Park* NationalParks::GetAtIndex(Hash index) const {
    return index < parks.size() ? &parks[index] : nullptr;
}

// Linux XP2 RVA 0x2a067f0
const Park* NationalParks::GetAtLocation(PlotCoord coord) const { return FindPark(coord); }

// Linux XP2 RVA 0x2a06820
std::string NationalParks::GetNationalParkName(PlotCoord coord) const {
    const auto* park = FindPark(coord);
    return park ? park->name : std::string{};
}

// Linux XP2 RVA 0x2a06670
const Park* NationalParks::FindPark(PlotCoord location) const {
    if (!location.IsValid()) return nullptr;
    const Id index = world.yields.map.GetPlotIndex(location);
    if (index < 0) return nullptr;
    for (const auto& park : parks)
        if (std::ranges::find(park.plots, index) != park.plots.end()) return &park;
    return nullptr;
}

// Linux XP2 RVA 0x2a06410
bool NationalParks::IsNationalPark(PlotCoord location) const {
    return FindPark(location) != nullptr;
}

// Linux XP2 RVA 0x2a06030
bool NationalParks::IsValidParkTile(const Plot* p, Id player) const {
    if (!p) return false;
    const auto& plot = world.yields.plots.at(p->index);
    if (plot.owner != player || plot.GetImprovementType() != -1 || plot.GetDistrictType() != -1)
        return false;
    if (!world.tiles.at(p->index).mountain && !plot.IsNaturalWonder(world.yields.defs)
        && world.yields.GetAppeal(*p) < 2) return false;
    return !IsNationalPark(p->location);
}

// Linux XP2 RVA 0x2a060d0
bool NationalParks::HasPassableTile(Id base) const {
    const auto& map = world.yields.map;
    const auto plots = diamond(map, map.GetPlot(base));
    if (std::ranges::find(plots, nullptr) != plots.end()) return false;
    return std::ranges::any_of(plots, [&](const Plot* p) {
        return !world.yields.plots.at(p->index).impassable;
    });
}

// Linux XP2 RVA 0x2a076d0
void ParkCandidates::MoveBackwardImpl(Entry* first, Entry* last, Entry* end) {
    while (last != first) *--end = *--last;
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
    while (first != last) *out++ = *first++;
    return out;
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

// Linux XP2 RVA 0x2a05c20
std::vector<Id> NationalParks::GetPossibleParks(Id player) const {
    const auto& map = world.yields.map;
    ParkCandidates candidates;
    for (Hash i = 0; i < map.GetPlotCount(); ++i) {
        const auto* base = map.GetPlot(i);
        if (!IsValidParkTile(base, player)) continue;
        const auto plots = diamond(map, base);
        if (!IsValidParkTile(plots[1], player) || !IsValidParkTile(plots[2], player)
            || !IsValidParkTile(plots[3], player)) continue;
        if (!std::ranges::all_of(plots, [&](const Plot* p) {
                return world.yields.plots.at(p->index).city_id == world.yields.plots.at(i).city_id;
            }) || !HasPassableTile(i)) continue;
        Id appeal = 0;
        for (const auto* p : plots) appeal = add(appeal, world.yields.GetAppeal(*p));
        candidates.PushBack({base->index, appeal});
    }

    c6::detail::SortTourismEntries(candidates.Values(), HigherAppeal);
    std::vector<Id> accepted;
    for (const auto& candidate : candidates.Values()) {
        bool overlap = false;
        for (Id prior : accepted) {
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
std::vector<Id> NationalParks::GetPossibleParkTiles(Id player) const {
    const auto& map = world.yields.map;
    std::vector<Id> tiles;
    for (Id base : GetPossibleParks(player))
        for (const auto* p : diamond(map, map.GetPlot(base))) tiles.push_back(p->index);
    return tiles;
}

// Linux XP2 RVA 0x2a06440
const Plot* NationalParks::GetAssociatedBaseTile(const Plot& p, Id player) const {
    const auto& map = world.yields.map;
    const auto tiles = GetPossibleParkTiles(player);
    if (std::ranges::find(tiles, p.index) == tiles.end()) return nullptr;
    for (Id base : GetPossibleParks(player)) {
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
bool NationalParks::RestoreVisibility(const Park* park) const {
    const auto& game = world.game.grants.game;
    const auto* sight = game.visibility;
    if (!park || !sight || sight->AreVisibilityUpdateMessagesDisabled()) return true;
    const auto id = park->GetID();
    const auto& view = sight->GetVisibility(game.local_observer);
    for (Id index : park->plots) {
        const auto coord = world.yields.map.GetPlotXY(index);
        if (report) report({ParkEvent::visibility, coord, id, -1, view.GetRevealedState(coord)});
    }
    return true;
}

// Linux XP2 RVA 0x2a051f0
bool NationalParks::RestoreVisualState(const Park* park) const {
    if (!park || park->plots.empty()) return true;
    const auto base = world.yields.map.GetPlotXY(park->plots.front());
    const auto* sight = world.game.grants.game.visibility;
    if (base.IsValid() && sight && !sight->AreVisibilityUpdateMessagesDisabled()) {
        if (report) report({ParkEvent::created, base, park->GetID(), park->founder});
        RestoreVisibility(park);
    }
    return true;
}

// Linux XP2 RVA 0x2a04ea0
void NationalParks::DesignatePark(Id player, PlotCoord base) {
    const auto& map = world.yields.map;
    const auto plots = diamond(map, map.GetPlot(base));
    if (std::ranges::find(plots, nullptr) != plots.end()) return;
    Park park;
    park.founder = player;
    park.turn = world.game.grants.game.GetCurrentGameTurn();
    for (const auto* plot : plots) {
        const auto& tile = world.yields.plots.at(plot->index);
        if (tile.IsNaturalWonder(world.yields.defs)) park.feature = tile.feature;
    }
    const auto* city = park.feature == -1 ? city_at(world, world.yields.plots.at(plots[0]->index)) : nullptr;
    if (park_name) park.name = park_name(park.feature, city);
    for (const auto* plot : plots) park.plots.push_back(plot->index);
    parks.push_back(park);
    for (Id index : park.plots) world.tiles.at(index).national_park = true;
    park_constructed.Emit(player, base);
    world.game.grants.game.GetSignals().park_constructed.Emit(player, base);
    if (constructed) constructed(player, base);
    if (!parks.empty()) RestoreVisualState(&parks.back());
}

namespace {

template<class Matches>
void remove_matching(NationalParks& manager, Matches matches) {
    std::vector<Park> removed;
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

// Linux XP2 RVA 0x2a05350
void NationalParks::RemoveParks(const found_city::Record& city) {
    const auto matches = [&](const Park& park) {
        const auto& tile = world.yields.plots.at(park.plots.front());
        return tile.owner == city.key.owner && tile.city_id == city.key.id;
    };
    for (const auto& park : parks)
        if (matches(park) && report)
            report({ParkEvent::removing, world.yields.map.GetPlotXY(park.plots.front()), park.GetID(),
                    city.key.owner});
    remove_matching(*this, matches);
}

// Linux XP2 RVA 0x2a057e0
void NationalParks::RemovePark(Id plot) {
    bool found = false;
    for (const auto& park : parks)
        for (Id index : park.plots)
            if (index == plot) {
                if (report) report({ParkEvent::removing, world.yields.map.GetPlotXY(index), park.GetID(),
                                    world.yields.plots.at(index).owner});
                found = true;
            }
    if (found) remove_matching(*this, [plot](const Park& park) {
        return std::ranges::find(park.plots, plot) != park.plots.end();
    });
}

// Linux XP2 RVA 0x2428da0
void NationalParks::ChangeTourismNationalParksModifier(Id player, Id change) {
    auto& value = modifier_q8[player];
    value = add(value, q8(change));
}

// Linux XP2 RVA 0x2a79a80
Id NationalParks::GetTourismNationalParksModifier(Id player) const {
    const Id percent = lookup(modifier_q8, player);
    return percent > 0 ? add(q8(100), percent) / 100 : q8(1);
}

// Linux XP2 RVA 0x2a06990
Id NationalParks::GetTourismFromPark(const Park& park) const {
    Id total = 0;
    for (Id index : park.plots)
        if (const auto* p = world.yields.map.GetPlot(index)) total = add(total, world.yields.GetAppeal(*p));
    if (total > 0 && park.founder != -1)
        total = Id(Hash(total) * Hash(GetTourismNationalParksModifier(park.founder) >> 8));
    return total;
}

// Linux XP2 RVA 0x2a06880
Id NationalParks::GetParkTourismForCity(const found_city::Record& city) const {
    Id total = 0;
    for (const auto& park : parks) {
        const auto& base = world.yields.plots.at(park.plots.front());
        if (base.owner == city.key.owner && base.city_id == city.key.id)
            total = add(total, GetTourismFromPark(park));
    }
    return total;
}

// Linux XP2 RVA 0x2a06a30
void NationalParks::RecordTourismFromParks(Id player) {
    auto& culture = world.game.grants.players.at(player).culture;
    for (const auto& park : parks) {
        const Id base = park.plots.front();
        if (world.yields.map.GetPlot(base) && world.yields.plots.at(base).owner == player)
            culture.AddTourismAtPlot(base, GetTourismFromPark(park));
    }
}

// Linux XP2 RVA 0x2a06cc0
void NationalParks::ApplyNationalParkAmenityToNearbyCities(
    Id player, const Plot& base, const found_city::Record& owner) {
    auto& cities = world.game.players.at(player).cities;
    std::vector<WorkerCityID> candidates;
    for (const auto& [id, city] : cities)
        if (id != owner.key.id) candidates.push_back(city.key);
    c6::detail::SortTourismEntries(std::span(candidates),
        [&](WorkerCityID first, WorkerCityID second) { return CloserCity(base, first, second); });
    Id count = 0;
    for (const auto& candidate : candidates) {
        const auto city = cities.find(candidate.id);
        if (city == cities.end()) continue;
        city->second.growth.amenities.ChangeAmenitiesFromNationalParks(1);
        if (++count >= nearby_cities) break;
    }
}

// Linux XP2 RVA 0x2a06b10
void NationalParks::ComputeParkAmenitiesForPlayer(Id player) {
    for (auto& [id, city] : world.game.players.at(player).cities)
        city.growth.amenities.national_parks = 0;
    for (const auto& park : parks) {
        const auto* base = world.yields.map.GetPlot(park.plots.front());
        if (!base) continue;
        const auto& plot = world.yields.plots.at(base->index);
        if (plot.owner != player) continue;
        if (auto* owner = city_at(world, plot)) {
            owner->growth.amenities.ChangeAmenitiesFromNationalParks(owning_amenities);
            ApplyNationalParkAmenityToNearbyCities(player, *base, *owner);
        }
    }
}

// Linux XP2 RVA 0x2c28b70
void ChangeParkCharges(StartingUnit& unit, Id change, ops::Effects& effects) {
    const Id old = formation_commands::GetParkCharges(unit);
    formation_commands::SetParkCharges(unit, std::max(0, add(old, change)));
    if (change)
        effects.Send(unit.owner, unit.id, {ops::EventType(0xb2176dc4), 0, unit.park_charges, old});
}

// Linux XP2 RVA 0x2d9c520
DesignatePark::DesignatePark(NationalParks& state) : BaseHandler(GetOperationHash()), parks(state) {}

// Linux XP2 RVA 0x2d9c4b0
std::unique_ptr<DesignatePark> DesignatePark::Create(NationalParks& parks) {
    return std::make_unique<DesignatePark>(parks);
}

// Linux XP2 RVA 0x2d9c480
bool DesignatePark::Register(Registry& registry, NationalParks& parks) {
    return registry.Register(Create(parks));
}

// Linux XP2 RVA 0x2d9c9b0
Hash DesignatePark::GetOperationHash() { return 0x3d7d2377; }

// Linux XP2 RVA 0x2d9c4f0
Id DesignatePark::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9c920
std::shared_ptr<ops::Parameters> DesignatePark::MakeParameters() const {
    return std::make_shared<unit_operations::SingleLocation>();
}

// Linux XP2 RVA 0x2d9c830
ops::Request DesignatePark::MakeRequest(const Registry& registry, Id x, Id y) {
    ops::Request request;
    if (const auto* handler = registry.GetHandlerFromHash(GetOperationHash())) {
        request.runtime_id = handler->GetType();
        request.parameters = handler->MakeParameters();
        static_cast<unit_operations::SingleLocation&>(*request.parameters).SetAsLocation(x, y);
    }
    return request;
}

// Linux XP2 RVA 0x2d9c550
bool DesignatePark::CanStart(const ops::Manager& manager, const ops::Operation&,
                             std::optional<PlotCoord>, bool visible_only) const {
    auto* unit = actor(parks.world, manager);
    if (!unit || !unit->operations.location.IsValid()) return false;
    if (Hash(unit->type) < parks.world.game.grants.types.size() &&
        formation_commands::GetParkCharges(*unit) <= 0) return false;
    if (visible_only) return true;
    if (!manager.unit.CanMove()) return false;
    const auto tiles = parks.GetPossibleParkTiles(unit->owner);
    const auto* p = parks.world.yields.map.GetPlot(unit->operations.location);
    return p && std::ranges::find(tiles, p->index) != tiles.end();
}

// Linux XP2 RVA 0x2d9c6c0
void DesignatePark::Start(ops::Manager& manager, const ops::Node& node, ops::StartData&) const {
    if (!CanStart(manager, node, manager.operations.location, false)) return;
    auto& world = parks.world;
    auto& unit = *actor(world, manager);
    const auto* p = world.yields.map.GetPlot(unit.operations.location);
    const auto* base = parks.GetAssociatedBaseTile(*p, unit.owner);
    if (!base) throw std::logic_error("missing base for eligible park");
    manager.Send({ops::EventType::started, hash, 0});
    parks.DesignatePark(unit.owner, base->location);
    const Id formation = harvest::GetFormationClass(world.game.grants, unit);
    ChangeParkCharges(unit, -1, manager.effects);
    if (formation == 2 && formation_commands::GetParkCharges(unit) <= 0) {
        manager.Send({ops::EventType(0xc1300ee7), 0, 0});
        world.game.DelayedDestroy(&unit);
    } else {
        finish(world, unit);
    }
}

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
void RockBand::Initialize(UnitExperience& xp) {
    experience = &xp;
    Reset();
}

// Linux XP2 RVA 0x2808190
Id RockBand::GetLevel() const { return level; }

// Linux XP2 RVA 0x28081a0
bool RockBand::IsMaxLevel() const { return max_level; }

// Linux XP2 RVA 0x28081b0
bool RockBand::IsMaxPromotions() const { return max_promotions; }

// Linux XP2 RVA 0x2c45230
Id RockBand::GetAlbumSales(Id owner, const initialization::StartingGrants& grants) const {
    if (owner == -1) return sales;
    return add(sales, grants.players.at(owner).GetRockBandAlbumSalesModifier());
}

// Linux XP2 RVA 0x2bf3c80
void RockBand::ChangeAlbumSales(Id delta) { sales = add(sales, delta); }

// Linux XP2 RVA 0x2bf3cc0
void RockBand::ChangeLevel(Id delta) { level = add(level, delta); }

// Linux XP2 RVA 0x2bf3cd0
void RockBand::ChangeMaxLevel(bool value) { max_level = value; }

// Linux XP2 RVA 0x2bf3db0
void RockBand::ChangeMaxPromotions(bool value) { max_promotions = value; }

// Linux XP2 RVA 0x2bf3ce0
Id RockBand::GetPostTourismBombForeignLoyalty() const { return loyalty; }

// Linux XP2 RVA 0x2bf3cf0
Id RockBand::GetModifiedTourismBombPlayerRange() const { return range; }

// Linux XP2 RVA 0x2bf3d00
Id RockBand::GetModifiedTourismBombValueAtRange() const { return range_percent; }

// Linux XP2 RVA 0x2dca8f0
Id RockBand::GetModifiedTourismBombValueTargetPeace() const { return peace; }

// Linux XP2 RVA 0x2bf3d20
Id RockBand::GetModifiedYieldPerTourismBomb(Id yield) const { return lookup(yields, yield); }

// Linux XP2 RVA 0x2bf3d10
bool RockBand::IsTourismBombConvertCity() const { return convert > 0; }

// Linux XP2 RVA 0x2bf3d80
Id RockBand::GetModifiedRockbandLevelDistrict(Id district) const {
    return lookup(levels.districts, district);
}

// Linux XP2 RVA 0x203f000
Id RockBand::GetModifiedRockbandLevelImprovement(Id improvement) const {
    return lookup(levels.improvements, improvement);
}

// Linux XP2 RVA 0x203f030
Id RockBand::GetModifiedRockbandLevelNationaPark() const { return levels.national_park; }

// Linux XP2 RVA 0x203f040
Id RockBand::GetModifiedRockbandLevelNaturalWonder() const { return levels.natural_wonder; }

// Linux XP2 RVA 0x203efd0
Id RockBand::GetModifiedTourismBombValueDistrict(Id district) const {
    return lookup(tourism.districts, district);
}

// Linux XP2 RVA 0x2bf3ba0
Id RockBand::GetModifiedTourismBombValueImprovement(Id improvement) const {
    return lookup(tourism.improvements, improvement);
}

// Linux XP2 RVA 0x2bf3bc0
Id RockBand::GetModifiedTourismBombValueNationalPark() const { return tourism.national_park; }

// Linux XP2 RVA 0x2bf3bd0
Id RockBand::GetModifiedTourismBombValueNaturalWonder() const { return tourism.natural_wonder; }

// Linux XP2 RVA 0x242cb90
void RockBand::ChangeModifiedRockbandLevelDistrict(Id district, Id delta) {
    auto& value = levels.districts[district];
    value = add(value, delta);
}

// Linux XP2 RVA 0x242cbc0
void RockBand::ChangeModifiedRockbandLevelImprovement(Id improvement, Id delta) {
    auto& value = levels.improvements[improvement];
    value = add(value, delta);
}

// Linux XP2 RVA 0x242cbf0
void RockBand::ChangeModifiedRockbandLevelNationalPark(Id delta) {
    levels.national_park = add(levels.national_park, delta);
}

// Linux XP2 RVA 0x242cc10
void RockBand::ChangeModifiedRockbandLevelNaturalWonder(Id delta) {
    levels.natural_wonder = add(levels.natural_wonder, delta);
}

// Linux XP2 RVA 0x242cd00
void RockBand::ChangeModifiedTourismBombValueDistrict(Id district, Id delta) {
    auto& value = tourism.districts[district];
    value = add(value, delta);
}

// Linux XP2 RVA 0x242cda0
void RockBand::ChangeModifiedTourismBombValueImprovement(Id improvement, Id delta) {
    auto& value = tourism.improvements[improvement];
    value = add(value, delta);
}

// Linux XP2 RVA 0x242cd30
void RockBand::ChangeModifiedTourismBombValueNationalPark(Id delta) {
    tourism.national_park = add(tourism.national_park, delta);
}

// Linux XP2 RVA 0x242cd50
void RockBand::ChangeModifiedTourismBombValueNaturalWonder(Id delta) {
    tourism.natural_wonder = add(tourism.natural_wonder, delta);
}

// Linux XP2 RVA 0x242cc30
void RockBand::ChangeModifiedTourismBombValueTargetPeace(Id delta) { peace = add(peace, delta); }

// Linux XP2 RVA 0x242cd70
void RockBand::ChangeModifiedTourismBombPlayerRange(Id delta) { range = add(range, delta); }

// Linux XP2 RVA 0x242cd80
void RockBand::ChangeModifiedTourismBombValueAtRange(Id delta) {
    range_percent = add(range_percent, delta);
}

// Linux XP2 RVA 0x242cfc0
void RockBand::ChangePostTourismBombForeignLoyalty(Id delta) { loyalty = add(loyalty, delta); }

// Linux XP2 RVA 0x242d080
void RockBand::ChangeModifiedYieldPerTourismBomb(Id yield, Id delta) {
    auto& value = yields[yield];
    value = add(value, delta);
}

// Linux XP2 RVA 0x242ccd0
void RockBand::AddTourismBombCityConvertCity() { convert = add(convert, 1); }

// Linux XP2 RVA 0x242cce0
void RockBand::RemoveTourismBombCityConvertCity() { convert = add(convert, -1); }

// Linux XP2 RVA 0x2c45280
void RockBand::AddConcertPlot(Id plot) { concerts.push_back(plot); }

// Linux XP2 RVA 0x2c452a0
bool RockBand::GetRockBandPlayedAtPlot(Id plot) const {
    return std::ranges::find(concerts, plot) != concerts.end();
}

// Linux XP2 RVA 0x203efc0
const RockBand& Tourism::GetRockBand(const StartingUnit& unit) const {
    return bands.at({unit.owner, unit.id});
}

// Linux XP2 RVA 0x242cb80
RockBand& Tourism::EditRockBand(const StartingUnit& unit) {
    return bands.at({unit.owner, unit.id});
}

// Linux XP2 RVA 0x26b1000
ActivationPlot::ActivationPlot(Id plot) : index(plot) {}

// Linux XP2 RVA 0x2c45410
void Tourism::VisitActivationPlot(const StartingUnit& unit, const visibility::Instance& sight,
                                  const Plot* plot, std::vector<ActivationPlot>& out) const {
    if (!plot || !sight.IsRevealed(plot->location)) return;
    Requirement result;
    if (CanTourismBomb(plot, &unit, result)) out.emplace_back(plot->index);
}

// Linux XP2 RVA 0x2c45310
void Tourism::GetActivationPlots(const StartingUnit& unit, std::vector<ActivationPlot>& out,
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
bool Tourism::CanEverTourismBomb(const StartingUnit* unit) const {
    if (!unit) return false;
    const auto* type = parks.world.game.grants.FindUnitDefinition(unit->type);
    if (!type) return false;
    const auto it = units.find(type->hash);
    return it != units.end() && it->second.possible;
}

// Linux XP2 RVA 0x2bf24c0
bool Tourism::CanTourismBomb(const Plot* p, const StartingUnit* unit, Requirement& result) const {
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
    const auto it = std::ranges::find(definitions, Hash(building), &plot_yield::Building::hash);
    return it == definitions.end() ? 0 : lookup(buildings, it->hash);
}

// Linux XP2 RVA 0x2bf2900
Id Tourism::GetTourismBombValueWonders() const { return wonder_value; }

// Linux XP2 RVA 0x2bf2910
Id Tourism::GetTourismBombValue(const Plot* p, const StartingUnit* unit) const {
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
Id Tourism::CalculateLevel(const StartingUnit& unit, PlotCoord location) const {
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
Id Tourism::ComputeDieRollModifier(const StartingUnit& unit, PlotCoord location) const {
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
std::vector<Id> Tourism::GetResultsArray(const StartingUnit& unit, PlotCoord location) const {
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
Id Tourism::GetProbabilityUnitDies(const StartingUnit& unit, PlotCoord location) const {
    const auto weights = GetResultsArray(unit, location);
    Id surviving = 0;
    for (std::size_t i = 0; i < weights.size(); ++i)
        if (!results[i].dies) surviving += weights[i];
    return (q8(100) - (q8(surviving) / 216) * 100) >> 8;
}

// Linux XP2 RVA 0x2bf3690
Id Tourism::GetConcertResult(const StartingUnit& unit) const {
    const auto weights = GetResultsArray(unit, unit.operations.location);
    world::EventChoices choices;
    for (std::size_t i = 0; i < weights.size(); ++i)
        choices.weights.push_back({Id(i), weights[i]});
    return choices.ChooseByWeight(parks.world.game.grants.game.gameplay);
}

// Linux XP2 RVA 0x2bf3670
Id Tourism::CalculateTourismBonusYield(Id tourism, Id percent) {
    return Id(Hash(tourism) * (Hash(percent) + 100)) / 100;
}

// Linux XP2 RVA 0x2bf3600
void Tourism::LevelUpRockBand(StartingUnit& unit) {
    auto& band = EditRockBand(unit);
    auto* xp = band.experience;
    if (!xp || &xp->unit != &unit) throw std::logic_error("missing rock band experience");
    if (xp->GetLevel() < max_promotions) xp->ChangeExperience(xp->GetExperienceForNextLevel());
    else band.ChangeMaxPromotions(true);
}

namespace {

void award_tourism(Tourism& rules, Id owner, Id target, Id amount) {
    const auto& players = rules.players(owner);
    const auto other = std::ranges::find(players.alive_majors, target, &civics::Major::id);
    auto& grants = rules.parks.world.game.grants;
    auto& culture = grants.players.at(owner).culture;
    if (other == players.alive_majors.end() || &players.owner.culture != &culture)
        throw std::logic_error("concert requires the live tourism roster");
    culture.ChangeTourismOn(target, q8(amount));
    culture.RecomputeTourismOn(grants.civics, players, *other);
}

} // namespace

// Linux XP2 RVA 0x2bf2b90
void Tourism::ResolveAdditionalTourismBombEffects(Id result, StartingUnit& unit,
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

// Linux XP2 RVA 0x2dc9fb0
TourismBomb::TourismBomb(Tourism& tourism) : BaseHandler(GetOperationHash()), rules(tourism) {}

// Linux XP2 RVA 0x2dc9f40
std::unique_ptr<TourismBomb> TourismBomb::Create(Tourism& rules) {
    return std::make_unique<TourismBomb>(rules);
}

// Linux XP2 RVA 0x2dc9f10
bool TourismBomb::Register(Registry& registry, Tourism& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2dca8d0
Hash TourismBomb::GetOperationHash() { return 0x852ce4df; }

// Linux XP2 RVA 0x2dc9f80
Id TourismBomb::GetOperationType(const Registry& registry) {
    return registry.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dca760
std::shared_ptr<ops::Parameters> TourismBomb::MakeParameters() const {
    return std::make_shared<unit_operations::SingleLocation>();
}

// Linux XP2 RVA 0x2dca7f0
ops::Request TourismBomb::MakeRequest(const Registry& registry, PlotCoord location) {
    ops::Request request;
    if (const auto* handler = registry.GetHandlerFromHash(GetOperationHash())) {
        request.runtime_id = GetOperationType(registry);
        request.parameters = handler->MakeParameters();
        static_cast<unit_operations::SingleLocation&>(*request.parameters).SetAsLocation(location.x, location.y);
    }
    return request;
}

// Linux XP2 RVA 0x2dc9fe0
bool TourismBomb::CanStart(const ops::Manager& manager, const ops::Operation& request,
                           std::optional<PlotCoord> location, bool visible_only) const {
    const auto* unit = actor(rules.parks.world, manager);
    if (!rules.CanEverTourismBomb(unit)) return false;
    if (request.parameters && request.parameters->target.IsValid()
        && request.parameters->target != unit->operations.location) return false;
    if (!manager.unit.CanMove()) return false;
    const auto* p = location ? rules.parks.world.yields.map.GetPlot(*location) : nullptr;
    if (preview && p) {
        preview->death_percent = rules.GetProbabilityUnitDies(*unit, p->location);
        preview->tourism = rules.GetTourismBombValue(p, unit);
    }
    Requirement result;
    const bool legal = rules.CanTourismBomb(p, unit, result);
    const bool allowed = legal || (visible_only && result != Requirement::hidden);
    if (preview) preview->result = allowed ? Requirement::eligible : result;
    return allowed;
}

// Linux XP2 RVA 0x2dca2a0
void TourismBomb::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& world = rules.parks.world;
    auto* unit = actor(world, manager);
    if (!rules.CanEverTourismBomb(unit)) {
        data.remove = true;
        return;
    }
    auto& game = world.game.grants.game;
    const bool visible = ReportStart(manager, *unit, game, game.visibility, hash, 0x47cab1cd);
    if (visible) manager.Send({ops::EventType(0xe9615c9b), 0, {}, {}, unit->operations.location});
    const auto* p = world.yields.map.GetPlot(unit->operations.location);
    const Id target = p ? world.yields.plots.at(p->index).owner : -1;
    if (target == -1 || !world.game.grants.FindUnitDefinition(unit->type)) {
        data.remove = true;
        return;
    }
    const Id value = rules.GetTourismBombValue(p, unit);
    const Id result = rules.GetConcertResult(*unit);
    if (Hash(result) < rules.results.size()) {
        const auto& row = rules.results[result];
        const auto& band = rules.GetRockBand(*unit);
        const Id sales = band.GetAlbumSales(unit->owner, world.game.grants);
        Id amount = Tourism::CalculateTourismBonusYield(value, add(sales, row.tourism_percent));
        const Id peace = band.GetModifiedTourismBombValueTargetPeace();
        if (peace && !rules.at_war_with_major(target))
            amount = Tourism::CalculateTourismBonusYield(amount, peace);
        award_tourism(rules, unit->owner, target, amount);
        rules.EditRockBand(*unit).AddConcertPlot(p->index);
        rules.ResolveAdditionalTourismBombEffects(result, *unit, unit->operations.location, amount,
                                                   &manager.effects);
        if (visible) {
            manager.Send({ops::EventType(0x90cac3df), 0, result, amount, unit->operations.location});
            if (unit->owner != game.processor.local_player)
                manager.Send({ops::EventType(0x45b517d6), 0, amount, {}, unit->operations.location});
        }
        if (game.game_attached) {
            game.GetSignals().unit_tourism_bomb.Emit(unit, unit->operations.location, amount, result);
            if (rules.performed) rules.performed(*unit, unit->operations.location, amount, result);
        }
        if (row.dies) rules.lifetime.Kill(unit, true, -1);
        else finish(world, *unit);
    }
    data.action = true;
    data.remove = true;
}

NationalParks& Tourism::SharedParks() const {
    if (&lifetime.world != &parks.world.game)
        throw std::invalid_argument("culture operations require a shared city and unit world");
    return parks;
}

void RegisterAvailable(Registry& registry, Tourism& rules) {
    DesignatePark::Register(registry, rules.SharedParks());
    TourismBomb::Register(registry, rules);
}

} // namespace c6::culture_operations

namespace c6 {

// Linux XP2 RVA 0x2d9c9f0
unit_operations::SingleLocation* culture_operations::DesignatePark::EditParameters(skip_turn::Parameters* parameters) {
    return static_cast<unit_operations::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2d9ca00
const unit_operations::SingleLocation* culture_operations::DesignatePark::GetParameters(const skip_turn::Parameters* parameters) {
    return static_cast<const unit_operations::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2dca9c0
unit_operations::SingleLocation* culture_operations::TourismBomb::EditParameters(skip_turn::Parameters* parameters) {
    return static_cast<unit_operations::SingleLocation*>(parameters);
}

// Linux XP2 RVA 0x2dca9d0
const unit_operations::SingleLocation* culture_operations::TourismBomb::GetParameters(const skip_turn::Parameters* parameters) {
    return static_cast<const unit_operations::SingleLocation*>(parameters);
}

}  // namespace c6

#if 0 // XP2 scaffold
// GameCore::Game::NationalParks
// XP2 pending 0x2a04bf0
void c6::culture_operations::NationalParks::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x2a04bf0";
}
// XP2 pending 0x2a04de0
c6::culture_operations::NationalParks::~NationalParks() {
    throw "TODO: reconstruct 0x2a04de0";
}
// XP2 pending 0x2a04e10
c6::culture_operations::NationalParks::~NationalParks() {
    throw "TODO: reconstruct 0x2a04e10";
}
// XP2 pending 0x2a07090
int c6::culture_operations::NationalParks::GetTourismFromParkAt(int plotIndex) const {
    throw "TODO: reconstruct 0x2a07090";
}
// XP2 pending 0x2a07260
void c6::culture_operations::NationalParks::GetCitiesToReceiveExtraAmeneties(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * parkPlot, const GameCore::City::Instance * parkCity, Types::Vector<GameCore::City::Instance *, Types::LinearAlloc::Default<1, 0> > & cities) const {
    throw "TODO: reconstruct 0x2a07260";
}
// XP2 pending 0x2a06ff0
bool c6::culture_operations::NationalParks::RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    throw "TODO: reconstruct 0x2a06ff0";
}
// XP2 pending 0x2a07040
bool c6::culture_operations::NationalParks::RestoreVisibility() {
    throw "TODO: reconstruct 0x2a07040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::ParkData
// XP2 pending 0x2a091d0
c6::culture_operations::Park::~Park() {
    throw "TODO: reconstruct 0x2a091d0";
}
// XP2 pending 0x2a0a450
c6::culture_operations::Park::Park(GameCore::Game::ParkData &&) {
    throw "TODO: reconstruct 0x2a0a450";
}
// XP2 pending 0x2a0a5e0
GameCore::Game::ParkData & c6::culture_operations::Park::operator=(GameCore::Game::ParkData &&) {
    throw "TODO: reconstruct 0x2a0a5e0";
}
// XP2 pending 0x2a0aac0
c6::culture_operations::Park::Park(const GameCore::Game::ParkData &) {
    throw "TODO: reconstruct 0x2a0aac0";
}
// XP2 pending 0x2a0ac30
GameCore::Game::ParkData & c6::culture_operations::Park::operator=(const GameCore::Game::ParkData &) {
    throw "TODO: reconstruct 0x2a0ac30";
}
// XP2 pending 0x2a04a80
c6::culture_operations::Park::Park(GameCore::PlayerTypes eFounder, GameCore::PlotCoord kBaseTile) {
    throw "TODO: reconstruct 0x2a04a80";
}
// XP2 pending 0x2a816a0
String::Basic c6::culture_operations::Park::GetName() const {
    throw "TODO: reconstruct 0x2a816a0";
}
// XP2 pending 0x2a04ae0
AutoVariableString c6::culture_operations::Park::toString() const {
    throw "TODO: reconstruct 0x2a04ae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::DesignatePark
// XP2 pending 0x2d9c9d0
c6::culture_operations::DesignatePark::~DesignatePark() {
    throw "TODO: reconstruct 0x2d9c9d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::TourismBomb
// XP2 pending 0x2dca9a0
c6::culture_operations::TourismBomb::~TourismBomb() {
    throw "TODO: reconstruct 0x2dca9a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::RockBand
// XP2 pending 0x2c2d2e0
GameCore::Unit::RockBand & c6::culture_operations::RockBand::operator=(const GameCore::Unit::RockBand &) {
    throw "TODO: reconstruct 0x2c2d2e0";
}
// XP2 pending 0x2c3d4b0
c6::culture_operations::RockBand::~RockBand() {
    throw "TODO: reconstruct 0x2c3d4b0";
}
// XP2 pending 0x2c3d510
GameCore::Unit::RockBand & c6::culture_operations::RockBand::operator=(GameCore::Unit::RockBand &&) {
    throw "TODO: reconstruct 0x2c3d510";
}
// XP2 pending 0x2c454e0
AutoVariableString c6::culture_operations::RockBand::toString() const {
    throw "TODO: reconstruct 0x2c454e0";
}
#endif // XP2 scaffold

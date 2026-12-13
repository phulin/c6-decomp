#include "c6/plot_unit_requirements.hpp"

#include "c6/city_requirements.hpp"
#include "c6/clan_actions.hpp"
#include "c6/fortify.hpp"
#include "c6/player_effects.hpp"
#include "c6/relation_requirements.hpp"
#include "c6/requirement_system.hpp"
#include "c6/terrain.hpp"
#include "c6/unit_upgrade.hpp"

namespace c6::requirements {

bool PlotConditions::HasPlot(const Object& o) const {
    return subject.plot && (!has_plot || has_plot(o));
}

PlotCoord PlotConditions::Location(const Object& o) const {
    if (location) return location(o);
    const auto* plot = subject.plot(o);
    return plot ? plot->location : PlotCoord::Default();
}

bool PlotConditions::Fixed(const Object& o) const {
    if (fixed_location) return fixed_location(o);
    return !subject.unit_moves || !subject.unit_moves(o);
}

bool PlotConditions::SameUnit(const Object& o, const Unit& moved) const {
    const auto* instance = unit ? unit(o) : nullptr;
    return instance && unit_lifetime::GetComponentID(*instance) == unit_lifetime::GetComponentID(moved);
}

void PlotPairRequirement::Range(const Parameters& parameters) {
    const auto args = data_.arguments ? data_.arguments(parameters) : PlotArguments{};
    minimum_ = player_effects::AsInt(args.min_range_q8);
    maximum_ = player_effects::AsInt(args.max_range_q8);
}

bool PlotPairRequirement::InRange(PlotCoord a, PlotCoord b) const {
    const auto distance = data_.terrain.world.build.yields.map.GetPlotDistance(a, b);
    return minimum_ <= distance && distance <= maximum_;
}

bool PlotPairRequirement::BothFixed() const {
    return data_.Fixed(GetContext()) && data_.Fixed(GetSubject());
}

// Linux XP2 RVA 0x238bdf0
bool PlotAdjacentToOwner::OnInitialize(const Parameters& p) {
    Range(p);
    events_.Clear();
    if (data_.HasPlot(GetContext()) && data_.HasPlot(GetSubject()) && data_.unit && data_.subject.unit_moves) {
        for (const auto& object : {GetContext(), GetSubject()}) {
            if (!data_.unit(object)) continue;
            if (auto* moved = data_.subject.unit_moves(object))
                events_.handles.push_back(moved->Subscribe(
                    // Linux XP2 RVA 0x2405e60
                    [this] { Invalidate(); }));
        }
    }
    return true;
}

// Linux XP2 RVA 0x238c1d0
State PlotAdjacentToOwner::Test() {
    if (!data_.HasPlot(GetContext()) || !data_.HasPlot(GetSubject())) return NeverMet;
    const auto a = data_.Location(GetContext()), b = data_.Location(GetSubject());
    const bool match = a.IsValid() && b.IsValid() && InRange(a, b);
    if (BothFixed()) return match ? AlwaysMet : NeverMet;
    return match ? Met : NotMet;
}

// Linux XP2 RVA 0x23c4fa0
bool PlotAdjacentToOwnerAtWar::OnInitialize(const Parameters& p) {
    Range(p);
    if (!data_.player || data_.player(GetContext()) == -1 || data_.player(GetSubject()) == -1 ||
        !data_.HasPlot(GetContext()) || !data_.HasPlot(GetSubject()) || !data_.relations) return false;
    events_.Clear();
    if (data_.unit && (data_.unit(GetContext()) || data_.unit(GetSubject()))) {
        events_.handles.push_back(data_.unit_moved.Subscribe(
            // Linux XP2 RVA 0x24173f0
            [this](const PlotUnit& u, PlotCoord, PlotCoord) { OnUnitMoved(u); }));
    }
    events_.handles.push_back(data_.relations->war.Subscribe(
        // Linux XP2 RVA 0x24174d0
        [this](const PlayerView& a, const PlayerView& b, Int, bool) { OnWarDeclared(a.player.id, b.player.id); }));
    events_.handles.push_back(data_.relations->peace.Subscribe(
        // Linux XP2 RVA 0x24175b0
        [this](const PlayerView& a, const PlayerView& b) { OnPeaceDeclared(a.player.id, b.player.id); }));
    return true;
}

// Linux XP2 RVA 0x23c53a0
State PlotAdjacentToOwnerAtWar::Test() {
    if (!data_.player) return NeverMet;
    const auto a = data_.player(GetContext()), b = data_.player(GetSubject());
    if (a == -1 || b == -1 || a == b || !data_.HasPlot(GetContext()) || !data_.HasPlot(GetSubject()))
        return NeverMet;
    if (!InRange(data_.Location(GetContext()), data_.Location(GetSubject())))
        return BothFixed() ? NeverMet : NotMet;
    return data_.relations && data_.relations->IsAtWarWith(a, b) ? Met : NotMet;
}

// Linux XP2 RVA 0x23c54e0
void PlotAdjacentToOwnerAtWar::OnUnitMoved(const PlotUnit& unit) {
    if (data_.SameUnit(GetContext(), unit)) Invalidate();
    if (data_.SameUnit(GetSubject(), unit)) Invalidate();
}

// Linux XP2 RVA 0x23c5590
void PlotAdjacentToOwnerAtWar::OnWarDeclared(Int first, Int second) {
    const auto player = data_.player(GetContext());
    if (player != -1 && (player == first || player == second)) Invalidate();
}

// Linux XP2 RVA 0x23c5600
void PlotAdjacentToOwnerAtWar::OnPeaceDeclared(Int first, Int second) {
    const auto player = data_.player(GetContext());
    if (player != -1 && (player == first || player == second)) Invalidate();
}

// Linux XP2 RVA 0x23c4b00
bool PlotAdjacentFriendlyTerritory::AdjacentPlotRequirement_OnInitialize(const Parameters&) {
    events_.Clear();
    events_.handles.push_back(data_.annexed.Subscribe(
        // Linux XP2 RVA 0x2417150
        [this](const Plot* plot) { OnPlotAnnexed(plot); }));
    return true;
}

// Linux XP2 RVA 0x23c4bb0
void PlotAdjacentFriendlyTerritory::OnPlotAnnexed(const Plot* plot) {
    if (plot) SetState(true);
}

// Linux XP2 RVA 0x23c4bc0
State PlotAdjacentFriendlyTerritory::TestAdjacentPlot(const Plot*, const Plot* plot) {
    const auto* unit = data_.unit ? data_.unit(GetContext()) : nullptr;
    if (!unit || !plot) return NotMet;
    const auto& tile = data_.terrain.world.build.game.plots.at(plot->index);
    const unit_upgrade::Territory local{};
    const auto& territory = data_.territory ? *data_.territory : local;
    return territory.GetDiplomaticTerritory(unit->GetOwner(), &tile) == 1 ? Met : NotMet;
}

// Linux XP2 RVA 0x23c81c0
bool PlotUnitCityHasAnyDistrict::OnInitialize(const Parameters& p) {
    functioning_ = Arguments(p).must_be_functioning;
    if (!data_.HasPlot(GetSubject())) return false;
    events_.Clear();
    if (!data_.unit || !data_.unit(GetSubject())) return true;
    WatchDistricts(functioning_,
        // Linux XP2 RVA 0x2418c90
        [this](const DistrictWork& district) { OnDistrictUpdated(&district); },
        // Linux XP2 RVA 0x2418d70
        [this](const DistrictWork& district) { OnDistrictUpdated(&district); });
    events_.handles.push_back(data_.unit_moved.Subscribe(
        // Linux XP2 RVA 0x2418bb0
        [this](const PlotUnit& u, PlotCoord, PlotCoord) { OnUnitMoved(u); }));
    return true;
}

// Linux XP2 RVA 0x23c85d0
State PlotUnitCityHasAnyDistrict::Test() {
    if (!data_.HasPlot(GetContext())) return NotMet;
    const auto location = data_.Location(GetContext());
    return location.IsValid() ? TestPlot(data_.terrain.world.build.yields.map.GetPlot(location)) : NotMet;
}

State PlotUnitCityHasAnyDistrict::TestPlot(const Plot* plot) {
    const auto* district = DistrictAt(plot);
    if (!Districts().IsActive(district) || (functioning_ && !Districts().IsFunctioning(district))) return NotMet;
    const auto type = Hash(district->GetType());
    const auto& defs = Definitions().districts;
    return type < defs.size() && !defs[type].internal_only ? Met : NotMet;
}

// Linux XP2 RVA 0x23c8680
void PlotUnitCityHasAnyDistrict::OnUnitMoved(const PlotUnit& unit) {
    if (data_.SameUnit(GetSubject(), unit)) Invalidate();
}

// Linux XP2 RVA 0x23c86f0
void PlotUnitCityHasAnyDistrict::OnDistrictUpdated(const DistrictWork* district) {
    if (district) RefreshDistrict(*district);
}

// Linux XP2 RVA 0x23c8850
bool PlotUnitCityHasDistrictSameOwner::PlotRequirement_OnInitialize(const Parameters& p) {
    const auto args = Arguments(p);
    district_ = args.district;
    exact_ = args.exact_match;
    functioning_ = args.must_be_functioning;
    if (!data_.HasPlot(GetSubject()) || district_ == -1) return false;
    WatchDistricts(functioning_,
        // Linux XP2 RVA 0x2418e50
        [this](const DistrictWork& district) { OnDistrictUpdated(&district); },
        // Linux XP2 RVA 0x2418f30
        [this](const DistrictWork& district) { OnDistrictUpdated(&district); });
    return true;
}

// Linux XP2 RVA 0x23c8c40
State PlotUnitCityHasDistrictSameOwner::TestPlot(const Plot* plot) {
    const auto* unit = data_.unit ? data_.unit(GetSubject()) : nullptr;
    if (!unit) return NeverMet;
    if (!plot) return NotMet;
    const auto& tile = Tile(*plot);
    if (tile.owner == -1 || tile.owner != unit->GetOwner()) return NotMet;
    const auto* city = data_.terrain.world.build.yields.FindCity(tile.owner, tile.city_id);
    return city && city->HasDistrict(Definitions(), district_, functioning_, !exact_) ? Met : NotMet;
}

// Linux XP2 RVA 0x23c8d10
void PlotUnitCityHasDistrictSameOwner::OnDistrictUpdated(const DistrictWork* district) {
    if (!district || !data_.HasPlot(GetSubject())) return;
    const auto* plot = queries_.plot(GetSubject());
    if (!plot) return;
    const auto& rules = data_.terrain.world.build.yields;
    const auto* city = data_.terrain.world.Find(district->GetOwner(rules), district->GetCityID());
    const auto& tile = Tile(*plot);
    if (city && city->key == WorkerCityID{tile.owner, tile.city_id}) Invalidate();
}

// Linux XP2 RVA 0x23c8dc0
bool PlotUnitEmbarked::PlotRequirement_OnInitialize(const Parameters&) {
    events_.Clear();
    events_.handles.push_back(data_.unit_moved.Subscribe(
        // Linux XP2 RVA 0x2419010
        [this](const PlotUnit&, PlotCoord, PlotCoord) { OnUnitMoved(); }));
    return true;
}

// Linux XP2 RVA 0x23c8ef0
State PlotUnitEmbarked::TestPlot(const Plot* plot) {
    const auto& grants = data_.terrain.world.build.game.grants;
    if (!plot || initialization::GetUnitCount(grants, *plot) <= 0) return NeverMet;
    // XP2 passes the sentinel layer, whose ordinary lookup returns the container's empty vector.
    for (const auto& key : grants.occupants.GetUnits(plot->location, -1)) {
        const auto& movement = grants.players.at(key.owner).movement;
        if (movement.units.at(key.id).IsEmbarked()) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23c8fd0
void PlotUnitEmbarked::OnUnitMoved() {
    if (!data_.HasPlot(GetSubject())) return;
    const auto* plot = queries_.plot(GetSubject());
    const auto& grants = data_.terrain.world.build.game.grants;
    if (plot && initialization::GetUnitCount(grants, *plot) > 0 && Tile(*plot).IsWater(Definitions()) &&
        data_.SubjectAt(GetSubject(), plot)) Invalidate();
}

namespace {

using Grants = initialization::StartingGrants;
using Key = initialization::Occupant;

const PlotUnit* Lookup(Grants& grants, Key key) {
    if (key.owner == -1 || key.id == UINT32_MAX) return nullptr;
    auto it = grants.players.find(key.owner);
    return it == grants.players.end() ? nullptr : it->second.FindByID(key.id);
}

bool Friendly(const unit_upgrade::Territory* territory, int observer, int owner) {
    if (owner == observer) return true;
    return territory && ((territory->suzerain && territory->suzerain(owner) == observer) ||
                         (territory->allied && territory->allied(owner, observer)));
}

template<class Match>
State ScanNeighborhood(PlotConditions& data, PlotCoord center, bool include_center, Match matches) {
    if (!center.IsValid()) return NotMet;
    auto& build = data.terrain.world.build;
    auto& grants = build.game.grants;
    const auto layers = grants.occupants.GetLayerCount();
    const auto found = [&](PlotCoord location) {
        for (int layer = 0; layer < layers; ++layer) {
            for (auto key : grants.occupants.GetUnitsByIndex(location, layer)) {
                const auto* unit = Lookup(grants, key);
                if (unit && matches(*unit)) return true;
            }
        }
        return false;
    };
    if (include_center && found(center)) return Met;
    for (int dir = 0; dir < 6; ++dir) {
        const auto* plot = build.yields.map.GetAdjacentPlot(center, dir);
        if (plot && found(plot->location)) return Met;
    }
    return NotMet;
}

bool HasBuildUnit(Grants& grants, std::span<const Key> keys, int type) {
    for (auto key : keys) {
        const auto* unit = Lookup(grants, key);
        if (unit && unit->GetType() == grants.players.at(unit->GetOwner()).GetBuildUnit(type)) return true;
    }
    return false;
}

} // namespace

// Linux XP2 RVA 0x24269d0
const PlotUnit* PlotPairRequirement::CascadeUnit() const {
    if (!data_.unit) return nullptr;
    const auto* unit = data_.unit(GetSubject());
    return unit ? unit : data_.unit(GetContext());
}

// Linux XP2 RVA 0x2426a00
std::int32_t PlotPairRequirement::CascadePlayer() const {
    if (!data_.player) return -1;
    auto player = data_.player(GetSubject());
    return player != -1 ? player : data_.player(GetContext());
}

const Map::Plot* PlotPairRequirement::ContextUnitPlot() const {
    if (!data_.HasPlot(GetContext()) || !data_.unit) return nullptr;
    const auto* unit = data_.unit(GetContext());
    return unit ? data_.terrain.world.build.yields.map.GetPlot(unit->GetLocation()) : nullptr;
}

void PlotPairRequirement::MovedInRange(PlotCoord from, PlotCoord to, bool include_center) {
    const auto center = data_.Location(GetSubject());
    if (!center.IsValid() || !to.IsValid()) return;
    if (to == center) {
        if (include_center) SetState(Met, true);
        else Invalidate();
        return;
    }
    bool leaving = false;
    for (int dir = 0; dir < 6; ++dir) {
        const auto neighbor = data_.terrain.world.build.yields.map.GetAdjacentPlotLocation(center, dir);
        if (from == neighbor) leaving = true;
        if (to == neighbor) return SetState(Met, true);
    }
    if (leaving || from == center) Invalidate();
}

// Linux XP2 RVA 0x238a5d0
bool PlotAdjacentFriendlyUnitTagMatches::OnInitialize(const Parameters& p) {
    const auto args = data_.arguments ? data_.arguments(p) : PlotArguments{};
    center_ = args.include_center.value_or(true);
    std::uint32_t tag = 0;
    if (args.tag.empty() || !data_.tags || !data_.HasPlot(GetSubject()) ||
        !data_.tags->GetTagLookupId(args.tag.c_str(), tag)) return false;
    const auto& defs = data_.terrain.world.build.game.grants.types;
    types_.clear();
    types_.reserve(defs.size());
    for (const auto& type : defs) types_.push_back(data_.tags->HasTag(type.hash, tag));
    events_.Clear();
    if (!data_.Fixed(GetSubject())) {
        events_.handles.push_back(data_.unit_moved.Subscribe(
            // Linux XP2 RVA 0x2405860
            [this](const PlotUnit& u, PlotCoord from, PlotCoord to) { OnUnitMoved(u, from, to); }));
    }
    return true;
}

bool PlotAdjacentFriendlyUnitTagMatches::Tagged(const PlotUnit& unit) const {
    auto type = static_cast<std::uint32_t>(unit.GetType());
    return type < types_.size() && types_[type];
}

// Linux XP2 RVA 0x238a8f0
State PlotAdjacentFriendlyUnitTagMatches::Test() {
    if (!data_.HasPlot(GetContext()) || !data_.player) return NotMet;
    const auto observer = data_.player(GetContext());
    if (observer == -1) return NotMet;
    return ScanNeighborhood(data_, data_.Location(GetContext()), center_, [&](const PlotUnit& unit) {
        return unit.GetOwner() != -1 && Tagged(unit) && IsFriendlyUnit(observer, unit.GetOwner());
    });
}

// Linux XP2 RVA 0x238abd0
bool PlotAdjacentFriendlyUnitTagMatches::IsFriendlyUnit(Int observer, Int owner) const {
    return Friendly(data_.territory, observer, owner);
}

// Linux XP2 RVA 0x238ac20
void PlotAdjacentFriendlyUnitTagMatches::OnUnitMoved(const PlotUnit& unit, PlotCoord from, PlotCoord to) {
    const auto* bound = CascadeUnit();
    if (bound && unit_lifetime::GetComponentID(*bound) == unit_lifetime::GetComponentID(unit))
        return Invalidate();
    const auto observer = CascadePlayer();
    if (observer == -1 || !data_.HasPlot(GetSubject()) || !Tagged(unit) ||
        !IsFriendlyUnit(observer, unit.GetOwner())) return;
    MovedInRange(from, to, center_);
}

// Linux XP2 RVA 0x238aec0
bool PlotAdjacentFriendlyUnitTypeMatches::OnInitialize(const Parameters& p) {
    const auto args = data_.arguments ? data_.arguments(p) : PlotArguments{};
    type_ = args.unit_type;
    center_ = args.include_center.value_or(false);
    if (!data_.HasPlot(GetSubject()) || type_ == -1) return false;
    events_.Clear();
    if (!data_.Fixed(GetSubject())) {
        events_.handles.push_back(data_.unit_moved.Subscribe(
            // Linux XP2 RVA 0x2405940
            [this](const PlotUnit& u, PlotCoord from, PlotCoord to) { OnUnitMoved(u, from, to); }));
    }
    return true;
}

// Linux XP2 RVA 0x238b0b0
State PlotAdjacentFriendlyUnitTypeMatches::Test() {
    if (!data_.HasPlot(GetSubject())) return NotMet;
    const auto observer = CascadePlayer();
    if (observer == -1) return NotMet;
    return ScanNeighborhood(data_, data_.Location(GetSubject()), center_,
        [&](const PlotUnit& unit) { return TestUnit(observer, unit); });
}

// Linux XP2 RVA 0x238b300
bool PlotAdjacentFriendlyUnitTypeMatches::TestUnit(Int observer, const PlotUnit& unit) const {
    const auto owner = unit.GetOwner();
    if (owner == -1) return false;
    const auto& grants = data_.terrain.world.build.game.grants;
    return (unit.GetType() == type_ || unit.GetType() == grants.players.at(owner).GetBuildUnit(type_)) &&
        IsFriendlyUnit(observer, owner);
}

// Linux XP2 RVA 0x238b3a0
void PlotAdjacentFriendlyUnitTypeMatches::OnUnitMoved(const PlotUnit& unit, PlotCoord from, PlotCoord to) {
    const auto* bound = CascadeUnit();
    if (bound && unit_lifetime::GetComponentID(*bound) == unit_lifetime::GetComponentID(unit))
        return Invalidate();
    if (!data_.HasPlot(GetSubject())) return;
    const auto observer = CascadePlayer();
    if (observer == -1 || !TestUnit(observer, unit)) return;
    // Unlike the scan, the type callback always accepts arrival at the center.
    MovedInRange(from, to, true);
}

// Linux XP2 RVA 0x238b540
bool PlotAdjacentFriendlyUnitTypeMatches::IsFriendlyUnit(Int observer, Int owner) const {
    return Friendly(data_.territory, observer, owner);
}

// Linux XP2 RVA 0x238c820
bool PlotAdjacentUnitTypeMatches::OnInitialize(const Parameters& p) {
    type_ = data_.arguments ? data_.arguments(p).unit_type : -1;
    events_.Clear();
    if (data_.HasPlot(GetSubject()) && data_.unit && data_.unit(GetSubject())) {
        events_.handles.push_back(data_.unit_moved.Subscribe(
            // Linux XP2 RVA 0x24061e0
            [this](const PlotUnit& u, PlotCoord, PlotCoord) { OnUnitMoved(u); }));
    }
    return true;
}

// Linux XP2 RVA 0x238c9d0
State PlotAdjacentUnitTypeMatches::Test() {
    const auto* center = ContextUnitPlot();
    if (!center) return NotMet;
    auto& build = data_.terrain.world.build;
    auto& grants = build.game.grants;
    for (Int dir = 0; dir < 6; ++dir) {
        const auto* plot = build.yields.map.GetAdjacentPlot(center->location, dir);
        if (plot && HasBuildUnit(grants, grants.occupants.GetUnits(plot->location), type_)) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x238cb70
void PlotAdjacentUnitTypeMatches::OnUnitMoved(const PlotUnit& unit) {
    if (data_.SameUnit(GetContext(), unit)) Invalidate();
}

// Linux XP2 RVA 0x2390470
bool PlotUnitTypeMatches::OnInitialize(const Parameters& p) {
    const auto args = data_.arguments ? data_.arguments(p) : PlotArguments{};
    type_ = args.unit_type;
    layer_ = player_effects::AsInt(args.layer_q8);
    events_.Clear();
    if (data_.HasPlot(GetSubject()) && data_.unit && data_.unit(GetSubject())) {
        events_.handles.push_back(data_.unit_moved.Subscribe(
            // Linux XP2 RVA 0x2407900
            [this](const PlotUnit& u, PlotCoord, PlotCoord) { OnUnitMoved(u); }));
    }
    return true;
}

// Linux XP2 RVA 0x2390680
State PlotUnitTypeMatches::Test() {
    const auto* center = ContextUnitPlot();
    if (!center) return NotMet;
    auto& grants = data_.terrain.world.build.game.grants;
    return HasBuildUnit(grants, grants.occupants.GetUnits(center->location, layer_), type_) ? Met : NotMet;
}

// Linux XP2 RVA 0x23907c0
void PlotUnitTypeMatches::OnUnitMoved(const PlotUnit& unit) {
    if (data_.SameUnit(GetContext(), unit)) Invalidate();
}

// Linux XP2 RVA 0x23c7c10
bool PlotNearbyFriendlyUnitTagMatches::OnInitialize(const Parameters& p) {
    matched_ = false;
    const auto args = data_.arguments ? data_.arguments(p) : PlotArguments{};
    tag_ = args.tag;
    minimum_ = player_effects::AsInt(args.min_range_q8);
    maximum_ = player_effects::AsInt(args.max_range_q8);
    events_.Clear();
    if (data_.HasPlot(GetSubject()) && data_.unit && data_.unit(GetSubject())) {
        events_.handles.push_back(data_.unit_moved.Subscribe(
            // Linux XP2 RVA 0x2418ad0
            [this](const PlotUnit& u, PlotCoord, PlotCoord) { OnUnitMoved(u); }));
    }
    return true;
}

// Linux XP2 RVA 0x23c7f20
State PlotNearbyFriendlyUnitTagMatches::Test() {
    if (!matched_) {
        const auto* unit = data_.unit ? data_.unit(GetSubject()) : nullptr;
        if (!unit) return NeverMet;
        if (const auto* row = unit->GetDefinition(data_.terrain.world.build.game.grants)) {
            if (!data_.tags || !data_.tags->HasTag(row->hash, tag_)) return NeverMet;
            matched_ = true;
        }
    }
    if (!data_.HasPlot(GetContext()) || !data_.HasPlot(GetSubject())) return NeverMet;
    const auto a = data_.Location(GetContext()), b = data_.Location(GetSubject());
    return a.IsValid() && b.IsValid() && InRange(a, b) ? Met : NotMet;
}

// Linux XP2 RVA 0x23c80a0
void PlotNearbyFriendlyUnitTagMatches::OnUnitMoved(const PlotUnit& unit) {
    if (data_.SameUnit(GetContext(), unit) || data_.SameUnit(GetSubject(), unit)) Invalidate();
}

// Linux XP2 RVA 0x2390090
bool PlotUnitFlanked::PlotRequirement_OnInitialize(const Parameters&) {
    events_.Clear();
    events_.handles.push_back(data_.unit_moved.Subscribe(
        // Linux XP2 RVA 0x2407820
        [this](const PlotUnit&, PlotCoord, PlotCoord) { OnUnitMoved(); }));
    return true;
}

// Linux XP2 RVA 0x23901c0
State PlotUnitFlanked::TestPlot(const Plot*) {
    if (!data_.HasPlot(GetContext()) || !data_.player || data_.player(GetContext()) == -1) return NeverMet;
    const auto center = data_.Location(GetContext());
    auto& build = data_.terrain.world.build;
    auto& grants = build.game.grants;
    auto occupants = grants.occupants.GetUnits(center, 0);
    for (auto key : std::vector<Key>(occupants.begin(), occupants.end())) {
        const auto* target = Lookup(grants, key);
        if (!target) continue;
        int count = 0;
        for (Int dir = 0; dir < 6; ++dir) {
            const auto* plot = build.yields.map.GetAdjacentPlot(center, dir);
            if (!plot) continue;
            for (auto other : grants.occupants.GetUnits(plot->location, 0)) {
                const auto* unit = Lookup(grants, other);
                if (!unit) continue;
                const auto& movement = grants.players.at(unit->GetOwner()).movement;
                if (fortify::IsCombat(movement.units.at(unit->GetID())) && !unit->operations.IsDelayedDeath() &&
                    unit->GetOwner() != target->GetOwner()) ++count;
            }
        }
        if (count >= 2) return Met;
    }
    return NeverMet;
}

// Linux XP2 RVA 0x23903e0
void PlotUnitFlanked::OnUnitMoved() {
    if (!data_.HasPlot(GetSubject())) return;
    const auto* plot = queries_.plot(GetSubject());
    const auto& grants = data_.terrain.world.build.game.grants;
    if (plot && initialization::GetUnitCount(grants, *plot) > 0 && Tile(*plot).IsWater(Definitions()) &&
        data_.SubjectAt(GetSubject(), plot)) Invalidate();
}

// Linux XP2 RVA 0x238bdd0
std::string_view PlotAdjacentToOwner::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_OWNER"; }

// Linux XP2 RVA 0x23c4ae0
std::string_view PlotAdjacentFriendlyTerritory::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_TERRITORY"; }

// Linux XP2 RVA 0x23c4f80
std::string_view PlotAdjacentToOwnerAtWar::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_OWNER_AT_WAR"; }

// Linux XP2 RVA 0x23c8150
std::string_view PlotUnitCityHasAnyDistrict::GetTypeName() { return "REQUIREMENT_PLOT_UNIT_CITY_HAS_ANY_DISTRICT"; }

// Linux XP2 RVA 0x23c8750
std::string_view PlotUnitCityHasDistrictSameOwner::GetTypeName() { return "REQUIREMENT_PLOT_UNIT_CITY_HAS_DISTRICT_SAME_OWNER"; }

// Linux XP2 RVA 0x23c8da0
std::string_view PlotUnitEmbarked::GetTypeName() { return "REQUIREMENT_PLOT_UNIT_EMBARKED"; }

// Linux XP2 RVA 0x238a530
std::string_view PlotAdjacentFriendlyUnitTagMatches::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_UNIT_TAG_MATCHES"; }

// Linux XP2 RVA 0x238ae10
std::string_view PlotAdjacentFriendlyUnitTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_UNIT_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238c800
std::string_view PlotAdjacentUnitTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_UNIT_TYPE_MATCHES"; }

// Linux XP2 RVA 0x2390450
std::string_view PlotUnitTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_UNIT_TYPE_MATCHES"; }

// Linux XP2 RVA 0x23c7bf0
std::string_view PlotNearbyFriendlyUnitTagMatches::GetTypeName() { return "REQUIREMENT_PLOT_NEARBY_UNIT_TAG_MATCHES"; }

// Linux XP2 RVA 0x2390070
std::string_view PlotUnitFlanked::GetTypeName() { return "REQUIREMENT_PLOT_UNIT_FLANKED"; }

bool PlotConditions::RegisterUnitPlot(modifiers::RequirementSystem& system, std::uint32_t type, std::string_view name) {
    modifiers::RequirementSystem::Factory factory;
    if (name == PlotAdjacentToOwner::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentToOwner>(*this); };
    else if (name == PlotAdjacentFriendlyTerritory::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentFriendlyTerritory>(*this); };
    else if (name == PlotAdjacentToOwnerAtWar::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentToOwnerAtWar>(*this); };
    else if (name == PlotUnitCityHasAnyDistrict::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotUnitCityHasAnyDistrict>(*this); };
    else if (name == PlotUnitCityHasDistrictSameOwner::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotUnitCityHasDistrictSameOwner>(*this); };
    else if (name == PlotUnitEmbarked::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotUnitEmbarked>(*this); };
    else if (name == PlotAdjacentFriendlyUnitTagMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentFriendlyUnitTagMatches>(*this); };
    else if (name == PlotAdjacentFriendlyUnitTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentFriendlyUnitTypeMatches>(*this); };
    else if (name == PlotAdjacentUnitTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentUnitTypeMatches>(*this); };
    else if (name == PlotUnitTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotUnitTypeMatches>(*this); };
    else if (name == PlotNearbyFriendlyUnitTagMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotNearbyFriendlyUnitTagMatches>(*this); };
    else if (name == PlotUnitFlanked::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotUnitFlanked>(*this); };
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentFriendlyTerritory
// XP2 pending 0x25d32c0
c6::requirements::PlotAdjacentFriendlyTerritory::PlotAdjacentFriendlyTerritory() {
    throw "TODO: reconstruct 0x25d32c0";
}
// XP2 pending 0x23c4a60
c6::requirements::PlotAdjacentFriendlyTerritory::~PlotAdjacentFriendlyTerritory() {
    throw "TODO: reconstruct 0x23c4a60";
}
// XP2 pending 0x23c4ac0
c6::requirements::PlotAdjacentFriendlyTerritory::~PlotAdjacentFriendlyTerritory() {
    throw "TODO: reconstruct 0x23c4ac0";
}
// XP2 pending 0x23c4af0
void c6::requirements::PlotAdjacentFriendlyTerritory::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c4af0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches
// XP2 pending 0x253aba0
c6::requirements::PlotAdjacentFriendlyUnitTagMatches::PlotAdjacentFriendlyUnitTagMatches() {
    throw "TODO: reconstruct 0x253aba0";
}
// XP2 pending 0x238a860
c6::requirements::PlotAdjacentFriendlyUnitTagMatches::~PlotAdjacentFriendlyUnitTagMatches() {
    throw "TODO: reconstruct 0x238a860";
}
// XP2 pending 0x238a8d0
c6::requirements::PlotAdjacentFriendlyUnitTagMatches::~PlotAdjacentFriendlyUnitTagMatches() {
    throw "TODO: reconstruct 0x238a8d0";
}
// XP2 pending 0x238a540
void c6::requirements::PlotAdjacentFriendlyUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238a540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches
// XP2 pending 0x253b9f0
c6::requirements::PlotAdjacentFriendlyUnitTypeMatches::PlotAdjacentFriendlyUnitTypeMatches() {
    throw "TODO: reconstruct 0x253b9f0";
}
// XP2 pending 0x238b030
c6::requirements::PlotAdjacentFriendlyUnitTypeMatches::~PlotAdjacentFriendlyUnitTypeMatches() {
    throw "TODO: reconstruct 0x238b030";
}
// XP2 pending 0x238b090
c6::requirements::PlotAdjacentFriendlyUnitTypeMatches::~PlotAdjacentFriendlyUnitTypeMatches() {
    throw "TODO: reconstruct 0x238b090";
}
// XP2 pending 0x238ae20
void c6::requirements::PlotAdjacentFriendlyUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238ae20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToOwner
// XP2 pending 0x253f490
c6::requirements::PlotAdjacentToOwner::PlotAdjacentToOwner() {
    throw "TODO: reconstruct 0x253f490";
}
// XP2 pending 0x238c130
c6::requirements::PlotAdjacentToOwner::~PlotAdjacentToOwner() {
    throw "TODO: reconstruct 0x238c130";
}
// XP2 pending 0x238c1b0
c6::requirements::PlotAdjacentToOwner::~PlotAdjacentToOwner() {
    throw "TODO: reconstruct 0x238c1b0";
}
// XP2 pending 0x238bde0
void c6::requirements::PlotAdjacentToOwner::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238bde0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToOwnerAtWar
// XP2 pending 0x25d4310
c6::requirements::PlotAdjacentToOwnerAtWar::PlotAdjacentToOwnerAtWar() {
    throw "TODO: reconstruct 0x25d4310";
}
// XP2 pending 0x23c52d0
c6::requirements::PlotAdjacentToOwnerAtWar::~PlotAdjacentToOwnerAtWar() {
    throw "TODO: reconstruct 0x23c52d0";
}
// XP2 pending 0x23c5380
c6::requirements::PlotAdjacentToOwnerAtWar::~PlotAdjacentToOwnerAtWar() {
    throw "TODO: reconstruct 0x23c5380";
}
// XP2 pending 0x23c4f90
void c6::requirements::PlotAdjacentToOwnerAtWar::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c4f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentUnitTypeMatches
// XP2 pending 0x2540d00
c6::requirements::PlotAdjacentUnitTypeMatches::PlotAdjacentUnitTypeMatches() {
    throw "TODO: reconstruct 0x2540d00";
}
// XP2 pending 0x238c950
c6::requirements::PlotAdjacentUnitTypeMatches::~PlotAdjacentUnitTypeMatches() {
    throw "TODO: reconstruct 0x238c950";
}
// XP2 pending 0x238c9b0
c6::requirements::PlotAdjacentUnitTypeMatches::~PlotAdjacentUnitTypeMatches() {
    throw "TODO: reconstruct 0x238c9b0";
}
// XP2 pending 0x238c810
void c6::requirements::PlotAdjacentUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238c810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches
// XP2 pending 0x25d98c0
c6::requirements::PlotNearbyFriendlyUnitTagMatches::PlotNearbyFriendlyUnitTagMatches() {
    throw "TODO: reconstruct 0x25d98c0";
}
// XP2 pending 0x23c7e90
c6::requirements::PlotNearbyFriendlyUnitTagMatches::~PlotNearbyFriendlyUnitTagMatches() {
    throw "TODO: reconstruct 0x23c7e90";
}
// XP2 pending 0x23c7f00
c6::requirements::PlotNearbyFriendlyUnitTagMatches::~PlotNearbyFriendlyUnitTagMatches() {
    throw "TODO: reconstruct 0x23c7f00";
}
// XP2 pending 0x23c7c00
void c6::requirements::PlotNearbyFriendlyUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c7c00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitCityHasAnyDistrict
// XP2 pending 0x25da120
c6::requirements::PlotUnitCityHasAnyDistrict::PlotUnitCityHasAnyDistrict() {
    throw "TODO: reconstruct 0x25da120";
}
// XP2 pending 0x23c84c0
c6::requirements::PlotUnitCityHasAnyDistrict::~PlotUnitCityHasAnyDistrict() {
    throw "TODO: reconstruct 0x23c84c0";
}
// XP2 pending 0x23c85b0
c6::requirements::PlotUnitCityHasAnyDistrict::~PlotUnitCityHasAnyDistrict() {
    throw "TODO: reconstruct 0x23c85b0";
}
// XP2 pending 0x23c8160
void c6::requirements::PlotUnitCityHasAnyDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c8160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner
// XP2 pending 0x25da9d0
c6::requirements::PlotUnitCityHasDistrictSameOwner::PlotUnitCityHasDistrictSameOwner() {
    throw "TODO: reconstruct 0x25da9d0";
}
// XP2 pending 0x23c8b50
c6::requirements::PlotUnitCityHasDistrictSameOwner::~PlotUnitCityHasDistrictSameOwner() {
    throw "TODO: reconstruct 0x23c8b50";
}
// XP2 pending 0x23c8c20
c6::requirements::PlotUnitCityHasDistrictSameOwner::~PlotUnitCityHasDistrictSameOwner() {
    throw "TODO: reconstruct 0x23c8c20";
}
// XP2 pending 0x23c8760
void c6::requirements::PlotUnitCityHasDistrictSameOwner::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c8760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitEmbarked
// XP2 pending 0x25db230
c6::requirements::PlotUnitEmbarked::PlotUnitEmbarked() {
    throw "TODO: reconstruct 0x25db230";
}
// XP2 pending 0x23c8e70
c6::requirements::PlotUnitEmbarked::~PlotUnitEmbarked() {
    throw "TODO: reconstruct 0x23c8e70";
}
// XP2 pending 0x23c8ed0
c6::requirements::PlotUnitEmbarked::~PlotUnitEmbarked() {
    throw "TODO: reconstruct 0x23c8ed0";
}
// XP2 pending 0x23c8db0
void c6::requirements::PlotUnitEmbarked::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c8db0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitFlanked
// XP2 pending 0x254cde0
c6::requirements::PlotUnitFlanked::PlotUnitFlanked() {
    throw "TODO: reconstruct 0x254cde0";
}
// XP2 pending 0x2390140
c6::requirements::PlotUnitFlanked::~PlotUnitFlanked() {
    throw "TODO: reconstruct 0x2390140";
}
// XP2 pending 0x23901a0
c6::requirements::PlotUnitFlanked::~PlotUnitFlanked() {
    throw "TODO: reconstruct 0x23901a0";
}
// XP2 pending 0x2390080
void c6::requirements::PlotUnitFlanked::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2390080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitTypeMatches
// XP2 pending 0x254d5f0
c6::requirements::PlotUnitTypeMatches::PlotUnitTypeMatches() {
    throw "TODO: reconstruct 0x254d5f0";
}
// XP2 pending 0x2390600
c6::requirements::PlotUnitTypeMatches::~PlotUnitTypeMatches() {
    throw "TODO: reconstruct 0x2390600";
}
// XP2 pending 0x2390660
c6::requirements::PlotUnitTypeMatches::~PlotUnitTypeMatches() {
    throw "TODO: reconstruct 0x2390660";
}
// XP2 pending 0x2390460
void c6::requirements::PlotUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2390460";
}
#endif // XP2 scaffold

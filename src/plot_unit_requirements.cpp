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
// XP2 pending 0x23c4a60
c6::requirements::PlotAdjacentFriendlyTerritory::~PlotAdjacentFriendlyTerritory() {
    /* XP2 assembly
    0x23c4a60: push   r15
    0x23c4a62: push   r14
    0x23c4a64: push   rbx
    0x23c4a65: mov    rbx,rdi
    0x23c4a68: mov    rax,QWORD PTR [rip+0x174ddf9]        # 3b12868 <vtable for GameEffects::Requirements::PlotAdjacentFriendlyTerritory+0xdd688>
    0x23c4a6f: add    rax,0x10
    0x23c4a73: mov    QWORD PTR [rbx],rax
    0x23c4a76: lea    r14,[rbx+0xa8]
    0x23c4a7d: mov    rdi,r14
    0x23c4a80: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c4a85: mov    rdi,r14
    0x23c4a88: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4a8d: mov    rdi,rbx
    0x23c4a90: pop    rbx
    0x23c4a91: pop    r14
    0x23c4a93: pop    r15
    0x23c4a95: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c4a9a: mov    r15,rax
    0x23c4a9d: mov    rdi,r14
    0x23c4aa0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4aa5: mov    rdi,rbx
    0x23c4aa8: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c4aad: mov    rdi,r15
    0x23c4ab0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c4a60";
}
// XP2 pending 0x23c4ac0
c6::requirements::PlotAdjacentFriendlyTerritory::~PlotAdjacentFriendlyTerritory() {
    /* XP2 assembly
    0x23c4ac0: push   rbx
    0x23c4ac1: mov    rbx,rdi
    0x23c4ac4: call   1f0af10 <GameEffects::Requirements::PlotAdjacentFriendlyTerritory::~PlotAdjacentFriendlyTerritory()@plt>
    0x23c4ac9: mov    rdi,rbx
    0x23c4acc: pop    rbx
    0x23c4acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c4ac0";
}
// XP2 pending 0x23c4af0
void c6::requirements::PlotAdjacentFriendlyTerritory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c4af0: ret
    */
    throw "TODO: reconstruct 0x23c4af0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches
// XP2 pending 0x238a860
c6::requirements::PlotAdjacentFriendlyUnitTagMatches::~PlotAdjacentFriendlyUnitTagMatches() {
    /* XP2 assembly
    0x238a860: push   r15
    0x238a862: push   r14
    0x238a864: push   rbx
    0x238a865: mov    rbx,rdi
    0x238a868: mov    rax,QWORD PTR [rip+0x178cad9]        # 3b17348 <vtable for GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches+0xe90f8>
    0x238a86f: add    rax,0x10
    0x238a873: mov    QWORD PTR [rbx],rax
    0x238a876: lea    r14,[rbx+0xa8]
    0x238a87d: mov    rdi,r14
    0x238a880: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a885: mov    rdi,r14
    0x238a888: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a88d: lea    rdi,[rbx+0x88]
    0x238a894: call   1eba290 <std::__1::vector<bool, std::__1::allocator<bool> >::~vector()@plt>
    0x238a899: mov    rdi,rbx
    0x238a89c: pop    rbx
    0x238a89d: pop    r14
    0x238a89f: pop    r15
    0x238a8a1: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238a8a6: mov    r15,rax
    0x238a8a9: mov    rdi,r14
    0x238a8ac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a8b1: lea    rdi,[rbx+0x88]
    0x238a8b8: call   1eba290 <std::__1::vector<bool, std::__1::allocator<bool> >::~vector()@plt>
    0x238a8bd: mov    rdi,rbx
    0x238a8c0: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238a8c5: mov    rdi,r15
    0x238a8c8: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238a860";
}
// XP2 pending 0x238a8d0
c6::requirements::PlotAdjacentFriendlyUnitTagMatches::~PlotAdjacentFriendlyUnitTagMatches() {
    /* XP2 assembly
    0x238a8d0: push   rbx
    0x238a8d1: mov    rbx,rdi
    0x238a8d4: call   1e8fda0 <GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches::~PlotAdjacentFriendlyUnitTagMatches()@plt>
    0x238a8d9: mov    rdi,rbx
    0x238a8dc: pop    rbx
    0x238a8dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238a8d0";
}
// XP2 pending 0x238a540
void c6::requirements::PlotAdjacentFriendlyUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238a540: push   rbx
    0x238a541: mov    rbx,rdi
    0x238a544: lea    rsi,[rip+0xb1293a]        # 2e9ce85 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7755>
    0x238a54b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x238a550: mov    rdi,rbx
    0x238a553: call   1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    0x238a558: lea    rsi,[rip+0xbfec32]        # 2f89191 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x171>
    0x238a55f: mov    rdi,rbx
    0x238a562: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x238a567: lea    rsi,[rip+0xb1297a]        # 2e9cee8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x77b8>
    0x238a56e: mov    rdi,rax
    0x238a571: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x238a576: lea    rsi,[rip+0xbf54e0]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x238a57d: mov    rdi,rax
    0x238a580: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x238a585: mov    rdi,rax
    0x238a588: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x238a58d: lea    rsi,[rip+0xb1296e]        # 2e9cf02 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x77d2>
    0x238a594: mov    rdi,rbx
    0x238a597: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x238a59c: lea    rsi,[rip+0xb1296d]        # 2e9cf10 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x77e0>
    0x238a5a3: mov    rdi,rax
    0x238a5a6: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x238a5ab: lea    rsi,[rip+0xb0da31]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x238a5b2: mov    rdi,rax
    0x238a5b5: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x238a5ba: lea    rsi,[rip+0xb12979]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x238a5c1: mov    rdi,rax
    0x238a5c4: pop    rbx
    0x238a5c5: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x238a540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches
// XP2 pending 0x238b030
c6::requirements::PlotAdjacentFriendlyUnitTypeMatches::~PlotAdjacentFriendlyUnitTypeMatches() {
    /* XP2 assembly
    0x238b030: push   r15
    0x238b032: push   r14
    0x238b034: push   rbx
    0x238b035: mov    rbx,rdi
    0x238b038: mov    rax,QWORD PTR [rip+0x1794969]        # 3b1f9a8 <vtable for GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches+0xf1688>
    0x238b03f: add    rax,0x10
    0x238b043: mov    QWORD PTR [rbx],rax
    0x238b046: lea    r14,[rbx+0x90]
    0x238b04d: mov    rdi,r14
    0x238b050: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238b055: mov    rdi,r14
    0x238b058: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b05d: mov    rdi,rbx
    0x238b060: pop    rbx
    0x238b061: pop    r14
    0x238b063: pop    r15
    0x238b065: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238b06a: mov    r15,rax
    0x238b06d: mov    rdi,r14
    0x238b070: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b075: mov    rdi,rbx
    0x238b078: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238b07d: mov    rdi,r15
    0x238b080: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238b030";
}
// XP2 pending 0x238b090
c6::requirements::PlotAdjacentFriendlyUnitTypeMatches::~PlotAdjacentFriendlyUnitTypeMatches() {
    /* XP2 assembly
    0x238b090: push   rbx
    0x238b091: mov    rbx,rdi
    0x238b094: call   1ec9cd0 <GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches::~PlotAdjacentFriendlyUnitTypeMatches()@plt>
    0x238b099: mov    rdi,rbx
    0x238b09c: pop    rbx
    0x238b09d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238b090";
}
// XP2 pending 0x238ae20
void c6::requirements::PlotAdjacentFriendlyUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238ae20: push   rbx
    0x238ae21: mov    rbx,rdi
    0x238ae24: lea    rsi,[rip+0xb1205a]        # 2e9ce85 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7755>
    0x238ae2b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x238ae30: mov    rdi,rbx
    0x238ae33: call   1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    0x238ae38: lea    rsi,[rip+0xb7ec3b]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x238ae3f: mov    rdi,rbx
    0x238ae42: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x238ae47: lea    rsi,[rip+0xb12126]        # 2e9cf74 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7844>
    0x238ae4e: mov    rdi,rax
    0x238ae51: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x238ae56: lea    rsi,[rip+0xb0d880]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x238ae5d: mov    rdi,rax
    0x238ae60: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x238ae65: lea    rsi,[rip+0xb104ad]        # 2e9b319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5be9>
    0x238ae6c: mov    rdi,rax
    0x238ae6f: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x238ae74: mov    rdi,rax
    0x238ae77: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x238ae7c: lea    rsi,[rip+0xb1207f]        # 2e9cf02 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x77d2>
    0x238ae83: mov    rdi,rbx
    0x238ae86: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x238ae8b: lea    rsi,[rip+0xb1207e]        # 2e9cf10 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x77e0>
    0x238ae92: mov    rdi,rax
    0x238ae95: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x238ae9a: lea    rsi,[rip+0xb0d142]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x238aea1: mov    rdi,rax
    0x238aea4: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x238aea9: lea    rsi,[rip+0xb0e240]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x238aeb0: mov    rdi,rax
    0x238aeb3: pop    rbx
    0x238aeb4: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x238ae20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToOwner
// XP2 pending 0x238c130
c6::requirements::PlotAdjacentToOwner::~PlotAdjacentToOwner() {
    /* XP2 assembly
    0x238c130: push   r15
    0x238c132: push   r14
    0x238c134: push   rbx
    0x238c135: mov    r15,rdi
    0x238c138: mov    rax,QWORD PTR [rip+0x17901a1]        # 3b1c2e0 <vtable for GameEffects::Requirements::PlotAdjacentToOwner+0xedd10>
    0x238c13f: add    rax,0x10
    0x238c143: mov    QWORD PTR [r15],rax
    0x238c146: lea    r14,[r15+0x90]
    0x238c14d: mov    rdi,r14
    0x238c150: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238c155: lea    rbx,[r15+0xa0]
    0x238c15c: mov    rdi,rbx
    0x238c15f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238c164: mov    rdi,rbx
    0x238c167: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c16c: mov    rdi,r14
    0x238c16f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c174: mov    rdi,r15
    0x238c177: pop    rbx
    0x238c178: pop    r14
    0x238c17a: pop    r15
    0x238c17c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238c181: mov    rbx,rax
    0x238c184: lea    rdi,[r15+0xa0]
    0x238c18b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c190: mov    rdi,r14
    0x238c193: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c198: mov    rdi,r15
    0x238c19b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238c1a0: mov    rdi,rbx
    0x238c1a3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238c130";
}
// XP2 pending 0x238c1b0
c6::requirements::PlotAdjacentToOwner::~PlotAdjacentToOwner() {
    /* XP2 assembly
    0x238c1b0: push   rbx
    0x238c1b1: mov    rbx,rdi
    0x238c1b4: call   1eeecf0 <GameEffects::Requirements::PlotAdjacentToOwner::~PlotAdjacentToOwner()@plt>
    0x238c1b9: mov    rdi,rbx
    0x238c1bc: pop    rbx
    0x238c1bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238c1b0";
}
// XP2 pending 0x238bde0
void c6::requirements::PlotAdjacentToOwner::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238bde0: ret
    */
    throw "TODO: reconstruct 0x238bde0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToOwnerAtWar
// XP2 pending 0x23c52d0
c6::requirements::PlotAdjacentToOwnerAtWar::~PlotAdjacentToOwnerAtWar() {
    /* XP2 assembly
    0x23c52d0: push   r15
    0x23c52d2: push   r14
    0x23c52d4: push   r12
    0x23c52d6: push   rbx
    0x23c52d7: push   rax
    0x23c52d8: mov    r12,rdi
    0x23c52db: mov    rax,QWORD PTR [rip+0x1757626]        # 3b1c908 <vtable for GameEffects::Requirements::PlotAdjacentToOwnerAtWar+0xe7548>
    0x23c52e2: add    rax,0x10
    0x23c52e6: mov    QWORD PTR [r12],rax
    0x23c52ea: lea    r14,[r12+0x90]
    0x23c52f2: mov    rdi,r14
    0x23c52f5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c52fa: lea    r15,[r12+0xa0]
    0x23c5302: mov    rdi,r15
    0x23c5305: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c530a: lea    rbx,[r12+0xb0]
    0x23c5312: mov    rdi,rbx
    0x23c5315: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c531a: mov    rdi,rbx
    0x23c531d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5322: mov    rdi,r15
    0x23c5325: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c532a: mov    rdi,r14
    0x23c532d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5332: mov    rdi,r12
    0x23c5335: add    rsp,0x8
    0x23c5339: pop    rbx
    0x23c533a: pop    r12
    0x23c533c: pop    r14
    0x23c533e: pop    r15
    0x23c5340: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c5345: mov    rbx,rax
    0x23c5348: lea    rdi,[r12+0xb0]
    0x23c5350: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5355: lea    rdi,[r12+0xa0]
    0x23c535d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5362: mov    rdi,r14
    0x23c5365: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c536a: mov    rdi,r12
    0x23c536d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c5372: mov    rdi,rbx
    0x23c5375: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c52d0";
}
// XP2 pending 0x23c5380
c6::requirements::PlotAdjacentToOwnerAtWar::~PlotAdjacentToOwnerAtWar() {
    /* XP2 assembly
    0x23c5380: push   rbx
    0x23c5381: mov    rbx,rdi
    0x23c5384: call   1f592e0 <GameEffects::Requirements::PlotAdjacentToOwnerAtWar::~PlotAdjacentToOwnerAtWar()@plt>
    0x23c5389: mov    rdi,rbx
    0x23c538c: pop    rbx
    0x23c538d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c5380";
}
// XP2 pending 0x23c4f90
void c6::requirements::PlotAdjacentToOwnerAtWar::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c4f90: ret
    */
    throw "TODO: reconstruct 0x23c4f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentUnitTypeMatches
// XP2 pending 0x238c950
c6::requirements::PlotAdjacentUnitTypeMatches::~PlotAdjacentUnitTypeMatches() {
    /* XP2 assembly
    0x238c950: push   r15
    0x238c952: push   r14
    0x238c954: push   rbx
    0x238c955: mov    rbx,rdi
    0x238c958: mov    rax,QWORD PTR [rip+0x178bfa1]        # 3b18900 <vtable for GameEffects::Requirements::PlotAdjacentUnitTypeMatches+0xea170>
    0x238c95f: add    rax,0x10
    0x238c963: mov    QWORD PTR [rbx],rax
    0x238c966: lea    r14,[rbx+0x90]
    0x238c96d: mov    rdi,r14
    0x238c970: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238c975: mov    rdi,r14
    0x238c978: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c97d: mov    rdi,rbx
    0x238c980: pop    rbx
    0x238c981: pop    r14
    0x238c983: pop    r15
    0x238c985: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238c98a: mov    r15,rax
    0x238c98d: mov    rdi,r14
    0x238c990: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c995: mov    rdi,rbx
    0x238c998: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238c99d: mov    rdi,r15
    0x238c9a0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238c950";
}
// XP2 pending 0x238c9b0
c6::requirements::PlotAdjacentUnitTypeMatches::~PlotAdjacentUnitTypeMatches() {
    /* XP2 assembly
    0x238c9b0: push   rbx
    0x238c9b1: mov    rbx,rdi
    0x238c9b4: call   1ecaaf0 <GameEffects::Requirements::PlotAdjacentUnitTypeMatches::~PlotAdjacentUnitTypeMatches()@plt>
    0x238c9b9: mov    rdi,rbx
    0x238c9bc: pop    rbx
    0x238c9bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238c9b0";
}
// XP2 pending 0x238c810
void c6::requirements::PlotAdjacentUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238c810: ret
    */
    throw "TODO: reconstruct 0x238c810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches
// XP2 pending 0x23c7e90
c6::requirements::PlotNearbyFriendlyUnitTagMatches::~PlotNearbyFriendlyUnitTagMatches() {
    /* XP2 assembly
    0x23c7e90: push   r15
    0x23c7e92: push   r14
    0x23c7e94: push   rbx
    0x23c7e95: mov    rbx,rdi
    0x23c7e98: mov    rax,QWORD PTR [rip+0x174bc81]        # 3b13b20 <vtable for GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches+0xde060>
    0x23c7e9f: add    rax,0x10
    0x23c7ea3: mov    QWORD PTR [rbx],rax
    0x23c7ea6: lea    r14,[rbx+0xb0]
    0x23c7ead: mov    rdi,r14
    0x23c7eb0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c7eb5: mov    rdi,r14
    0x23c7eb8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c7ebd: lea    rdi,[rbx+0x90]
    0x23c7ec4: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23c7ec9: mov    rdi,rbx
    0x23c7ecc: pop    rbx
    0x23c7ecd: pop    r14
    0x23c7ecf: pop    r15
    0x23c7ed1: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c7ed6: mov    r15,rax
    0x23c7ed9: mov    rdi,r14
    0x23c7edc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c7ee1: lea    rdi,[rbx+0x90]
    0x23c7ee8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23c7eed: mov    rdi,rbx
    0x23c7ef0: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c7ef5: mov    rdi,r15
    0x23c7ef8: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c7e90";
}
// XP2 pending 0x23c7f00
c6::requirements::PlotNearbyFriendlyUnitTagMatches::~PlotNearbyFriendlyUnitTagMatches() {
    /* XP2 assembly
    0x23c7f00: push   rbx
    0x23c7f01: mov    rbx,rdi
    0x23c7f04: call   1e3d570 <GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches::~PlotNearbyFriendlyUnitTagMatches()@plt>
    0x23c7f09: mov    rdi,rbx
    0x23c7f0c: pop    rbx
    0x23c7f0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c7f00";
}
// XP2 pending 0x23c7c00
void c6::requirements::PlotNearbyFriendlyUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c7c00: ret
    */
    throw "TODO: reconstruct 0x23c7c00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitCityHasAnyDistrict
// XP2 pending 0x23c84c0
c6::requirements::PlotUnitCityHasAnyDistrict::~PlotUnitCityHasAnyDistrict() {
    /* XP2 assembly
    0x23c84c0: push   rbp
    0x23c84c1: push   r15
    0x23c84c3: push   r14
    0x23c84c5: push   r13
    0x23c84c7: push   r12
    0x23c84c9: push   rbx
    0x23c84ca: push   rax
    0x23c84cb: mov    rbx,rdi
    0x23c84ce: mov    rax,QWORD PTR [rip+0x17519fb]        # 3b19ed0 <vtable for GameEffects::Requirements::PlotUnitCityHasAnyDistrict+0xe4340>
    0x23c84d5: add    rax,0x10
    0x23c84d9: mov    QWORD PTR [rbx],rax
    0x23c84dc: lea    r14,[rbx+0x90]
    0x23c84e3: mov    rdi,r14
    0x23c84e6: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c84eb: lea    r15,[rbx+0xa0]
    0x23c84f2: mov    rdi,r15
    0x23c84f5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c84fa: lea    r12,[rbx+0xb0]
    0x23c8501: mov    rdi,r12
    0x23c8504: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c8509: lea    r13,[rbx+0xc0]
    0x23c8510: mov    rdi,r13
    0x23c8513: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c8518: lea    rbp,[rbx+0xd0]
    0x23c851f: mov    rdi,rbp
    0x23c8522: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c8527: mov    rdi,rbp
    0x23c852a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c852f: mov    rdi,r13
    0x23c8532: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8537: mov    rdi,r12
    0x23c853a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c853f: mov    rdi,r15
    0x23c8542: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8547: mov    rdi,r14
    0x23c854a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c854f: mov    rdi,rbx
    0x23c8552: add    rsp,0x8
    0x23c8556: pop    rbx
    0x23c8557: pop    r12
    0x23c8559: pop    r13
    0x23c855b: pop    r14
    0x23c855d: pop    r15
    0x23c855f: pop    rbp
    0x23c8560: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c8565: mov    rbp,rax
    0x23c8568: lea    rdi,[rbx+0xd0]
    0x23c856f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8574: lea    rdi,[rbx+0xc0]
    0x23c857b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8580: lea    rdi,[rbx+0xb0]
    0x23c8587: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c858c: lea    rdi,[rbx+0xa0]
    0x23c8593: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8598: mov    rdi,r14
    0x23c859b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c85a0: mov    rdi,rbx
    0x23c85a3: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c85a8: mov    rdi,rbp
    0x23c85ab: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c84c0";
}
// XP2 pending 0x23c85b0
c6::requirements::PlotUnitCityHasAnyDistrict::~PlotUnitCityHasAnyDistrict() {
    /* XP2 assembly
    0x23c85b0: push   rbx
    0x23c85b1: mov    rbx,rdi
    0x23c85b4: call   1f9ceb0 <GameEffects::Requirements::PlotUnitCityHasAnyDistrict::~PlotUnitCityHasAnyDistrict()@plt>
    0x23c85b9: mov    rdi,rbx
    0x23c85bc: pop    rbx
    0x23c85bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c85b0";
}
// XP2 pending 0x23c8160
void c6::requirements::PlotUnitCityHasAnyDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c8160: push   rbx
    0x23c8161: mov    rbx,rdi
    0x23c8164: lea    rsi,[rip+0xad8863]        # 2ea09ce <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb29e>
    0x23c816b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23c8170: mov    rdi,rbx
    0x23c8173: call   1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    0x23c8178: lea    rsi,[rip+0xad7640]        # 2e9f7bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa08f>
    0x23c817f: mov    rdi,rbx
    0x23c8182: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c8187: lea    rsi,[rip+0xad8733]        # 2ea08c1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb191>
    0x23c818e: mov    rdi,rax
    0x23c8191: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c8196: lea    rsi,[rip+0xacfe46]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23c819d: mov    rdi,rax
    0x23c81a0: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c81a5: lea    rsi,[rip+0xad4d8e]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x23c81ac: mov    rdi,rax
    0x23c81af: pop    rbx
    0x23c81b0: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23c8160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner
// XP2 pending 0x23c8b50
c6::requirements::PlotUnitCityHasDistrictSameOwner::~PlotUnitCityHasDistrictSameOwner() {
    /* XP2 assembly
    0x23c8b50: push   r15
    0x23c8b52: push   r14
    0x23c8b54: push   r13
    0x23c8b56: push   r12
    0x23c8b58: push   rbx
    0x23c8b59: mov    r13,rdi
    0x23c8b5c: mov    rax,QWORD PTR [rip+0x1745eb5]        # 3b0ea18 <vtable for GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner+0xd8db8>
    0x23c8b63: add    rax,0x10
    0x23c8b67: mov    QWORD PTR [r13+0x0],rax
    0x23c8b6b: lea    r14,[r13+0xa8]
    0x23c8b72: mov    rdi,r14
    0x23c8b75: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c8b7a: lea    r15,[r13+0xb8]
    0x23c8b81: mov    rdi,r15
    0x23c8b84: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c8b89: lea    r12,[r13+0xc8]
    0x23c8b90: mov    rdi,r12
    0x23c8b93: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c8b98: lea    rbx,[r13+0xd8]
    0x23c8b9f: mov    rdi,rbx
    0x23c8ba2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c8ba7: mov    rdi,rbx
    0x23c8baa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8baf: mov    rdi,r12
    0x23c8bb2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8bb7: mov    rdi,r15
    0x23c8bba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8bbf: mov    rdi,r14
    0x23c8bc2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8bc7: mov    rdi,r13
    0x23c8bca: pop    rbx
    0x23c8bcb: pop    r12
    0x23c8bcd: pop    r13
    0x23c8bcf: pop    r14
    0x23c8bd1: pop    r15
    0x23c8bd3: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c8bd8: mov    rbx,rax
    0x23c8bdb: lea    rdi,[r13+0xd8]
    0x23c8be2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8be7: lea    rdi,[r13+0xc8]
    0x23c8bee: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8bf3: lea    rdi,[r13+0xb8]
    0x23c8bfa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8bff: mov    rdi,r14
    0x23c8c02: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8c07: mov    rdi,r13
    0x23c8c0a: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c8c0f: mov    rdi,rbx
    0x23c8c12: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c8b50";
}
// XP2 pending 0x23c8c20
c6::requirements::PlotUnitCityHasDistrictSameOwner::~PlotUnitCityHasDistrictSameOwner() {
    /* XP2 assembly
    0x23c8c20: push   rbx
    0x23c8c21: mov    rbx,rdi
    0x23c8c24: call   1e49fe0 <GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner::~PlotUnitCityHasDistrictSameOwner()@plt>
    0x23c8c29: mov    rdi,rbx
    0x23c8c2c: pop    rbx
    0x23c8c2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c8c20";
}
// XP2 pending 0x23c8760
void c6::requirements::PlotUnitCityHasDistrictSameOwner::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c8760: push   r14
    0x23c8762: push   rbx
    0x23c8763: push   rax
    0x23c8764: mov    rbx,rdi
    0x23c8767: lea    rsi,[rip+0xad8328]        # 2ea0a96 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb366>
    0x23c876e: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23c8773: mov    rdi,rbx
    0x23c8776: call   1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    0x23c877b: mov    rdi,rbx
    0x23c877e: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x23c8783: lea    rsi,[rip+0xb683fe]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x23c878a: mov    rdi,rbx
    0x23c878d: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c8792: lea    rsi,[rip+0xad6f99]        # 2e9f732 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa002>
    0x23c8799: mov    rdi,rax
    0x23c879c: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c87a1: lea    rsi,[rip+0xacff35]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23c87a8: mov    rdi,rax
    0x23c87ab: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c87b0: lea    rsi,[rip+0xad3033]        # 2e9b7ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60ba>
    0x23c87b7: mov    rdi,rax
    0x23c87ba: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23c87bf: mov    rdi,rax
    0x23c87c2: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23c87c7: lea    rsi,[rip+0xad6f8b]        # 2e9f759 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa029>
    0x23c87ce: mov    rdi,rbx
    0x23c87d1: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c87d6: lea    rsi,[rip+0xad6f87]        # 2e9f764 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa034>
    0x23c87dd: mov    rdi,rax
    0x23c87e0: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c87e5: lea    r14,[rip+0xacf7f7]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23c87ec: mov    rdi,rax
    0x23c87ef: mov    rsi,r14
    0x23c87f2: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c87f7: lea    rsi,[rip+0xad08f2]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x23c87fe: mov    rdi,rax
    0x23c8801: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23c8806: lea    rsi,[rip+0xad6fb2]        # 2e9f7bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa08f>
    0x23c880d: mov    rdi,rbx
    0x23c8810: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c8815: lea    rsi,[rip+0xad80a5]        # 2ea08c1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb191>
    0x23c881c: mov    rdi,rax
    0x23c881f: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c8824: mov    rdi,rax
    0x23c8827: mov    rsi,r14
    0x23c882a: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c882f: lea    rsi,[rip+0xad4704]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x23c8836: mov    rdi,rax
    0x23c8839: add    rsp,0x8
    0x23c883d: pop    rbx
    0x23c883e: pop    r14
    0x23c8840: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23c8760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitEmbarked
// XP2 pending 0x23c8e70
c6::requirements::PlotUnitEmbarked::~PlotUnitEmbarked() {
    /* XP2 assembly
    0x23c8e70: push   r15
    0x23c8e72: push   r14
    0x23c8e74: push   rbx
    0x23c8e75: mov    rbx,rdi
    0x23c8e78: mov    rax,QWORD PTR [rip+0x1758c79]        # 3b21af8 <vtable for GameEffects::Requirements::PlotUnitEmbarked+0xebdb8>
    0x23c8e7f: add    rax,0x10
    0x23c8e83: mov    QWORD PTR [rbx],rax
    0x23c8e86: lea    r14,[rbx+0xa0]
    0x23c8e8d: mov    rdi,r14
    0x23c8e90: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c8e95: mov    rdi,r14
    0x23c8e98: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8e9d: mov    rdi,rbx
    0x23c8ea0: pop    rbx
    0x23c8ea1: pop    r14
    0x23c8ea3: pop    r15
    0x23c8ea5: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c8eaa: mov    r15,rax
    0x23c8ead: mov    rdi,r14
    0x23c8eb0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c8eb5: mov    rdi,rbx
    0x23c8eb8: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c8ebd: mov    rdi,r15
    0x23c8ec0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c8e70";
}
// XP2 pending 0x23c8ed0
c6::requirements::PlotUnitEmbarked::~PlotUnitEmbarked() {
    /* XP2 assembly
    0x23c8ed0: push   rbx
    0x23c8ed1: mov    rbx,rdi
    0x23c8ed4: call   1e5fe20 <GameEffects::Requirements::PlotUnitEmbarked::~PlotUnitEmbarked()@plt>
    0x23c8ed9: mov    rdi,rbx
    0x23c8edc: pop    rbx
    0x23c8edd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c8ed0";
}
// XP2 pending 0x23c8db0
void c6::requirements::PlotUnitEmbarked::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c8db0: ret
    */
    throw "TODO: reconstruct 0x23c8db0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitFlanked
// XP2 pending 0x2390140
c6::requirements::PlotUnitFlanked::~PlotUnitFlanked() {
    /* XP2 assembly
    0x2390140: push   r15
    0x2390142: push   r14
    0x2390144: push   rbx
    0x2390145: mov    rbx,rdi
    0x2390148: mov    rax,QWORD PTR [rip+0x177af11]        # 3b0b060 <vtable for GameEffects::Requirements::PlotUnitFlanked+0xdbcd0>
    0x239014f: add    rax,0x10
    0x2390153: mov    QWORD PTR [rbx],rax
    0x2390156: lea    r14,[rbx+0xa0]
    0x239015d: mov    rdi,r14
    0x2390160: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2390165: mov    rdi,r14
    0x2390168: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239016d: mov    rdi,rbx
    0x2390170: pop    rbx
    0x2390171: pop    r14
    0x2390173: pop    r15
    0x2390175: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x239017a: mov    r15,rax
    0x239017d: mov    rdi,r14
    0x2390180: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2390185: mov    rdi,rbx
    0x2390188: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x239018d: mov    rdi,r15
    0x2390190: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2390140";
}
// XP2 pending 0x23901a0
c6::requirements::PlotUnitFlanked::~PlotUnitFlanked() {
    /* XP2 assembly
    0x23901a0: push   rbx
    0x23901a1: mov    rbx,rdi
    0x23901a4: call   1ee6800 <GameEffects::Requirements::PlotUnitFlanked::~PlotUnitFlanked()@plt>
    0x23901a9: mov    rdi,rbx
    0x23901ac: pop    rbx
    0x23901ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23901a0";
}
// XP2 pending 0x2390080
void c6::requirements::PlotUnitFlanked::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2390080: ret
    */
    throw "TODO: reconstruct 0x2390080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitTypeMatches
// XP2 pending 0x2390600
c6::requirements::PlotUnitTypeMatches::~PlotUnitTypeMatches() {
    /* XP2 assembly
    0x2390600: push   r15
    0x2390602: push   r14
    0x2390604: push   rbx
    0x2390605: mov    rbx,rdi
    0x2390608: mov    rax,QWORD PTR [rip+0x1776ba9]        # 3b071b8 <vtable for GameEffects::Requirements::PlotUnitTypeMatches+0xd7d48>
    0x239060f: add    rax,0x10
    0x2390613: mov    QWORD PTR [rbx],rax
    0x2390616: lea    r14,[rbx+0x90]
    0x239061d: mov    rdi,r14
    0x2390620: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2390625: mov    rdi,r14
    0x2390628: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239062d: mov    rdi,rbx
    0x2390630: pop    rbx
    0x2390631: pop    r14
    0x2390633: pop    r15
    0x2390635: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239063a: mov    r15,rax
    0x239063d: mov    rdi,r14
    0x2390640: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2390645: mov    rdi,rbx
    0x2390648: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239064d: mov    rdi,r15
    0x2390650: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2390600";
}
// XP2 pending 0x2390660
c6::requirements::PlotUnitTypeMatches::~PlotUnitTypeMatches() {
    /* XP2 assembly
    0x2390660: push   rbx
    0x2390661: mov    rbx,rdi
    0x2390664: call   1f4d1b0 <GameEffects::Requirements::PlotUnitTypeMatches::~PlotUnitTypeMatches()@plt>
    0x2390669: mov    rdi,rbx
    0x239066c: pop    rbx
    0x239066d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2390660";
}
// XP2 pending 0x2390460
void c6::requirements::PlotUnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2390460: ret
    */
    throw "TODO: reconstruct 0x2390460";
}
#endif // XP2 scaffold

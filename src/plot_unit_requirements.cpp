#include "c6/plot_unit_requirements.hpp"

#include "c6/city_requirements.hpp"
#include "c6/clan_actions.hpp"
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
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
}

} // namespace c6::requirements

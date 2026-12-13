#include "c6/movement.hpp"
#include "c6/movement_definitions.hpp"
#include "c6/diplomacy.hpp"

#include "c6/fortify.hpp"
#include "c6/starting_grants.hpp"
#include "c6/terrain.hpp"
#include "c6/visibility.hpp"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <limits>
#include <stdexcept>
#include <thread>
#include <utility>

namespace c6::movement {

// Linux XP2 RVA 0x2bcad60
std::int32_t TerrainDefinition::GetMovementCost() const { return movement_cost; }

// Linux XP2 RVA 0x20df1d0
std::int32_t GetBaseMoves(const initialization::UnitType& row) { return row.base_moves; }

// Linux XP2 RVA 0x1fe5280
std::int32_t GetBuildCharges(const initialization::UnitType& row) { return row.build_charges; }

namespace {

using std::int32_t;
using std::uint32_t;

constexpr int32_t q8(int32_t whole) {
    return static_cast<int32_t>(static_cast<uint32_t>(whole) << 8);
}

int32_t add(int32_t a, int32_t b) {
    return static_cast<int32_t>(static_cast<uint32_t>(a) + static_cast<uint32_t>(b));
}

int32_t subtract(int32_t a, int32_t b) {
    return static_cast<int32_t>(static_cast<uint32_t>(a) - static_cast<uint32_t>(b));
}

// XP2 converts the two parts separately, then masks the fraction to one byte.
// Invalid CVTTSS2SI results contribute zero after the shift and mask.
int32_t route_q8(float value) {
    if (!(value >= -0x1p31f && value < 0x1p31f)) {
        return 0;
    }
    const float whole = std::floor(value);
    const float fraction = (value - whole) * 256.0f;
    return q8(static_cast<int32_t>(whole)) | (static_cast<int32_t>(fraction) & 255);
}

bool usable(const Plot& plot) {
    return plot.route && !plot.route->pillaged;
}

bool requires_embark(const Plot& plot) {
    return plot.water && !(plot.has_city_attributes && plot.city_domain_valid);
}

// Linux XP2 RVA 0x293e8d0, 0x293eb30
template <class Query>
int32_t formation_moves(const Formation& formation, const Units& units, int32_t initial,
                        Query query) {
    int32_t minimum = initial;
    int32_t escort = 0;
    for (const auto id : formation.members) {
        const auto found = units.find(id);
        if (found == units.end()) {
            continue;
        }
        const auto& unit = found->second;
        const auto value = query(unit);
        minimum = std::min(minimum, value);
        if (unit.HasEscortMobility()) {
            escort = std::max(escort, value);
        }
    }
    return std::max(minimum, escort);
}

template <class Predicate>
bool ignores(const Formation& formation, const Units& units, Predicate predicate) {
    bool all = true;
    for (const auto id : formation.members) {
        const auto found = units.find(id);
        if (found == units.end()) {
            continue;
        }
        if (!predicate(found->second)) {
            all = false;
        } else if (found->second.HasEscortMobility()) {
            return true;
        }
    }
    return all;
}

void require_members(const Formation& formation, const Units& units) {
    for (const auto id : formation.members) {
        if (!units.contains(id)) {
            throw std::invalid_argument("Formation attribute update requires all members");
        }
    }
}

}  // namespace

// Linux XP2 RVA 0x26b1030
bool Grid::IsAdjacentPlotCoord(PlotCoord first, PlotCoord second) const {
    for (int32_t direction = 0; direction < 6; ++direction) {
        if (Map::GetAdjacentPlotCoord(first, direction, width, height, wrap_x, wrap_y) == second) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2bc9510
int32_t Plot::GetMovementCost(int32_t city_cost) const {
    if (city) {
        return city_cost;
    }
    if (!terrain_cost) {
        return std::numeric_limits<int32_t>::max();
    }
    return add(add(*terrain_cost, feature_change.value_or(0)), improvement_change.value_or(0));
}

// Linux XP2 RVA 0x2945cc0
Values::Values() = default;

// Linux XP2 RVA 0x2945d40
Values::Values(const Formation* group, const Plot* source, const Plot* destination,
               int32_t base, int32_t maximum, int32_t remaining, int32_t exit, ZoneOfControl zoc)
    : formation(group), from(source), to(destination), base_q8(q8(base)), maximum_q8(maximum),
      remaining_q8(remaining), exit_moves_q8(exit), selector(zoc) {}

Values Step::CostValues(int32_t exit, ZoneOfControl selector) const & {
    return {formation, &from, &to, moves.base, moves.maximum_q8, moves.remaining_q8, exit, selector};
}

// Linux XP2 RVA 0x2945e70
void Values::ChangeRegularCost(int32_t delta_q8) {
    regular_q8 = add(regular_q8, delta_q8);
}

// Linux XP2 RVA 0x2945ee0
void Values::ChangeToPlotExitCost(int32_t delta_q8) {
    to_plot_exit_q8 = add(to_plot_exit_q8, delta_q8);
}

// Linux XP2 RVA 0x2945e80
void Values::UpdateHardMinimumCost(int32_t cost_q8) {
    hard_minimum_q8 = std::max(hard_minimum_q8, cost_q8);
}

// Linux XP2 RVA 0x2945eb0
void Values::UpdateSoftMaximumCost(int32_t cost_q8) {
    soft_maximum_q8 = std::min(soft_maximum_q8, cost_q8);
}

// Linux XP2 RVA 0x2945de0
int32_t Values::GetFinalCost() const {
    const auto cost = std::max(std::min(regular_q8, soft_maximum_q8), hard_minimum_q8);
    return cost > 0 ? cost : q8(1);
}

// Linux XP2 RVA 0x2945ef0
int32_t Values::GetToPlotExitCost() const {
    return to_plot_exit_q8;
}

// Linux XP2 RVA 0x2bed3b0
bool Step::IsRiverCrossing() const {
    return !from.water && !to.water && !from.city && !to.city && river_in_direction;
}

// Linux XP2 RVA 0x2bed460
bool Step::IsBridgeBetweenPlots() const {
    return IsRiverCrossing() && usable(from) && from.route->bridged
        && usable(to) && to.route->bridged;
}

// Linux XP2 RVA 0x2bed5a0
void Step::ToPlotCity(Values& values) const {
    if (to.city) {
        values.UpdateSoftMaximumCost(q8(parameters.city_cost));
    }
}

// Linux XP2 RVA 0x2bed5f0
void Step::ToPlotTerrain(Values& values) const {
    if (to.terrain_cost) {
        values.ChangeRegularCost(q8(ignore.terrain ? 1 : *to.terrain_cost));
    }
}

// Linux XP2 RVA 0x2bed680
void Step::ToPlotFeature(Values& values) const {
    if (to.feature_change && !ignore.feature) {
        values.ChangeRegularCost(q8(*to.feature_change));
    }
}

// Linux XP2 RVA 0x2bed700
void Step::ToPlotImprovement(Values& values) const {
    if (to.improvement_change) {
        values.ChangeRegularCost(q8(*to.improvement_change));
    }
}

// Linux XP2 RVA 0x2bed760
void Step::AlongRoute(Values& values) const {
    if (!usable(to) || !usable(from) || (IsRiverCrossing() && !IsBridgeBetweenPlots())
        || !from.route->cost || !to.route->cost) {
        return;
    }
    const float source = *from.route->cost;
    const float destination = *to.route->cost;
    values.UpdateSoftMaximumCost(route_q8(destination > source ? destination : source));
}

// Linux XP2 RVA 0x2bed890
void Step::CrossingRiver(Values& values) const {
    if (IsRiverCrossing() && !ignore.rivers) {
        values.ChangeRegularCost(q8(parameters.river_cost));
    }
}

// Linux XP2 RVA 0x2bed8f0
void Step::CrossingPortal(Values& values) const {
    if (!grid.IsAdjacentPlotCoord(to.location, from.location) && portal_has_exit) {
        values.ChangeRegularCost(q8(parameters.portal_cost));
    }
}

void Step::CrossShore(Values& values) const {
    // Both district checks use source completion. The destination replaces the source.
    const bool free = from.district_complete
        && to.district_free_embark.value_or(from.district_free_embark.value_or(false));
    if (!free && !ignore.shores) {
        values.ChangeRegularCost(q8(parameters.embark_cost));
    }
    if (values.base_q8 < values.remaining_q8) {
        values.ChangeToPlotExitCost(subtract(values.remaining_q8, values.base_q8));
    }
}

// Linux XP2 RVA 0x2bed9f0
void Step::Embarking(Values& values) const {
    if (can_embark && requires_embark(to) && !from.water) {
        CrossShore(values);
    }
}

// Linux XP2 RVA 0x2bedbb0
void Step::Disembarking(Values& values) const {
    if (can_embark && requires_embark(from) && !to.water) {
        CrossShore(values);
    }
}

// Linux XP2 RVA 0x2949850
void Step::ApplyMovementRules(Values& values) const {
    ToPlotCity(values);
    ToPlotTerrain(values);
    ToPlotFeature(values);
    ToPlotImprovement(values);
    AlongRoute(values);
    CrossingRiver(values);
    CrossingPortal(values);
    Embarking(values);
    Disembarking(values);
}

// Linux XP2 RVA 0x2948430
int32_t Step::MovementCostNoZOC() const {
    auto values = CostValues(0, ZoneOfControl::clear);
    ApplyMovementRules(values);
    return values.GetFinalCost();
}

// Linux XP2 RVA 0x29484e0
int32_t Step::MovementCost(bool slowed_by_zoc, uint32_t flags) const {
    auto values = CostValues(0, ZoneOfControl::query);
    return MovementCost(values, slowed_by_zoc, flags);
}

// Linux XP2 RVA 0x2949170
int32_t Step::MovementCost(Values& values, bool slowed_by_zoc, uint32_t flags) const {
    const bool slowed = (flags & (1u << 11)) == 0 && (values.selector == ZoneOfControl::slowed
        || (values.selector == ZoneOfControl::query && slowed_by_zoc));
    const auto penalty = values.remaining_q8 > 0 ? values.remaining_q8 : values.maximum_q8;
    values.UpdateHardMinimumCost(slowed ? penalty : values.exit_moves_q8);
    ApplyMovementRules(values);
    return values.GetFinalCost();
}

namespace {

// Shared arithmetic of the symmetric relationship lookups at 0x29885d0,
// 0x2988430 and 0x2988140. The products wrap before the arithmetic right shift.
std::size_t relation_index(int32_t n, int32_t a, int32_t b) {
    const auto [lo, hi] = std::minmax(a, b);
    if (lo < 0 || hi >= n || hi == lo) {
        throw std::out_of_range("invalid diplomatic relationship");
    }
    const auto pairs = [](uint32_t count) {
        return static_cast<int32_t>(count * (count - 1)) >> 1;
    };
    return add(subtract(pairs(n), pairs(static_cast<uint32_t>(hi) + 1)), lo);
}

}  // namespace

// Linux XP2 RVA 0x2983ba0
bool Relations::IsAtWar(int32_t a, int32_t b) const {
    return a != b && war_types.at(relation_index(player_count, a, b)) != -1;
}

// Linux XP2 RVA 0x2983170
bool Relations::IsAllied(int32_t a, int32_t b) const {
    return a != b && alliance_types.at(relation_index(player_count, a, b)) != -1;
}

// Linux XP2 RVA 0x2983880
bool Relations::IsPermanentlyAllied(int32_t a, int32_t b) const {
    return a != b && permanent.at(relation_index(player_count, a, b));
}

// Linux XP2 RVA 0x2aa4bb0
bool Placement::IsAtWarWith(int32_t a, int32_t b) const {
    if (b == -1) {
        return false;
    }
    const auto& target = players.at(b);
    return target.player && target.alive && relations.IsAtWar(a, b);
}

// Linux XP2 RVA 0x2aa8730
bool Placement::HasOpenBordersFrom(int32_t a, int32_t b) const {
    const auto& source = players.at(a);
    const auto& open = source.diplomacy ? source.diplomacy->open_borders_from : source.open_borders_from;
    return open.at(b) != 0 || relations.IsAllied(a, b)
        || relations.IsPermanentlyAllied(a, b);
}

bool PlacementPlayer::enforces() const {
    return diplomacy ? diplomacy->enforce_borders : enforces_borders;
}

// Linux XP2 RVA 0x2ab1010
bool PlacementPlayer::IsBlockedEntry(int32_t type) const {
    return (diplomacy ? diplomacy->blocked_entry : blocked_entry).at(type);
}

// Linux XP2 RVA 0x26ae6c0
bool Placement::AreOnSameTeam(int32_t a, int32_t b) const {
    const auto* first = a == -1 ? nullptr : &players.at(a);
    const auto* second = b == -1 ? nullptr : &players.at(b);
    return first && first->player && second && second->player &&
        (a == b || (first->team != -1 && first->team == second->team));
}

const UnitDefinition* Placement::Definition(int32_t type) const {
    const auto it = definitions.find(type);
    return it == definitions.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2ba5e40
bool PlacementPlayer::HasEmbarkUnitPass(int32_t type) const {
    return std::find(embark_passes.begin(), embark_passes.end(), type) != embark_passes.end();
}

// Linux XP2 RVA 0x2ba5c70
bool Placement::CanEmbark(int32_t player, int32_t type) const {
    const auto& state = players.at(player);
    if (!state.player) {
        throw std::invalid_argument("embark query requires a player");
    }
    if (state.player->civilization_level == 0xd959ec24) {
        return false;
    }
    if (unlock_embarkation || state.HasEmbarkUnitPass(type)) {
        return true;
    }
    const auto* def = Definition(type);
    if (!def) {
        return false;
    }
    const auto granted = [&](const auto& entries, const auto& acquired) {
        for (const auto& entry : entries) {
            if (acquired(entry.index) && (entry.all || entry.unit_type == def->type)) {
                return true;
            }
        }
        return false;
    };
    return granted(technologies, state.has_tech) || granted(civics, state.has_civic);
}

// Linux XP2 RVA 0x2c27a90
bool Placement::CanEmbark(const Unit& unit) const {
    if (unit.domain == 0) {
        return false;
    }
    return CanEmbark(unit.owner, unit.type) ||
        (unit.original_owner != unit.owner && unit.original_owner != -1 &&
         players.at(unit.original_owner).valid && CanEmbark(unit.original_owner, unit.type));
}

// Linux XP2 RVA 0x2c27ba0
std::vector<int32_t> Unit::GetInvalidTerrains() const {
    std::vector<int32_t> result;
    const auto count = static_cast<int32_t>(invalid_terrain.size());
    for (int32_t i = 0; i < count; ++i) {
        if (invalid_terrain[i]) result.push_back(i);
    }
    return result;
}

// Linux XP2 RVA 0x2c27c30
bool Unit::GetInvalidTerrain(int32_t index) const {
    return index != -1 && index < static_cast<int32_t>(invalid_terrain.size())
        && invalid_terrain.at(index);
}

// Linux XP2 RVA 0x28e04f0
bool Unit::IsCargo() const {
    return false;
}

// Linux XP2 RVA 0x293c3b0
uint32_t Formation::GetUnits(const Units& owner_units, std::vector<const Unit*>& out) const {
    out.clear();
    for (const auto id : members) {
        const auto member = owner_units.find(id);
        if (member != owner_units.end()) {
            out.push_back(&member->second);
        }
    }
    return static_cast<uint32_t>(out.size());
}

// Linux XP2 RVA 0x26afa40
bool AreSameFormationClass(const UnitDefinition* a, const UnitDefinition* b) {
    return a && b && a->formation_class_hash == b->formation_class_hash;
}

// Linux XP2 RVA 0x26af8c0
bool Placement::AreTheSameType(int32_t a, int32_t b) const {
    const auto* first = Definition(a);
    const auto* second = Definition(b);
    if (!first || !second) {
        return false;
    }
    constexpr uint32_t wildcard = 0x44c22cdb, excluded = 0x5397d46f;
    const auto left = first->domain_hash == wildcard ? second->domain_hash : first->domain_hash;
    const auto right = second->domain_hash == wildcard ? first->domain_hash : second->domain_hash;
    if (left != right || left == excluded || first->trader || second->trader) {
        return false;
    }
    if (AreSameFormationClass(first, second)) {
        return true;
    }
    const bool first_combat = first->combat > 0 || first->range > 0;
    const bool second_combat = second->combat > 0 || second->range > 0;
    return first_combat == second_combat && AreSameFormationClass(first, second);
}

// These three XP2 entry points return constants without inspecting their arguments.
// Linux XP2 RVA 0x2c42d50
int32_t Placement::Validate(const Unit*, bool) noexcept { return 1; }

// Linux XP2 RVA 0x2c42d60
int32_t Placement::ValidateRange(const Unit*, int32_t, bool) noexcept { return 1; }

// Linux XP2 RVA 0x2c43290
bool Placement::CanShareLocation(const Unit*, const Unit*) noexcept { return false; }

// Linux XP2 RVA 0x2c43240
bool Placement::AreUnitsOfSameType(const Unit& a, const Unit& b, bool) const {
    return AreTheSameType(a.type, b.type);
}

// Linux XP2 RVA 0x2be1250
bool Placement::AreRivalUnits(const Unit& a, const Unit& b) const {
    return a.owner != b.owner && a.religious_strength > 0 && b.religious_strength > 0
        && a.religion != b.religion && !AreOnSameTeam(a.owner, b.owner);
}

// Linux XP2 RVA 0x2c432a0
uint32_t Placement::GetFriendlyUnitsOfTypeCount(const Unit& subject, Occupants list, bool) const {
    uint32_t count = 0;
    for (const auto* other : list) {
        if (!other || IsAtWarWith(subject.owner, other->owner) ||
            (subject.owner == other->owner && !AreUnitsOfSameType(subject, *other, false)) ||
            other->IsCargo()) {
            continue;
        }
        const auto* def = Definition(other->type);
        if (!(def && (def->trader || def->spy)) && !AreRivalUnits(subject, *other)) {
            ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2c433f0
uint32_t Placement::GetFriendlyUnitsOfTypeCount(Occupants list, bool flag) const {
    uint32_t count = 0;
    for (const auto id : formation.members) {
        const auto member = units.find(id);
        if (member != units.end() && !delayed_death(member->second)) {
            count = std::max(count, GetFriendlyUnitsOfTypeCount(member->second, list, flag));
        }
    }
    return count;
}

namespace {
template<class T>
uint32_t visible_opponents(const Placement& rules, int32_t player, std::span<T* const> list,
                           std::vector<T*>& result) {
    result.clear();
    const auto owner = rules.players.find(player);
    if (player != -1 && owner != rules.players.end() && owner->second.valid) {
        for (auto* other : list) {
            if (other && other->owner != player &&
                (!other->hidden_visibility || rules.hidden_visible(player, rules.location(*other)))) {
                result.push_back(other);
            }
        }
    }
    return static_cast<uint32_t>(result.size());
}
} // namespace

// Linux XP2 RVA 0x2c434b0
uint32_t Placement::GetVisibleOpposingUnits(int32_t player, Occupants list,
                                            std::vector<const Unit*>& result) const {
    return visible_opponents(*this, player, list, result);
}

// Linux XP2 RVA 0x2c435a0
uint32_t Placement::GetVisibleOpposingUnits(int32_t player, std::span<Unit* const> list,
                                            std::vector<Unit*>& result) const {
    return visible_opponents(*this, player, list, result);
}

// Linux XP2 RVA 0x2c43730
bool Placement::HasVisibleEnemyUnit(int32_t player, Occupants list) const {
    std::vector<const Unit*> opposing;
    return GetVisibleOpposingUnits(player, list, opposing) && HasEnemyUnit(player, opposing);
}

// Linux XP2 RVA 0x2c43870
bool Placement::HasVisibleEnemyUnit(int32_t player, Occupants list, bool* obstructs) const {
    if (obstructs) *obstructs = false;
    std::vector<const Unit*> opposing;
    return GetVisibleOpposingUnits(player, list, opposing) && HasEnemyUnit(player, opposing, obstructs);
}

// Linux XP2 RVA 0x2be16c0
bool Placement::HasEnemyUnit(int32_t player, Occupants list) const {
    if (player == -1 || !players.at(player).player) return false;
    // XP2 restarts the inner scan at begin on each pass (0x2be1719).
    for (std::size_t pass = 0; pass < list.size(); ++pass)
        for (const auto* other : list)
            if (IsAtWarWith(player, other->owner)) return true;
    return false;
}

// Linux XP2 RVA 0x2be1410
bool Placement::HasRivalUnit(const Formation& group, Occupants list) const {
    std::vector<const Unit*> members;
    if (!group.GetUnits(units, members)) return false;
    for (const auto* member : members)
        for (const auto* other : list)
            if (AreRivalUnits(*member, *other)) return true;
    return false;
}

// Linux XP2 RVA 0x2c43690
bool Placement::HasVisibleEnemyUnit(const Formation* group, Occupants list) const {
    std::vector<const Unit*> opposing;
    return group && GetVisibleOpposingUnits(owner, list, opposing) &&
        (HasEnemyUnit(owner, opposing) || HasRivalUnit(*group, opposing));
}

// Linux XP2 RVA 0x2be1780
bool Placement::HasEnemyUnit(int32_t player, Occupants list, bool* obstructs) const {
    if (obstructs) {
        *obstructs = false;
    }
    if (player == -1 || !players.at(player).player) {
        return false;
    }
    bool found = false;
    // Both native iterators traverse the full list.
    for (std::size_t pass = 0; pass < list.size(); ++pass) {
        for (const auto* other : list) {
            if (IsAtWarWith(player, other->owner)) {
                found = true;
                if (obstructs) {
                    *obstructs |= fortify::IsCombat(*other);
                }
            }
        }
    }
    return found;
}

// Linux XP2 RVA 0x2be14e0
bool Placement::HasRivalUnit(const Formation& group, Occupants list, bool* obstructs) const {
    if (obstructs) {
        *obstructs = false;
    }
    bool found = false;
    std::vector<const Unit*> members;
    (void)group.GetUnits(units, members);
    for (const auto* member : members) {
        for (const auto* other : list) {
            if (AreRivalUnits(*member, *other)) {
                found = true;
                if (obstructs) {
                    *obstructs = true;
                }
            }
        }
    }
    return found;
}

// Linux XP2 RVA 0x2c437b0
bool Placement::HasVisibleEnemyUnit(const Formation* group, Occupants list, bool* obstructs) const {
    std::vector<const Unit*> opposing;
    return group && GetVisibleOpposingUnits(owner, list, opposing) &&
        (HasEnemyUnit(owner, opposing, obstructs) || HasRivalUnit(*group, opposing, obstructs));
}

// Linux XP2 RVA 0x28cecc0
bool Placement::IsUnitVisible(int32_t player, const Unit* unit, uint32_t flags) const {
    if (player == -1 || !unit) {
        return false;
    }
    const auto pos = location(*unit);
    if (!pos.IsValid() || (!(flags & 0x100) && (!visible(player, pos) ||
            (unit->owner != player && unit->hidden_visibility && !hidden_visible(player, pos))))) {
        return false;
    }
    const auto* def = Definition(unit->type);
    return def && (!def->team_visibility || unit->owner == player);
}

// Linux XP2 RVA 0x2bdfdb0
bool IsBetterDefenderThan(const Unit* candidate, const Unit* incumbent) {
    return !incumbent || (candidate && candidate->combat > incumbent->combat);
}

// Linux XP2 RVA 0x28c9e70
const Unit* Placement::GetBestDefender(PlotCoord dest, int32_t defender_owner,
        int32_t attacker_owner, const Unit* attacker, uint32_t flags) const {
    const bool bypass = (flags & 0x20) && attacker && attacker->bypass_combat;
    const auto list = occupants(dest, attacker ? attacker->layer : 0);
    const bool check_visibility = attacker_owner != -1 && players.at(attacker_owner).visibility;
    const Unit* best = nullptr;
    for (const auto* other : list) {
        if (!other || delayed_death(*other) ||
            (defender_owner != -1 && defender_owner != other->owner) ||
            other->owner == attacker_owner ||
            ((flags & 1) && attacker_owner != -1 && !IsAtWarWith(other->owner, attacker_owner)) ||
            (!(flags & 8) && !bypass && !fortify::IsCombat(*other)) || other == attacker ||
            (check_visibility && !IsUnitVisible(attacker_owner, other, flags)) ||
            ((flags & 4) && (!other->CanMove() || other->IsCargo())) ||
            ((flags & 0x10) && other->domain == 1)) {
            continue;
        }
        if ((attacker && attacker->religious_strength > 0 && other->religious_strength > 0)
            || (bypass && (other->formation_class == 1 ||
                           (other->embarked && !other->fight_while_embarked)))) {
            return other;
        }
        if (IsBetterDefenderThan(other, best)) {
            best = other;
        }
    }
    return best;
}

// Linux XP2 RVA 0x28cc4c0
const PlacementDistrict* Placement::GetEnemyDistrict(PlotCoord dest, int32_t player) const {
    if (!dest.IsValid()) {
        return nullptr;
    }
    const auto& district = plot(dest).district;
    return district && district->owner != -1 && IsAtWarWith(district->owner, player)
        ? &*district : nullptr;
}

// Linux XP2 RVA 0x28ce9d0
bool Placement::IsEnemyAt(const Unit& unit, PlotCoord dest) const {
    const auto* defender = GetBestDefender(dest, -1, unit.owner, &unit, 0x101);
    if (defender && (defender->domain != 1 || defender->activity == skip_turn::intercept)) {
        return true;
    }
    const auto* district = GetEnemyDistrict(dest, unit.owner);
    return district && (district->city_center ||
        (!district->max_damage && district->complete && !district->pillaged));
}

// Linux XP2 RVA 0x28cf040
bool Placement::IsEnemyCity(PlotCoord dest, int32_t player) const {
    const auto city = plot(dest).city_owner;
    return city != -1 && IsAtWarWith(city, player);
}

// Linux XP2 RVA 0x2bc8370
int32_t Plot::GetDomainMask(int32_t domain) {
    return static_cast<uint32_t>(domain) <= 4 ? 1 << domain : 8;
}

// Linux XP2 RVA 0x2bc8330
bool Plot::IsDomainMaskValid(int32_t mask) const {
    return (city_domains & mask) != 0;
}

// Linux XP2 RVA 0x2bc8350
bool Plot::IsDomainValid(int32_t domain) const {
    return IsDomainMaskValid(GetDomainMask(domain));
}

// Linux XP2 RVA 0x2c424c0
int32_t Placement::IsValidLocation(const Unit& unit, PlotCoord dest, uint32_t options,
        PlotCoord* result, int32_t range, PlacementFilter filter) const {
    const Plot* target = map.IsPlot(dest) ? &plot(dest) : nullptr;
    if (target && !(options & 0x20)) {
        const auto& p = *target;
        bool rejected = p.impassable;
        rejected |= unit.GetInvalidTerrain(p.terrain);
        if ((unit.domain == 0 && !p.water && !(options & 0x80)) ||
            (unit.domain == 2 && p.water && !CanEmbark(unit))) {
            rejected |= !p.has_city_attributes || !p.IsDomainValid(unit.domain);
        }
        const auto* def = Definition(unit.type);
        if (def && def->spy && p.district_type == -1) {
            rejected = true;
        }
        const auto territory = p.owner;
        const auto subject = unit.owner;
        const bool foreign = territory != -1 && territory != subject;
        if (!rejected && foreign && players.at(territory).IsBlockedEntry(unit.type)) {
            rejected = true;
        }

        // Defender and filter evaluation are mandatory even after rejection.
        const auto* defender = GetBestDefender(dest, -1, subject, &unit, 0x108 | ((options >> 3) & 1));
        if (defender) {
            rejected |= !(options & 1);
            rejected |= unit.IsEmbarked() && defender->IsEmbarked();
        }
        if (filter) {
            rejected |= filter(target, &unit, def);
        }
        if (def && foreign && !rejected && !def->spy && !def->trader) {
            const bool war = IsAtWarWith(subject, territory);
            if (!war && (options & 3) != 3) {
                if (!unit.IsEnterForeignLands() && !HasOpenBordersFrom(subject, territory)
                    && players.at(territory).enforces()) {
                    rejected = true;
                } else if (p.district_type != -1 && p.district && p.district->base_defense_q8 > 0) {
                    rejected = true;
                }
            } else if (war && p.district && p.district->defensible) {
                rejected = unit.ranged_combat > unit.combat || unit.bombard_combat > unit.combat
                    || (options & 0x40) || (fortify::IsCombat(unit) && !(options & 1));
            }
            const auto* player = players.at(subject).player;
            if (!player) {
                throw std::invalid_argument("foreign placement requires a unit owner");
            }
            if (player->civilization_level == 0xd959ec24 && unit.tribe >= 0 && clans_active) {
                const auto turns = bribe_turns(unit.tribe, territory);
                if (turns && *turns > 0 && !clan_excludes(unit.type)) {
                    rejected = true;
                }
            }
        }
        if (!rejected) {
            if (result) {
                *result = p.location;
            }
            return 1;
        }
    }
    if (options & 0x30) {
        const auto* other = find_alternate(unit, dest, range == INT32_MAX ? 10 : range, true, filter);
        if (result && other) {
            *result = other->location;
            return 2;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2424370
bool Plot::IsCliffCrossing(int32_t direction) const {
    return direction != -1 && (static_cast<uint32_t>(cliffs) & (1u << (direction & 31)));
}

// Linux XP2 RVA 0x2bc99f0
bool Plot::IsShallowWater() const {
    return water && terrain_shallow.value_or(false);
}

// Linux XP2 RVA 0x2bc9990
bool Placement::IsAdjacentToLand(PlotCoord pos) const {
    for (int32_t i = 0; i < 6; ++i) {
        const auto* neighbor = map.GetAdjacentPlot(pos, i);
        if (neighbor && !plot(neighbor->location).water) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2bc9a70
bool Placement::IsAdjacentToShallowWater(PlotCoord pos) const {
    for (int32_t i = 0; i < 6; ++i) {
        const auto* neighbor = map.GetAdjacentPlot(pos, i);
        if (neighbor && plot(neighbor->location).IsShallowWater()) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x293d780
bool Formation::GetIgnoreCliffs(const Units& owner_units) const {
    return ignores(*this, owner_units, [](const Unit& unit) { return unit.CanIgnoreCliffs(); });
}

UnitPlacement Placement::Validator() const {
    return [this](const Unit& unit, PlotCoord dest, uint32_t options, PlotCoord* result,
                  int32_t range, PlacementFilter filter) {
        return IsValidLocation(unit, dest, options, result, range, std::move(filter));
    };
}

bool Placement::ShoreAllowed(const Plot& from, const Plot& to, uint32_t options) const {
    if (from.IsCliffCrossing(map.GetDirectionToPlot(from.location, to.location)) &&
        !from.city && !to.city && !formation.GetIgnoreCliffs(units)) {
        return false;
    }
    return formation.IsValidLocation(units, to.location, options, nullptr, INT32_MAX, {},
                                     Validator()) == 1;
}

// Linux XP2 RVA 0x2bedd70
bool Placement::CanEmbarkTo(PlotCoord from, PlotCoord to, bool allow_embarked) const {
    return (!formation.IsEmbarked() || allow_embarked) && plot(to).water && formation.CanEmbark()
        && IsAdjacentToShallowWater(from) && ShoreAllowed(plot(from), plot(to), 1);
}

// Linux XP2 RVA 0x2bedeb0
bool Placement::CanDisembarkTo(PlotCoord from, PlotCoord to, bool allow_unembarked,
                                bool allow_naval) const {
    return formation.CanEmbark() && (formation.IsEmbarked() || allow_unembarked) && plot(from).water
        && IsAdjacentToLand(from) && ShoreAllowed(plot(from), plot(to), allow_naval ? 129 : 1);
}

// Linux XP2 RVA 0x2424340
int32_t TurnAround(int32_t direction) {
    return static_cast<uint32_t>(direction) < 6 ? (direction + 3) % 6 : -1;
}

// Linux XP2 RVA 0x2c28e10
bool Placement::ExertsZOC(const Unit& unit) const {
    return !unit.IsEmbarked() && zoc(unit);
}

// Linux XP2 RVA 0x2beebe0
void Placement::CheckImprovementZOC(bool& found, int32_t player, PlotCoord center,
                                    PlotCoord pos) const {
    if (found) return;
    const auto& tile = plot(pos);
    if (tile.improvement == -1 || tile.improvement_owner == -1 || tile.improvement_pillaged ||
        !IsAtWarWith(player, tile.improvement_owner)) return;
    const auto def = improvements.find(tile.improvement);
    if (def == improvements.end()) return;
    const auto& control = def->second;
    found = (pos == center ? control.center : control.adjacent).value_or(0) > 0;
}

// Linux XP2 RVA 0x2becf40
bool Placement::IsInEnemyZOC(int32_t player, int32_t domain, int32_t religion, PlotCoord to,
        int32_t layer_id, std::optional<PlotCoord> exception, bool full) const {
    bool found = false;
    map.IterateNeighbors(to.x, to.y, 1, [&](const Map::Plot* tile) {
        CheckImprovementZOC(found, player, to, tile->location);
    });
    if (found) return true;

    // A later exception can cancel a district or unit found in an earlier direction.
    for (int32_t d = 0; d < 6; ++d) {
        const auto* adjacent = map.GetAdjacentPlot(to, d);
        if (!adjacent) continue;
        const auto pos = adjacent->location;
        const auto& tile = plot(pos);
        if (tile.district && tile.district->defensible && IsAtWarWith(player, tile.owner)) {
            if (!full && exception == pos) return false;
            found = true;
            continue;
        }
        const terrain::Edges edges{.river_crossings = tile.river_crossings};
        if (edges.IsRiverCrossing(TurnAround(d)) && !tile.city) continue;
        for (const auto* unit : occupants(pos, layer_id)) {
            if (!unit || unit->owner == player ||
                (layer_id != 3 && !IsAtWarWith(player, unit->owner)) ||
                dead(*unit) || delayed_death(*unit) || unit->domain != domain) continue;
            if (layer_id == 3 ? unit->religion == religion : !ExertsZOC(*unit)) continue;
            // For a valid observer the unit visibility gates match the zero-flags plot query.
            if (!IsUnitVisible(player, unit, 0)) continue;
            if (!full && exception == pos) return false;
            found = true;
        }
    }
    return found;
}

// XP2 ignores the traversed source. The layer lookup uses the formation's actual location.
// Linux XP2 RVA 0x2949740
bool Placement::IsSlowedByZOC(PlotCoord formation_location, PlotCoord to,
                               std::optional<PlotCoord> exception) const {
    if (formation.IgnoresZOC()) return false;
    const auto domain = formation.GetDomain();
    const auto religion = formation.GetReligionType(units);
    const auto current_layer = GetLocationLayer(formation_location);
    const auto count = GetFriendlyUnitsOfTypeCount(occupants(to, current_layer), false);
    return IsInEnemyZOC(owner, domain, religion, to, current_layer, exception, count >= plot_unit_limit);
}

// Linux XP2 RVA 0x2949060
bool Placement::IsSlowedByZOC(PlotCoord to, std::optional<PlotCoord> exception,
                               const PathSearch& cache) const {
    if (cache.IgnoresZOC()) return false;
    const auto count = GetFriendlyUnitsOfTypeCount(occupants(to, cache.layer), false);
    return IsInEnemyZOC(cache.GetOwner(), cache.GetDomainType(), cache.GetReligion(), to,
                        cache.layer, exception, count >= plot_unit_limit);
}

namespace {

void bind_path_occupancy(const Placement& rules, PathQueries& q, const int32_t& layer) {
    q.friendly_count = [&rules, &layer](auto pos) {
        return rules.GetFriendlyUnitsOfTypeCount(rules.occupants(pos, layer), false);
    };
    q.occupants = [&rules, &layer](auto pos) {
        const auto& p = rules.plot(pos);
        PathOccupants out{p.city_owner, {}, false, false};
        if (p.district && p.district->defensible) {
            out.defensible_district_owner = p.district->owner;
        }
        out.enemy_unit = rules.HasVisibleEnemyUnit(&rules.formation, rules.occupants(pos, layer),
                                                   &out.enemy_obstructs);
        return out;
    };
}

}  // namespace

void Placement::BindPath(PathSearch& search) const {
    auto& q = search.queries;
    BindPath(q);
    search.map = &map;
    bind_path_occupancy(*this, q, search.layer);
    q.location_layer = [this](auto pos) { return GetLocationLayer(pos); };
    q.slowed_by_zoc = [this, &search](auto, auto to) {
        return IsSlowedByZOC(search.FormationLocation(), to, search.GetFinalDestination());
    };
    q.renewal_zoc = [this, &search](auto, auto to) {
        return IsSlowedByZOC(to, search.GetFinalDestination(), search);
    };
}

void Placement::BindPath(PathQueries& q) const {
    q.placement = [this](auto pos, auto options) {
        return formation.IsValidLocation(units, pos, options, nullptr, INT32_MAX, {}, Validator());
    };
    bind_path_occupancy(*this, q, layer);
    q.can_embark = [this](auto from, auto to) { return CanEmbarkTo(from, to, true); };
    q.can_disembark = [this](auto from, auto to, bool naval) {
        return CanDisembarkTo(from, to, true, naval);
    };
    q.visible = [this](auto pos) { return visible(owner, pos); };
    q.impassable = [this](auto pos) { return plot(pos).impassable; };
    q.mountain = [this](auto pos) { return plot(pos).mountain; };
    q.water = [this](auto pos) { return plot(pos).water; };
    q.plot_owner = [this](auto pos) { return plot(pos).owner; };
    q.at_war = [this](auto a, auto b) { return IsAtWarWith(a, b); };
    q.open_borders_from = [this](auto a, auto b) { return HasOpenBordersFrom(a, b); };
    q.enforces_borders = [this](auto player) { return players.at(player).enforces(); };
    q.clans_active = [this] { return clans_active; };
    q.bribe_turns = [this](auto tribe, auto player) { return bribe_turns(tribe, player).value(); };
}

// Linux XP2 RVA 0x2c43140
int32_t Formation::IsValidLocation(const Units& owner_units, const PlotCoord& location,
        uint32_t options, PlotCoord* result, int32_t range, PlacementFilter filter,
        const UnitPlacement& validate) const {
    const auto count = static_cast<uint32_t>(members.size());
    for (uint32_t i = 0; i < count; ++i) {
        const auto found = owner_units.find(members[i]);
        if (found == owner_units.end()) {
            continue;
        }
        const auto status = validate(found->second, location, options, result, range, filter);
        if (status != 1) {
            return status;
        }
    }
    return 1;
}

// Linux XP2 RVA 0x29455b0
uint32_t MoveOptionsToPlacementValidateOptions(uint32_t flags) {
    return ((flags & 4u) << 1) | ((flags >> 4) & 3u) | ((flags >> 6) & 0x80u);
}

// Linux XP2 RVA 0x2946400
bool PathSearch::PathDest(PlotCoord location) const {
    return location == destination;
}

// Linux XP2 RVA 0x2946440
bool PathSearch::PathDestValid(PlotCoord location, bool has_formation) const {
    const auto* sight = GetPlayerVisibility();
    if (!has_formation || ((flags & 0x4000) &&
        !(sight ? sight->IsVisible(location) : queries.visible(location)))) {
        return true;
    }
    return queries.placement(location, MoveOptionsToPlacementValidateOptions(flags)) == 1;
}

// Linux XP2 RVA 0x2948fc0
int32_t PathSearch::PathHeuristic(PlotCoord from, PlotCoord to, int32_t edge_q8) const {
    const auto distance = Map::GetPlotDistance(from, to, grid.width, grid.height,
                                               grid.wrap_x, grid.wrap_y);
    const auto factor = edge_q8 < 0 ? 1000 : std::min(edge_q8 / 256, 1000);
    return static_cast<int32_t>(static_cast<uint32_t>(distance) * static_cast<uint32_t>(factor));
}

// Linux XP2 RVA 0x2949230
void PathSearch::PathNodeInitializeCache(const PathNode* parent, PathNode& child) const {
    auto& c = child.cache;
    if (c.initialized) {
        return;
    }
    const auto to = child.location();
    const auto* sight = GetPlayerVisibility();
    c.initialized = true;
    c.visible = sight ? sight->IsVisible(to) : queries.visible(to);
    c.SetNumFriendlyUnitsOfType(queries.friendly_count(to) - (to == FormationLocation()));
    c.mountain = queries.mountain(to);
    c.impassable = queries.impassable(to) && !c.mountain;
    c.water = queries.water(to);
    c.valid_location = queries.placement(to, 1) == 1;
    c.valid_stop = c.valid_location;
    c.revealed = sight ? sight->IsRevealed(to) : queries.revealed(to);
    c.full = c.GetNumFriendlyUnitsOfType() >= unit_limit;
    c.foreign_city = c.enemy_city = c.foreign_district = c.enemy_district = false;
    c.feature_blocks = false;
    if (c.visible) {
        const auto units = queries.occupants(to);
        if (units.city_owner != -1 && units.city_owner != owner) {
            c.enemy_city = queries.at_war(owner, units.city_owner);
            c.foreign_city = !c.enemy_city;
        }
        const auto district = units.defensible_district_owner;
        if (district && *district != owner) {
            c.enemy_district = queries.at_war(owner, *district);
            c.foreign_district = !c.enemy_district;
        }
        c.enemy_unit = units.enemy_unit;
        c.enemy_obstructs = units.enemy_obstructs;
        if (const auto feature = queries.feature(to)) {
            if (const auto rule = feature->first_movement) {
                c.feature_blocks = !rule->passthrough && !(rule->destination && PathDest(to));
            } else {
                // Danger is skipped when either axis matches.
                c.feature_blocks = feature->danger > 0 && to.x != destination.x
                    && to.y != destination.y && (!IsHuman() || IsAutomated());
            }
        }
    } else {
        c.enemy_unit = c.enemy_obstructs = false;
    }
    c.remembered_water = (c.revealed || (parent && parent->cache.revealed))
        ? c.water : parent && parent->cache.remembered_water;
}

// Linux XP2 RVA 0x2945790
void PathSearch::CalculateMovementPoints(const PathNode* parent, const PathNode& child) {
    if (last.parent == parent && last.child == &child) {
        return;
    }
    if (!parent) {
        last = {nullptr, &child, 0, GetStartingMovementRemaining(), 0, 1};
        return;
    }
    const auto from = parent->location();
    const auto to = child.location();
    const bool revealed = parent->cache.revealed || child.cache.revealed;
    const bool water = revealed ? queries.water(to) : parent->cache.remembered_water;
    auto turn = parent->turn;
    auto available = parent->remaining_q8;
    auto selector = ZoneOfControl::query;
    bool slowed = false;
    if (available <= 0) {
        turn = add(turn, 1);
        slowed = queries.renewal_zoc(from, to);
        selector = slowed ? ZoneOfControl::slowed : ZoneOfControl::clear;
        const bool renew_naval = slowed ? queries.water(from) : water;
        available = q8(GetBaseMoves(renew_naval ? 0 : 2));
    }
    int32_t cost = parent->exit_q8;
    int32_t exit = 0;
    if (revealed) {
        auto step = queries.edge(from, to);
        if (group) step.formation = group;
        step.moves = {GetBaseMoves(water ? 0 : 2), q8(GetMaxMoves()), available};
        if (selector == ZoneOfControl::query && !(flags & 0x800)) {
            slowed = queries.slowed_by_zoc(from, to);
        }
        auto values = step.CostValues(0, selector);
        cost = add(cost, step.MovementCost(values, slowed, flags));
        exit = values.GetToPlotExitCost();
    } else if (cost == 0) {
        cost = q8(1);
    }
    auto remaining = subtract(available, cost);
    if (remaining < 0) {
        remaining = exit = 0;
        if (parent->turn == turn && !(from == FormationLocation() && (flags & 0x100))) {
            turn = add(turn, 1);
        } else if (available > 0) {
            cost = available;
        } else if (cost <= 0) {
            cost = q8(1);
        }
    }
    last = {parent, &child, cost, remaining, exit, turn};
}

// Linux XP2 RVA 0x2945c40
bool PathSearch::PathAdd(const PathNode* parent, PathNode& child, int32_t event) {
    if (event != 5) {
        CalculateMovementPoints(parent, child);
        child.remaining_q8 = GetLastMovementRemaining();
        child.turn = GetLastMovementTurns();
        child.exit_q8 = GetLastMovementExitCost();
    }
    return true;
}

// Linux XP2 RVA 0x2946a80
bool PathSearch::PathValid(const PathNode* parent, PathNode& child) {
    PathNodeInitializeCache(parent, child);
    CalculateMovementPoints(parent, child);
    if (!parent) {
        return true;
    }
    const auto to = child.location();
    const auto& c = child.cache;
    if (to == FormationLocation() || c.feature_blocks) {
        return false;
    }
    const auto from = parent->location();
    const auto territory = queries.plot_owner(from);
    const bool manual = IsHuman() && !IsAutomated();
    const bool unrestricted = (flags & 4) != 0;

    // Start with the proposed edge. The child may still link to a different parent.
    int32_t next_turn = -1;
    bool obstruction = false;
    const PathNode* node = &child;
    auto turn = GetLastMovementTurns();
    bool first = true;
    while (node) {
        const bool destination_node = PathDest(node->location());
        const auto& stop = node->cache;
        if ((next_turn != -1 || destination_node) && (turn != next_turn || obstruction)) {
            if (stop.visible) {
                if (!(stop.enemy_city && CanAttack()) && stop.GetNumFriendlyUnitsOfType() >= unit_limit
                    && !unrestricted && (!(flags & 0x1000) || turn < 2)) {
                    if (destination_node) {
                        abort = true;
                    }
                    return false;
                }
                if ((stop.mountain || stop.impassable)
                    && (!stop.valid_stop || (!unrestricted && !manual))) {
                    return false;
                }
                if ((flags & 0x80) && stop.water) {
                    return false;
                }
            }
            if (!unrestricted && stop.foreign_city) {
                return false;
            }
        }
        obstruction = stop.enemy_city || (stop.enemy_unit && stop.enemy_obstructs);
        next_turn = turn;
        node = first ? parent : node->parent;
        first = false;
        if (node) {
            turn = node->turn;
        }
    }

    const auto& p = parent->cache;
    if (c.revealed && (IncludesLandUnit() || IncludesNavalUnit())) {
        if (IncludesLandUnit() && c.water != p.water) {
            const bool allowed = c.water ? queries.can_embark(from, to)
                : queries.can_disembark(from, to, (flags & 0x2000) != 0);
            if (!allowed) {
                return false;
            }
        } else if (!c.valid_location) {
            return false;
        }
    }
    if (GetDomainType() != 1) {
        const bool attack = CanAttack() && ((flags & 0x10)
            ? destination.x == -9999 || destination.y == -9999 || PathDest(to)
            : (flags & 0x1000) && GetLastMovementTurns() > 1);
        if (!attack && (c.enemy_city || c.enemy_district || c.enemy_unit)) {
            return false;
        }
        if (CanAttack() && !unrestricted && c.enemy_unit && grid.IsAdjacentPlotCoord(FormationLocation(), to)
            && c.enemy_obstructs && p.full) {
            return false;
        }
    }
    if (territory != -1) {
        if ((flags & 2) && queries.at_war(territory, owner)) {
            return false;
        }
        if (GetBarbarianTribeIndex() >= 0 && queries.clans_active()
            && queries.bribe_turns(GetBarbarianTribeIndex(), territory) > 0) {
            return false;
        }
    }
    if (((flags & 8) || IsAutomated()) && parent->turn <= 1 && queries.influence(to) > 0) {
        return false;
    }
    if ((flags & 0x8000) && parent->turn <= 1 && c.water && queries.influence(to) > 0) {
        return false;
    }
    if (!(flags & 1) || from == FormationLocation()) {
        return true;
    }
    return p.revealed && (territory == owner || territory == -1
        || !queries.enforces_borders(territory) || queries.at_war(territory, owner)
        || queries.open_borders_from(owner, territory));
}

// Linux XP2 RVA 0x294ae50
int32_t AddClamped(int32_t a, int32_t b, bool* overflow) {
    const auto sum = static_cast<std::int64_t>(a) + b;
    const auto result = std::clamp<std::int64_t>(sum, INT32_MIN, INT32_MAX);
    if (overflow && result != sum) {
        *overflow = true;
    }
    return static_cast<int32_t>(result);
}

// Linux XP2 RVA 0x293dba0
int32_t Formation::GetReligionType(const Units& units) const {
    for (const auto id : members) {
        auto member = units.find(id);
        if (member != units.end()) return member->second.religion;
    }
    return -1;
}

// Linux XP2 RVA 0x293daf0
int32_t Placement::GetLocationLayer(PlotCoord formation_location) const {
    if (!formation_location.IsValid() || formation.members.empty()) return -1;
    return unit_layer ? unit_layer(owner, formation.members.front(), formation_location) : layer;
}

// Linux XP2 RVA 0x2702e40
int32_t Formation::GetDomain() const {
    return domain;
}

// Linux XP2 RVA 0x294aed0
bool Formation::IgnoresZOC() const {
    return ignores_zoc;
}

// Linux XP2 RVA 0x294a980
int32_t PathSearch::GetLastMovementTurns() const { return last.turn; }

// Linux XP2 RVA 0x294a990
int32_t PathSearch::GetLastMovementRemaining() const { return last.remaining_q8; }

// Linux XP2 RVA 0x294a9b0
int32_t PathSearch::GetLastMovementExitCost() const { return last.exit_q8; }

// Linux XP2 RVA 0x294acd0
int32_t PathSearch::GetLastMovementCost() const { return last.cost_q8; }

// Linux XP2 RVA 0x294ac40
const visibility::Instance* PathSearch::GetPlayerVisibility() const { return sight; }

// Linux XP2 RVA 0x294ac80
int32_t PathSearch::GetStartingMovementRemaining() const { return starting_q8; }

// Linux XP2 RVA 0x294aca0
std::optional<PlotCoord> PathSearch::GetFinalDestination() const { return final_destination; }

// Linux XP2 RVA 0x294acb0
int32_t PathSearch::GetBaseMoves(int32_t for_domain) const { return base_moves.at(for_domain); }

// Linux XP2 RVA 0x294acc0
int32_t PathSearch::GetMaxMoves() const { return maximum; }

// Linux XP2 RVA 0x294ad00
bool PathSearch::IncludesLandUnit() const { return includes_land; }

// Linux XP2 RVA 0x294ade0
bool PathSearch::IncludesNavalUnit() const { return includes_naval; }

// Linux XP2 RVA 0x294af10
bool PathSearch::IncludesAirUnit() const { return includes_air; }

// Linux XP2 RVA 0x294af20
bool PathSearch::IncludesHoverUnit() const { return includes_hover; }

// Linux XP2 RVA 0x294ad10
bool PathSearch::IsHuman() const { return human; }

// Linux XP2 RVA 0x294ad20
bool PathSearch::IsAutomated() const { return automated; }

// Linux XP2 RVA 0x294af00
bool PathSearch::IsEmbarked() const { return embarked; }

// Linux XP2 RVA 0x294adc0
bool PathSearch::CanAttack() const { return can_attack; }

// Linux XP2 RVA 0x294adf0
int32_t PathSearch::GetBarbarianTribeIndex() const { return tribe; }

// Linux XP2 RVA 0x294acf0
int32_t PathSearch::GetOwner() const {
    return owner;
}

// Linux XP2 RVA 0x294adb0
int32_t PathSearch::GetDomainType() const {
    return domain;
}

// Linux XP2 RVA 0x294af60
int32_t PathSearch::GetReligion() const {
    return religion;
}

// Linux XP2 RVA 0x294af50
bool PathSearch::IgnoresZOC() const {
    return ignores_zoc;
}

// Standalone searches without a Map use the same dense plot lookup on their grid.
static std::optional<PlotCoord> destination_plot(const PathSearch& path) {
    if (path.map) {
        const auto* plot = path.map->GetPlot(path.destination);
        if (plot) return plot->location;
        return std::nullopt;
    }
    const auto [x, y] = path.destination;
    if (x == -9999 || y == -9999) return std::nullopt;
    const auto [width, height, wrap_x, wrap_y] = path.grid;
    const PlotCoord p{Map::CoordRange(x, width, wrap_x), Map::CoordRange(y, height, wrap_y)};
    if (p.x < 0 || p.x >= width || p.y < 0 || p.y >= height) return std::nullopt;
    return p;
}

// Linux XP2 RVA 0x2947210
void PathSearch::PathInitialize(const PathFormation& input) {
    group = input.formation;
    const auto& formation = *group;
    owner = input.owner;
    includes_land = formation.IncludesUnitOfDomain(input.units, 2);
    includes_naval = formation.IncludesUnitOfDomain(input.units, 0);
    includes_air = formation.IncludesUnitOfDomain(input.units, 1);
    includes_hover = formation.IncludesUnitOfDomain(input.units, 4);
    religion = formation.GetReligionType(input.units);
    ignores_zoc = formation.IgnoresZOC();
    tribe = input.tribe;
    embarked = automated = can_attack = false;
    maximum = 0;
    sight = queries.player_visibility ? &queries.player_visibility(owner) : nullptr;
    unit_limit = input.unit_limit;
    formation_location = input.location.value_or(origin);
    final_destination = destination_plot(*this);
    human = input.human;
    base_moves.fill(INT32_MAX);
    for (const auto id : formation.members) {
        const auto found = input.units.find(id);
        if (found == input.units.end()) {
            continue;
        }
        const auto& unit = found->second;
        embarked |= unit.IsEmbarked();
        automated |= queries.is_automated(id);
        can_attack |= unit.can_attack;
        // Both minima re-query a winning or tied value before storing it.
        if (maximum >= unit.GetMaxMoves()) maximum = unit.GetMaxMoves();
        for (int32_t i = 0; i < 5; ++i) {
            if (base_moves[i] >= unit.GetBaseMoves(i)) base_moves[i] = unit.GetBaseMoves(i);
        }
    }
    if (IncludesNavalUnit() || IsEmbarked()) {
        domain = 0;
    } else if (IncludesLandUnit()) {
        domain = 2;
    } else if (IncludesAirUnit()) {
        domain = 1;
    } else if (IncludesHoverUnit()) {
        domain = 4;
    }
    layer = queries.location_layer ? queries.location_layer(FormationLocation()) : -1;
    last = {};
    starting_q8 = formation.GetMovesRemaining();
}

// Linux XP2 RVA 0x2946520
int32_t PathSearch::PathCost(const PathNode& parent, const PathNode& child) {
    CalculateMovementPoints(&parent, child);
    const auto from = parent.location();
    const auto to = child.location();
    const bool water = queries.water(to);
    const bool explore = flags & 0x40;
    const bool automatic = !IsHuman() || IsAutomated();
    const bool revealed = child.cache.revealed;
    auto score = static_cast<int32_t>(static_cast<uint32_t>(GetLastMovementCost()) * 1000u);
    const auto charge = [&](int32_t points) { score = add(score, q8(points)); };
    if (GetLastMovementRemaining() <= 0) {
        charge(4);
        if (revealed) {
            if (IncludesLandUnit() && !queries.water(from) && water && !queries.can_embark(from, to)) {
                charge(1000000);
            }
            if (IncludesLandUnit() && queries.water(from) && !water &&
                !queries.can_disembark(from, to, flags & 0x2000)) {
                charge(1000000);
            }
            if (explore && !queries.hills(to)) {
                charge(300);
            }
            // Repeat the full-width lookup. The node cache retains only 16 bits.
            if (unit_limit && !(flags & 4) && queries.friendly_count(to) >= unit_limit) {
                charge(1000000);
            }
            if (queries.mountain(to) && automatic) {
                charge(1000000);
            }
            if (queries.canyon(to) && automatic) {
                charge(1000000);
            }
            if (queries.plot_owner(to) != owner) {
                charge(3);
            }
        }
    }
    if (explore) {
        const auto* sight = GetPlayerVisibility();
        const auto count = sight ? sight->GetAdjacentNonRevealedCount(to) : queries.adjacent_nonrevealed(to);
        const auto unseen = !(sight ? sight->IsRevealed(to) : queries.revealed(to));
        charge(static_cast<int32_t>((7u - static_cast<uint32_t>(count) - unseen) * 10u));
    }
    if (revealed && IncludesLandUnit() && water && automatic) {
        charge(1000);
    }
    charge(revealed || explore ? 2 : 3);
    return score;
}

// Linux XP2 RVA 0x2947510
int32_t PathSearch::PathNodeExtraChildrenCount(const PathNode& node) const {
    return IncludesNavalUnit() ? 0 : static_cast<int32_t>(queries.portal_exits(node.location()).size());
}

// Linux XP2 RVA 0x2947550
bool PathSearch::PathNodeGetExtraChildren(const PathNode& node, int32_t index, PlotCoord& out) const {
    const auto exits = queries.portal_exits(node.location());
    if (index < 0 || static_cast<std::size_t>(index) >= exits.size()) {
        return false;
    }
    out = exits[index];
    return true;
}

// Linux XP2 RVA 0x294ad40
void PathNode::Cache::SetNumFriendlyUnitsOfType(uint32_t count) {
    friendly = static_cast<std::uint16_t>(count);
}

// Linux XP2 RVA 0x294a940
uint32_t PathNode::Cache::GetNumFriendlyUnitsOfType() const { return friendly; }

// Linux XP2 RVA 0x2a520d0
PathNode PathNode::WorkingNode() { return {-1, -1}; }

// Linux XP2 RVA 0x2a52b30
PackedCoord::PackedCoord(uint32_t x, uint32_t y)
    : value(static_cast<std::uint16_t>((x << 8) | (y & 255))) {}

// Linux XP2 RVA 0x2a52ee0
int32_t PackedCoord::GetX() const { return value >> 8; }

// Linux XP2 RVA 0x2a52ef0
int32_t PackedCoord::GetY() const { return value & 255; }

// Linux XP2 RVA 0x2a525a0
PlotCoord PackedCoord::GetCoord() const { return {GetX(), GetY()}; }

// Linux XP2 RVA 0x2a52210
void PathNode::Clear() {
    parent = nullptr;
    total_q8 = known_q8 = exit_q8 = heuristic = remaining_q8 = turn = 0;
    status = Status::unseen;
    children.clear();
    cache.initialized = false;
}

// Linux XP2 RVA 0x2a51490
void PathNode::PushChild(const PathNode& child) {
    children.emplace_back(child.x, child.y);
}

namespace {

PathDelegates formation_delegates() {
    PathDelegates d;
    d.is_path_dest = [](PlotCoord p, const void*, TwoLayer& f) {
        return f.path.PathDest(p);
    };
    d.dest_valid = [](PlotCoord p, const void* data, TwoLayer& f) {
        return f.GetScratchBuffer().PathDestValid(p, data != nullptr);
    };
    d.edge_cost = [](PathNode& parent, PathNode& child, int, const void*, TwoLayer& f) {
        return f.GetScratchBuffer().PathCost(parent, child);
    };
    d.valid = [](PathNode* parent, PathNode& child, int, const void*, TwoLayer& f) {
        return f.GetScratchBuffer().PathValid(parent, child);
    };
    d.notify_child = [](PathNode* parent, PathNode& child, int event, const void*, TwoLayer& f) {
        return f.GetScratchBuffer().PathAdd(parent, child, event);
    };
    d.notify_list = [](PathNode*, PathNode& node, int event, const void*, TwoLayer& f) {
        return f.PathNodeAdd(node, event);
    };
    d.extra_count = [](const PathNode& node, TwoLayer& f) {
        return f.GetScratchBuffer().PathNodeExtraChildrenCount(node);
    };
    d.extra_child = [](const PathNode& node, int index, PlotCoord& out, TwoLayer& f) {
        return f.path.PathNodeGetExtraChildren(node, index, out);
    };
    d.initialize = [](const void*, const PathFormation* input, TwoLayer& f) {
        if (!input || !input->formation) throw std::invalid_argument("Missing path formation");
        f.GetScratchBuffer().PathInitialize(*input);
    };
    d.uninitialize = [](TwoLayer& f) { f.path.PathUninitialize(); };
    return d;
}

}  // namespace

// Adapt the existing trade, map and region callback objects to individual slots.
PathDelegates BindCallbacks(PathCallbacks& c) {
    PathDelegates d;
    d.is_path_dest = [&c](PlotCoord p, const void*, TwoLayer&) { return c.PathDest(p); };
    d.dest_valid = [&c](PlotCoord p, const void*, TwoLayer&) { return c.PathDestValid(p); };
    d.edge_cost = [&c](PathNode& a, PathNode& b, int, const void*, TwoLayer&) {
        return c.PathCost(a, b);
    };
    d.valid = [&c](PathNode* a, PathNode& b, int, const void*, TwoLayer&) {
        return c.PathValid(a, b);
    };
    d.notify_child = [&c](PathNode* a, PathNode& b, int event, const void*, TwoLayer&) {
        return c.PathAdd(a, b, event);
    };
    d.notify_list = [&c](PathNode*, PathNode& b, int event, const void*, TwoLayer&) {
        return c.PathNodeAdd(b, event);
    };
    d.extra_count = [&c](const PathNode& n, TwoLayer&) { return c.PathNodeExtraChildrenCount(n); };
    d.extra_child = [&c](const PathNode& n, int i, PlotCoord& out, TwoLayer&) {
        return c.PathNodeGetExtraChildren(n, i, out);
    };
    d.initialize = [&c](const void*, const PathFormation*, TwoLayer&) { c.PathInitialize(); };
    d.uninitialize = [&c](TwoLayer&) { c.PathUninitialize(); };
    return d;
}

// Linux XP2 RVA 0x2a501b0
InitializationParameters::InitializationParameters() = default;

// Linux XP2 RVA 0x2a50260
InitializationParameters::InitializationParameters(const Map& map)
    : grid{map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY()} {}

// Linux XP2 RVA 0x2a53e50
TwoLayer::TwoLayer() = default;

// Standalone adapter for an initialized finder. Only the direct formation
// tests opt in to a heuristic. The movement pool binds the XP2 defaults.
TwoLayer::TwoLayer(Grid grid, Execution host, PathCallbacks* callbacks) : TwoLayer() {
    execution = host;
    InitializationParameters parameters;
    parameters.grid = grid;
    if (callbacks) {
        parameters.delegates = BindCallbacks(*callbacks);
        InitializeInstance(parameters);
    } else {
        parameters.delegates = formation_delegates();
        parameters.delegates.heuristic = &PathSearch::PathHeuristic;
        Initialize(parameters);
    }
}

// Linux XP2 RVA 0x2a50590
void TwoLayer::UninitializeInstance() {
    // Discard references to released nodes. The original never uses them
    // between destruction of the rows and the next initialization.
    open.clear();
    closed.clear();
    pending.clear();
    last_node = nullptr;
    path.last = {};
    std::vector<PathNode>().swap(normal_nodes);
}

// Linux XP2 RVA 0x2a540c0
void TwoLayer::Uninitialize() {
    UninitializeInstance();
    std::vector<PathNode>().swap(partial_nodes);
}

// Linux XP2 RVA 0x2a50650
void TwoLayer::InitializeInstance(const InitializationParameters& parameters) {
    const auto grid = parameters.grid;
    if (grid.width < 0 || grid.height < 0 || grid.width > 32768 || grid.height > 32768) {
        throw std::invalid_argument("Pathfinder dimensions must fit signed node coordinates");
    }
    Uninitialize();
    static_cast<PathDelegates&>(*this) = parameters.delegates;
    data = parameters.data;
    path.grid = grid;
    path.origin = path.destination = {-1, -1};
    path.flags = 0;
    force_reset = false;
    SetAbort(false);
    pending.reserve(16);
    normal_nodes.reserve(grid.width * grid.height);
    for (int32_t x = 0; x < grid.width; ++x) {
        for (int32_t y = 0; y < grid.height; ++y) {
            auto& node = normal_nodes.emplace_back(PathNode::WorkingNode());
            node.x = static_cast<std::int16_t>(x);
            node.y = static_cast<std::int16_t>(y);
        }
    }
}

// Linux XP2 RVA 0x2a53ee0
void TwoLayer::Initialize(const InitializationParameters& parameters) {
    Uninitialize();
    InitializeInstance(parameters);
    partial_nodes = normal_nodes;
}

// Linux XP2 RVA 0x294b910
MovementPathFinder::MovementPathFinder() = default;

// Linux XP2 RVA 0x294b970
void MovementPathFinder::Initialize(const InitializationParameters& parameters) {
    TwoLayer::Initialize(parameters);
}

// Linux XP2 RVA 0x294b980
void MovementPathFinder::Uninitialize() { TwoLayer::Uninitialize(); }

// Linux XP2 RVA 0x2a50910
void TwoLayer::GetLock() { lock.lock(); }

// Linux XP2 RVA 0x2a50920
bool TwoLayer::TryLock() { return lock.try_lock(); }

// Linux XP2 RVA 0x2a50930
void TwoLayer::ReleaseLock() { lock.unlock(); }

// Linux XP2 RVA 0x2945100
MovementPathFinder* Movement::AcquirePathFinder() {
    if (finders.empty()) throw std::logic_error("Formation pathfinder pool is not initialized");
    for (;;) {
        for (auto& finder : finders) {
            if (finder->TryLock()) return finder.get();
        }
        std::this_thread::yield();
    }
}

// Linux XP2 RVA 0x2947620
void Movement::Uninitialize() {
    while (!finders.empty()) finders.pop_back();
}

// Linux XP2 RVA 0x294a930
void* TwoLayer::GetScratchPointer1() { return scratch1; }

// Linux XP2 RVA 0x294a950
PathSearch& TwoLayer::GetScratchBuffer() { return path; }

// Linux XP2 RVA 0x294a960
uint32_t TwoLayer::GetInfo() const { return path.flags; }

// Linux XP2 RVA 0x294abf0
PathNode* TwoLayer::GetLastNode() { return last_node; }

// Linux XP2 RVA 0x294ac20
int32_t TwoLayer::GetDestX() const { return path.destination.x; }

// Linux XP2 RVA 0x294ac30
int32_t TwoLayer::GetDestY() const { return path.destination.y; }

// Linux XP2 RVA 0x2c10d80
int32_t TwoLayer::GetStartX() const { return path.origin.x; }

// Linux XP2 RVA 0x2c10d90
int32_t TwoLayer::GetStartY() const { return path.origin.y; }

// Linux XP2 RVA 0x2d063e0
bool TwoLayer::IsWrapX() const { return path.grid.wrap_x; }

// Linux XP2 RVA 0x2d063f0
bool TwoLayer::IsWrapY() const { return path.grid.wrap_y; }

// Linux XP2 RVA 0x294add0
void TwoLayer::SetAbort(bool abort) { path.abort = abort; }

// Linux XP2 RVA 0x2a541a0
const Map::Plot* TwoLayer::GetPathEndTurnPlot() const {
    const PathNode* node = last_node;
    if (!node) return nullptr;
    if (node->parent) {
        while (node && node->turn != 1) node = node->parent;
        if (!node) return nullptr;
    }
    if (!path.map) throw std::logic_error("A path end plot requires a bound map");
    return path.map->GetPlot(node->location());
}

// Linux XP2 RVA 0x2949c00
PathDelegates::Destination TwoLayer::SetIsPathDestDelegate(Destination value) {
    return std::exchange(is_path_dest, std::move(value));
}

// Linux XP2 RVA 0x2949c60
PathDelegates::Node TwoLayer::SetValidDelegate(Node value) {
    return std::exchange(valid, std::move(value));
}

// Linux XP2 RVA 0x2949ca0
PathDelegates::Node TwoLayer::SetNotifyListDelegate(Node value) {
    return std::exchange(notify_list, std::move(value));
}

// Linux XP2 RVA 0x2949ee0
PathDelegates::Node TwoLayer::SetNotifyChildDelegate(Node value) {
    return std::exchange(notify_child, std::move(value));
}

// Linux XP2 RVA 0x294a080
PathDelegates::Destination TwoLayer::SetDestValidDelegate(Destination value) {
    return std::exchange(dest_valid, std::move(value));
}

// Linux XP2 RVA 0x294a0d0
PathDelegates::Initializer TwoLayer::GetInitializeDelegate() const { return initialize; }

// Linux XP2 RVA 0x294a0f0
PathDelegates::Initializer TwoLayer::SetInitializeDelegate(Initializer value) {
    return std::exchange(initialize, std::move(value));
}

// Linux XP2 RVA 0x294a1e0
PathDelegates::Heuristic TwoLayer::SetHeuristicDelegate(Heuristic value) {
    return std::exchange(heuristic, std::move(value));
}

// Linux XP2 RVA 0x294ae00
bool TwoLayer::IsPathDest(PlotCoord p) {
    return is_path_dest && is_path_dest(p, data, *this) != 0;
}

// Linux XP2 RVA 0x2a52340
int32_t TwoLayer::udFunc(const Node& callback, PathNode* parent, PathNode& child, int32_t event) {
    return q8(callback ? callback(parent, child, event, data, *this) : 1);
}

// Linux XP2 RVA 0x2a52510
int32_t TwoLayer::udFunc(const Cost& callback, PathNode& parent, PathNode& child, int32_t event) {
    return callback ? callback(parent, child, event, data, *this) : q8(1);
}

// Linux XP2 RVA 0x294aab0
int32_t TwoLayer::GetWidth() const {
    return path.grid.width;
}

// Linux XP2 RVA 0x294aac0
int32_t TwoLayer::GetHeight() const {
    return path.grid.height;
}

// Linux XP2 RVA 0x294aad0
void TwoLayer::SetWrap(bool x, bool y) {
    path.grid.wrap_x = x;
    path.grid.wrap_y = y;
}

// Linux XP2 RVA 0x294aae0
void TwoLayer::ForceReset() {
    force_reset = true;
}

// Linux XP2 RVA 0x2949bf0
void TwoLayer::SetScratchPointer1(void* value) {
    scratch1 = value;
}

// Linux XP2 RVA 0x294ab80
void TwoLayer::SetScratchPointer2(void* value) {
    scratch2 = value;
}

// Linux XP2 RVA 0x21b78d0
void PlotsOnly::Initialize(const Unit& unit, bool moves_required, int32_t turns) {
    require_moves = moves_required;
    // The separate range read has no effect on the capacity calculation.
    const uint32_t radius = static_cast<uint32_t>(unit.GetMaxMoves()) * static_cast<uint32_t>(turns);
    positions.reserve(static_cast<int32_t>(1u + 3u * radius * (radius + 1)));
}

// Linux XP2 RVA 0x294a9d0
bool PlotsOnly::GetsCombatInfo() const { return false; }

// Linux XP2 RVA 0x21b7910
void PlotsOnly::AddReachablePosition(PlotCoord p, PlotCoord, uint32_t, int32_t remaining_q8,
                                     bool combat) {
    if (combat || (require_moves && remaining_q8 == 0)) return;
    if (std::find(positions.begin(), positions.end(), p) == positions.end()) positions.push_back(p);
}

// Linux XP2 RVA 0x2945150
bool MovementPathFinder::BreadthFirstPathDest(PlotCoord) const { return false; }

// Linux XP2 RVA 0x2949730
int32_t MovementPathFinder::BreadthFirstPathHeuristic(PlotCoord, PlotCoord, int32_t) const {
    return 0;
}

// Linux XP2 RVA 0x2945570
void MovementPathFinder::CustomMovesRemainingPathInitialize(const PathFormation& input) {
    path.PathInitialize(input);
    GetScratchBuffer().starting_q8 = q8(formation->GetMaxMoves(input.units));
}

// Linux XP2 RVA 0x2945160
bool MovementPathFinder::BreadthFirstPathValid(PathNode* parent, PathNode& child) {
    path.PathNodeInitializeCache(parent, child);
    path.CalculateMovementPoints(parent, child);
    auto& cache = GetScratchBuffer();
    if (parent && parent->cache.enemy_obstructs) return false;

    bool forced_stop = false;
    const auto to = child.location();
    if (const auto* plot = reach.plot(to)) {
        if (plot->district_type != -1 && path.queries.at_war(cache.GetOwner(), plot->owner)) {
            forced_stop = reach.district_hit_points(plot->district_type).value_or(0) > 0;
        }
        if (!forced_stop && reach.is_unit(to) && !(move_flags & 0x200)) {
            for (const auto& occupant : reach.units(to, cache.layer)) {
                if (path.queries.at_war(cache.GetOwner(), occupant.owner) && occupant.unit &&
                    fortify::IsCombat(*occupant.unit)) {
                    forced_stop = true;
                }
            }
        }
    }
    if (forced_stop) {
        auto& last = cache.last;
        last.cost_q8 = add(cache.GetLastMovementCost(), cache.GetLastMovementRemaining());
        last.remaining_q8 = last.exit_q8 = 0;
    }
    // Even a forced stop performs the source ZOC query before bypassing rejection.
    if (parent && !(move_flags & 0x200) && parent->location() != path.FormationLocation() &&
        reach.in_zoc(parent->location()) && !forced_stop) return false;
    if (cache.GetLastMovementTurns() > max_turns) return false;
    if (cache.GetLastMovementTurns() == max_turns &&
        cache.GetLastMovementRemaining() < q8(minimum_moves)) return false;
    return path.PathValid(parent, child);
}

// Linux XP2 RVA 0x294a5c0
bool MovementPathFinder::BreadthFirstPlanningPathNodeAdd(PathNode* parent, PathNode& node,
                                                         int32_t event) {
    auto* out = static_cast<PlotsOnly*>(GetScratchPointer1());
    if (out && (event == 5 || (!parent && event == 3))) {
        const auto p = node.location();
        const auto& c = node.cache;
        bool allowed = !c.visible || (c.valid_location && !c.mountain && !c.impassable);
        if (allowed && c.visible && c.GetNumFriendlyUnitsOfType()) {
            const auto occupants = reach.units(p, GetScratchBuffer().layer);
            allowed = occupants.empty() || occupants.front().owner == path.GetOwner();
        }
        if (allowed && path.queries.placement(p, MoveOptionsToPlacementValidateOptions(GetInfo()))) {
            out->AddReachablePosition(p, node.parent ? node.parent->location() : p,
                                      node.turn, node.remaining_q8, false);
        }
    }
    return PathNodeAdd(node, event);
}

// Linux XP2 RVA 0x294a7c0
bool MovementPathFinder::BreadthFirstPlanningChildNodeAdd(PathNode* parent, PathNode& child,
                                                          int32_t event) {
    auto* out = static_cast<PlotsOnly*>(GetScratchPointer1());
    if (!out || !out->GetsCombatInfo()) return path.PathAdd(parent, child, event);
    path.CalculateMovementPoints(parent, child);
    auto& cache = GetScratchBuffer();
    const auto p = child.location();
    out->AddReachablePosition(p, parent ? parent->location() : p, cache.GetLastMovementTurns(),
                              cache.GetLastMovementRemaining(), true);
    if (event != 5) {
        child.remaining_q8 = cache.GetLastMovementRemaining();
        child.turn = cache.GetLastMovementTurns();
        child.exit_q8 = cache.GetLastMovementExitCost();
    }
    return true;
}

// Linux XP2 RVA 0x294a2a0
void Movement::BreadthFirstSearch(const PathFormation& input, PlotCoord origin, PlotsOnly& out,
                                  bool full_moves, int32_t turns, uint32_t flags) {
    if (turns != 1 && turns != 2) return;
    if (!input.formation) throw std::invalid_argument("Missing path formation");
    auto& f = *AcquirePathFinder();
    f.SetScratchPointer1(&out);
    auto dest = f.SetIsPathDestDelegate([&f](PlotCoord p, const void*, TwoLayer&) {
        return f.BreadthFirstPathDest(p);
    });
    auto valid = f.SetValidDelegate([&f](PathNode* a, PathNode& b, int, const void*, TwoLayer&) {
        return f.BreadthFirstPathValid(a, b);
    });
    auto list = f.SetNotifyListDelegate([&f](PathNode* a, PathNode& b, int e, const void*, TwoLayer&) {
        return f.BreadthFirstPlanningPathNodeAdd(a, b, e);
    });
    auto child = f.SetNotifyChildDelegate([&f](PathNode* a, PathNode& b, int e, const void*, TwoLayer&) {
        return f.BreadthFirstPlanningChildNodeAdd(a, b, e);
    });
    auto dest_valid = f.SetDestValidDelegate({});
    auto initialize = f.GetInitializeDelegate();
    if (full_moves) {
        initialize = f.SetInitializeDelegate([&f](const void*, const PathFormation* request, TwoLayer&) {
            f.CustomMovesRemainingPathInitialize(*request);
        });
    }
    const auto restore = [&] {
        f.SetIsPathDestDelegate(std::move(dest));
        // XP2 saves an empty heuristic here, even if a caller had installed one.
        f.SetHeuristicDelegate({});
        f.SetValidDelegate(std::move(valid));
        f.SetNotifyListDelegate(std::move(list));
        f.SetNotifyChildDelegate(std::move(child));
        f.SetInitializeDelegate(std::move(initialize));
        f.SetDestValidDelegate(std::move(dest_valid));
        f.SetScratchPointer1(nullptr);
        f.ReleaseLock();
    };
    f.max_turns = turns;
    f.minimum_moves = 0;
    f.formation = input.formation;
    f.move_flags = flags | 0x800;
    if (!input.formation->HasMoved()) f.move_flags |= 0x100;
    try {
        f.GeneratePath(input, origin, PlotCoord::Default(), f.move_flags, false);
    } catch (...) {
        // A missing host query must not leave the borrowed result or callbacks installed.
        restore();
        throw;
    }
    restore();
}

// Linux XP2 RVA 0x2947610
void Movement::SetMaxPathFinders(uint32_t count) {
    maximum = std::max(1u, count);
}

// Linux XP2 RVA 0x2947670
uint32_t Movement::GetMaxPathFinders() const {
    return maximum;
}

// Linux XP2 RVA 0x29475d0
void Movement::Initialize(const std::function<uint32_t(uint32_t, uint32_t)>& option) {
    const auto count = option(0xfbb4e6a9, 0xc181eb6e);
    if (count) SetMaxPathFinders(count);
}

// Linux XP2 RVA 0x2945f40
void Movement::Initialize(const Map& world) {
    map = &world;
    if (finders.size() > maximum) finders.resize(maximum);
    const Grid grid{world.GetGridWidth(), world.GetGridHeight(), world.IsWrapX(), world.IsWrapY()};
    for (auto it = finders.begin(); it != finders.end();) {
        auto& finder = **it;
        if (finder.GetWidth() != grid.width || finder.GetHeight() != grid.height) {
            it = finders.erase(it);
            continue;
        }
        finder.SetWrap(grid.wrap_x, grid.wrap_y);
        finder.ForceReset();
        ++it;
    }
    InitializationParameters parameters(world);
    parameters.delegates = formation_delegates();
    while (finders.size() < maximum) {
        auto finder = std::make_unique<MovementPathFinder>();
        finder->execution = execution;
        finder->Initialize(parameters);
        finders.push_back(std::move(finder));
    }
    for (auto& finder : finders) {
        finder->path.map = map;
        finder->SetScratchPointer1(nullptr);
        finder->SetScratchPointer2(nullptr);
    }
}

// Linux XP2 RVA 0x2a521f0
bool TwoLayer::isValid(PlotCoord p) const {
    return p.x >= 0 && p.y >= 0 && p.x < path.grid.width && p.y < path.grid.height;
}

// Linux XP2 RVA 0x2a523f0
int32_t TwoLayer::xRange(int32_t x) const {
    const auto width = path.grid.width;
    return !IsWrapX() ? x : x < 0 ? x % width + width : x % width;
}

// Linux XP2 RVA 0x2a523c0
int32_t TwoLayer::yRange(int32_t y) const {
    const auto height = path.grid.height;
    return !IsWrapY() ? y : y < 0 ? y % height + height : y % height;
}

PathNode& TwoLayer::normal(PlotCoord p) {
    return normal_nodes.at(p.x * path.grid.height + p.y);
}

// Linux XP2 RVA 0x2a54180
PathNode& TwoLayer::GetPartialMoveNode(PlotCoord p) {
    return partial_nodes.at(p.x * path.grid.height + p.y);
}

// Linux XP2 RVA 0x29455e0
bool TwoLayer::PathNodeAdd(PathNode& node, int32_t event) {
    const auto to = node.location();
    if (static_cast<uint32_t>(event) > 1 || node.remaining_q8 <= 0 || IsPathDest(to)) {
        return true;
    }
    if ((GetInfo() & 4) && !path.queries.mountain(to) && !path.queries.canyon(to)) {
        return true;
    }
    auto& partial = GetPartialMoveNode(to);
    partial.remaining_q8 = 0;
    partial.turn = node.turn;
    partial.heuristic = node.heuristic;
    const auto penalty = static_cast<int32_t>(static_cast<uint32_t>(node.remaining_q8) * 1000u);
    partial.known_q8 = AddClamped(node.known_q8, penalty);
    partial.total_q8 = node.total_q8;
    partial.exit_q8 = node.exit_q8;
    partial.parent = node.parent;
    partial.cache = node.cache;
    AddToOpen(partial);
    return true;
}

// Linux XP2 RVA 0x2a517c0
void TwoLayer::AddToOpen(PathNode& node) {
    node.status = PathNode::Status::open;
    auto pos = open.begin();
    const auto key = [](const PathNode& n) { return std::pair{n.total_q8, n.known_q8}; };
    if (!open.empty() && !(key(node) < key(*open.front()))) {
        const auto distance = [&](const PathNode& end) {
            return std::fabs(static_cast<float>(subtract(node.total_q8, end.total_q8)) / 256.0f);
        };
        if (key(node) > key(*open.back())) {
            pos = open.end();
        } else if (distance(*open.front()) > distance(*open.back())) {
            pos = open.end();
            while (pos != open.begin() && key(node) < key(**std::prev(pos))) {
                --pos;
            }
        } else {
            while (pos != open.end() && key(node) > key(**pos)) {
                ++pos;
            }
        }
    }
    const bool at_head = pos == open.begin();
    open.insert(pos, &node);
    udFunc(notify_list, nullptr, node, at_head ? 1 : 0);
}

// Linux XP2 RVA 0x2a514d0
void TwoLayer::UpdateOpenNode(PathNode& node) {
    auto current = std::find(open.begin(), open.end(), &node);
    if (current == open.end()) {
        throw std::logic_error("Missing open node");
    }
    auto pos = current;
    while (pos != open.begin() && node.total_q8 < (*std::prev(pos))->total_q8) {
        --pos;
    }
    open.splice(pos, open, current);
}

// Linux XP2 RVA 0x2a50de0
PathNode* TwoLayer::GetBest() {
    if (open.empty()) {
        return nullptr;
    }
    auto* node = open.front();
    open.pop_front();
    udFunc(notify_list, nullptr, *node, 2);
    node->status = PathNode::Status::closed;
    closed.push_back(node);
    udFunc(notify_list, nullptr, *node, 3);
    return node;
}

// Linux XP2 RVA 0x2a51bf0
void TwoLayer::Push(PathNode& node) {
    if (std::find(pending.begin(), pending.end(), &node) == pending.end()) {
        pending.push_back(&node);
    }
}

// Linux XP2 RVA 0x2a51c50
PathNode* TwoLayer::Pop() {
    if (pending.empty()) {
        return nullptr;
    }
    auto* result = pending.back();
    pending.pop_back();
    return result;
}

// Linux XP2 RVA 0x2a515b0
void TwoLayer::UpdateParents(PathNode& start) {
    for (auto* parent = &start; parent; parent = Pop()) {
        for (const auto packed : parent->children) {
            auto& child = normal(packed.GetCoord());
            const auto known = AddClamped(parent->known_q8, udFunc(edge_cost, *parent, child, 0));
            if (known < child.known_q8 && parent->parent != &child) {
                child.known_q8 = known;
                child.total_q8 = AddClamped(known, q8(child.heuristic));
                child.parent = parent;
                if (child.status == PathNode::Status::open) {
                    UpdateOpenNode(child);
                }
                udFunc(notify_child, parent, child, 3);
                Push(child);
            }
        }
    }
}

// Linux XP2 RVA 0x2a51150
void TwoLayer::LinkChild(PathNode& parent, PathNode& child) {
    const auto known = AddClamped(parent.known_q8, udFunc(edge_cost, parent, child, 0));
    udFunc(notify_child, &parent, child, 5);
    if (child.status != PathNode::Status::unseen) {
        parent.PushChild(child);
        if (known >= child.known_q8) {
            return;
        }
        child.parent = &parent;
        child.known_q8 = known;
        child.total_q8 = AddClamped(known, q8(child.heuristic));
        if (child.status == PathNode::Status::open) {
            UpdateOpenNode(child);
            udFunc(notify_child, &parent, child, 1);
        } else {
            udFunc(notify_child, &parent, child, 2);
            UpdateParents(child);
        }
        return;
    }
    child.parent = &parent;
    child.known_q8 = known;
    child.heuristic = heuristic
        ? heuristic(path, child.location(), path.destination, subtract(known, parent.known_q8))
        : 0;
    child.total_q8 = AddClamped(known, q8(child.heuristic));
    udFunc(notify_child, &parent, child, 4);
    AddToOpen(child);
    parent.PushChild(child);
}

// Linux XP2 RVA 0x2a50eb0
void TwoLayer::CreateChildren(PathNode& parent) {
    const auto visit = [&](PlotCoord p) {
        if (isValid(p)) {
            auto& child = normal(p);
            if (udFunc(valid, &parent, child, 0) > 0) {
                LinkChild(parent, child);
            }
        }
    };
    constexpr PlotCoord offsets[] = {{0, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, 0}, {-1, 1}};
    const auto q = parent.x - (parent.y >> 1);
    for (const auto delta : offsets) {
        // Range the axial row before converting back to offset coordinates.
        const auto y = yRange(parent.y + delta.y);
        visit({xRange(q + delta.x + (y >> 1)), y});
        if (path.abort) {
            return;
        }
    }
    if (!extra_count || !extra_child) return;
    const auto count = extra_count(parent, *this);
    for (int32_t i = 0; i < count; ++i) {
        PlotCoord exit;
        const bool found = extra_child(parent, i, exit, *this);
        if (!found) {
            throw std::logic_error("Portal exits changed during path generation");
        }
        visit(exit);
        if (path.abort) {
            return;
        }
    }
}

// Linux XP2 RVA 0x2a50d70
int32_t TwoLayer::Step() {
    last_node = GetBest();
    if (last_node) {
        CreateChildren(*last_node);
        if (path.abort) {
            last_node = nullptr;
        }
    }
    if (!last_node) return -1;
    return IsPathDest(last_node->location());
}

// Linux XP2 RVA 0x2947500
void PathSearch::PathUninitialize() const {}

// Linux XP2 RVA 0x2a50940
bool TwoLayer::GenerateInstancePath(const PathFormation* input, PlotCoord from, PlotCoord to,
                                    uint32_t flags, bool reuse) {
    reuse = reuse && !force_reset && from.x == GetStartX() && from.y == GetStartY()
        && flags == GetInfo();
    path.destination = to;
    path.origin = from;
    path.flags = flags;
    if (initialize) initialize(data, input, *this);
    const auto finish = [&] {
        if (uninitialize) uninitialize(*this);
    };
    if (!isValid(from)) {
        finish();
        return false;
    }
    if (!reuse) {
        for (auto* node : open) {
            node->Clear();
        }
        open.clear();
        for (auto* node : closed) {
            node->Clear();
        }
        closed.clear();
        for (auto& node : normal_nodes) {
            node.cache.initialized = false;
        }
        last_node = nullptr;
        pending.clear();
        force_reset = false;
        SetAbort(false);
        auto& root = normal(from);
        root.Clear();
        if (heuristic) {
            root.heuristic = heuristic(path, path.origin, path.destination, q8(-1));
            root.total_q8 = AddClamped(root.known_q8, q8(root.heuristic));
        } else {
            root.total_q8 = root.known_q8;
        }
        open.push_back(&root);
        udFunc(notify_list, nullptr, root, 1);
        udFunc(valid, nullptr, root, 0);
        udFunc(notify_child, nullptr, root, 0);
    }
    if (dest_valid && !dest_valid(to, data, *this)) {
        finish();
        return false;
    }
    // The validator receives the requested coordinates. The closed-node
    // probe then reloads the destination from the finder.
    const PlotCoord target{GetDestX(), GetDestY()};
    if (isValid(target) && normal(target).status == PathNode::Status::closed) {
        last_node = &normal(target);
        finish();
        return true;
    }
    int32_t result;
    do {
        result = Step();
    } while (result == 0);
    finish();
    return result != -1;
}

// Linux XP2 RVA 0x2a545e0
void TwoLayer::SetData(const void* value) {
    if (reset_on_data_change && data != value) {
        ForceReset();
    }
    data = value;
}

// Linux XP2 RVA 0x2a54220
bool TwoLayer::GeneratePath(const PathFormation& input, PlotCoord from, PlotCoord to,
                            uint32_t flags, bool reuse) {
    if (!input.formation || (execution.app_thread && execution.core_executing)) {
        return false;
    }
    SetData(input.formation);
    return GenerateInstancePath(input, from, to, flags, reuse);
}

// Linux XP2 RVA 0x293e9e0
bool Unit::GetIgnoreTerrainCost() const {
    return ignore_terrain_cost;
}

// Linux XP2 RVA 0x1fe4f10
int32_t Unit::GetDomain() const {
    return domain;
}

// Linux XP2 RVA 0x2c12ca0
bool Unit::IsEmbarked() const {
    return activity != skip_turn::intercept && embarked;
}

// Linux XP2 RVA 0x293e9f0
bool Unit::HasEscortMobility() const {
    return escort_mobility;
}

// Linux XP2 RVA 0x293d420
bool Formation::GetIgnoreCost(const Units& units) const {
    return ignores(*this, units, [](const Unit& unit) { return unit.GetIgnoreTerrainCost(); });
}

// Linux XP2 RVA 0x2422af0
void Unit::SetIgnoreTerrain(int32_t index, bool value) {
    ignore_terrain.at(index) = value;
}

// Linux XP2 RVA 0x2422b20
void Unit::SetIgnoreFeature(int32_t index, bool value) {
    ignore_feature.at(index) = value;
}

// Linux XP2 RVA 0x2c27c70
void Unit::RemoveInvalidTerrain(int32_t index) {
    if (index != -1 && index < static_cast<int32_t>(invalid_terrain.size())) {
        invalid_terrain.at(index) = false;
    }
}

// Linux XP2 RVA 0x2422b80
void Unit::SetIgnoreZOC(bool value) {
    ignores_zoc = value;
}

// Linux XP2 RVA 0x20df190
bool Unit::IgnoresZOC() const {
    return ignores_zoc;
}

// Linux XP2 RVA 0x2c28a20
void Unit::SetCanMoveAfterAttacking(int32_t delta) {
    move_after_attacking = add(move_after_attacking, delta);
    if (move_after_attacking < 0) move_after_attacking = 0;
}

// Linux XP2 RVA 0x2702c60
const MovementModifiers& Unit::GetMovementModifiers() const {
    return modifiers;
}

// Linux XP2 RVA 0x2c27cc0
bool Unit::GetIgnoreTerrain(int32_t index) const {
    // XP2 bounds this read using the separate invalid-terrain vector.
    return index >= 0 && static_cast<std::size_t>(index) < invalid_terrain.size()
        && ignore_terrain.at(index);
}

// Linux XP2 RVA 0x2c27d00
bool Unit::GetIgnoreFeature(int32_t index) const {
    return index >= 0 && static_cast<std::size_t>(index) < ignore_feature.size()
        && ignore_feature[index];
}

// Linux XP2 RVA 0x2c27990
int32_t Unit::GetBaseMoves(int32_t requested_domain) const {
    if (!base_moves) {
        return 0;
    }
    if ((requested_domain == 0 && can_embark)
        || (requested_domain == -1 && GetDomain() != 1 && IsEmbarked())) {
        if (fight_while_embarked) return *base_moves;
        const auto bonus = movement_owner ? movement_owner->GetEmbarkedMovementModifier()
                                          : modifiers.embarked_bonus;
        return add(modifiers.embarked_base, bonus);
    }
    return requested_domain == domain || requested_domain == -1 || domain == 4 || domain == 1
        ? *base_moves : 0;
}

// Linux XP2 RVA 0x2c27180
int32_t Unit::GetMaxMoves() const {
    const auto& bonuses = GetMovementModifiers();
    const auto* owner = bonuses.diplomacy;
    const auto extra = owner ? owner->GetCurrentDiplomaticMovementModifier(owner->current_turn())
                             : bonuses.diplomatic_bonus;
    auto total = add(add(GetBaseMoves(), bonuses.GetExtraMoves()), extra);
    if (bonuses.plot_cost) {
        if (!IsEmbarked() && *bonuses.plot_cost == 1) {
            total = add(total, bonuses.GetClearTerrainStartMovement());
        }
        if (bonuses.territory == Territory::friendly) {
            total = add(total, bonuses.GetFriendlyTerritoryStartMovement());
        } else if (bonuses.territory == Territory::enemy) {
            total = add(total, bonuses.GetEnemyTerritoryStartMovement());
        }
    }
    return total;
}

// Linux XP2 RVA 0x213cc90
int32_t Unit::GetMovesRemaining() const {
    return remaining_q8;
}

// Linux XP2 RVA 0x2c27930
bool Unit::CanMove() const {
    return GetMovesRemaining() > 0;
}

// Linux XP2 RVA 0x2c27b50
bool Unit::HasMoved() const {
    return GetMovesRemaining() < q8(GetMaxMoves());
}

// Linux XP2 RVA 0x2c27140
int32_t Unit::GetMaxNumAttacks() const {
    return add(base_attacks == 0 ? 1 : base_attacks, GetBonusAttacks());
}

// Linux XP2 RVA 0x2bf5590
bool Unit::IsEligibleToHeal() const {
    return eligible_to_heal;
}

// Linux XP2 RVA 0x26b0d90
int32_t Unit::GetAttacksRemaining() const {
    return attacks_remaining;
}

// Linux XP2 RVA 0x2c27970
bool Unit::HasAttacked() const {
    return GetAttacksRemaining() < GetMaxNumAttacks();
}

// Linux XP2 RVA 0x2c27780
bool Unit::MovementDisabledThisTurn() const {
    return HasAttacked() && move_after_attacking <= 0;
}

// Linux XP2 RVA 0x2c27740
int32_t Unit::GetMovementMovesRemaining() const {
    return MovementDisabledThisTurn() ? 0 : remaining_q8;
}

// Linux XP2 RVA 0x293e9c0
void Unit::SetNeedsAttention(bool value) {
    needs_attention = value;
}

// Linux XP2 RVA 0x293cd80
bool Formation::IncludesUnitOfDomain(const Units& units, int32_t requested) const {
    for (const auto id : members) {
        if (units.at(id).domain == requested) {
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x294abb0
bool Formation::HasMoved() const {
    return has_moved;
}

// Linux XP2 RVA 0x26b0c10
bool Formation::HasMovedIntoZOC() const {
    return moved_into_zoc;
}

// Linux XP2 RVA 0x2beefd0
bool Formation::IsEmbarked() const {
    return embarked;
}

// Linux XP2 RVA 0x294aba0
bool Formation::CanAttack() const {
    return can_attack;
}

// Linux XP2 RVA 0x213d050
bool Formation::CanCapture() const {
    return can_capture;
}

// Linux XP2 RVA 0x293e7f0
int32_t Formation::GetFormationsMoves(const Units& units, int32_t (Unit::*query)(int32_t) const,
                                      int32_t domain) const {
    return formation_moves(*this, units, 9001,
        [=](const Unit& unit) { return (unit.*query)(domain); });
}

// Linux XP2 RVA 0x293d130
int32_t Formation::GetBaseMoves(const Units& units, int32_t /*requested_domain*/) const {
    // XP2 always passes -1 to the member reduction, even for a water step.
    return GetFormationsMoves(units, &Unit::GetBaseMoves, -1);
}

// Linux XP2 RVA 0x293d160
int32_t Formation::GetMaxMoves(const Units& units) const {
    return formation_moves(*this, units, 9001, [](const Unit& unit) { return unit.GetMaxMoves(); });
}

// Linux XP2 RVA 0x213d320
int32_t Formation::GetMovesRemaining() const {
    return remaining_q8;
}

// Linux XP2 RVA 0x293d100
bool Formation::CanMove() const {
    return remaining_q8 > 0;
}

// Linux XP2 RVA 0x293d4d0, 0x293d590, 0x293d6d0, 0x293d830
Ignores Formation::GetIgnores(const Units& units, int32_t terrain, int32_t feature) const {
    return {
        ignores(*this, units, [terrain](const Unit& unit) { return unit.GetIgnoreTerrain(terrain); }),
        ignores(*this, units, [feature](const Unit& unit) { return unit.GetIgnoreFeature(feature); }),
        ignores(*this, units, [](const Unit& unit) { return unit.CanIgnoreRivers(); }),
        ignores(*this, units, [](const Unit& unit) { return unit.CanIgnoreShores(); }),
    };
}

// Linux XP2 RVA 0x293d2c0
void Formation::SetHasMoved(Units& units, bool value) {
    has_moved = value;
    for (const auto id : members) {
        if (auto found = units.find(id); found != units.end()) {
            found->second.SetNeedsAttention(false);
        }
    }
}

// Linux XP2 RVA 0x20214e0
const Formation* Player::GetFormation(Id id) const {
    const auto link = units.at(id).formation;
    if (!link) return nullptr;
    const auto it = formations.find(*link);
    return it == formations.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2c277a0
int32_t Player::GetFormationMovesRemaining(Id id) const {
    const auto* formation = GetFormation(id);
    return formation ? formation->GetMovesRemaining() : q8(-1);
}

// Linux XP2 RVA 0x2c277d0
int32_t Player::GetFormationMaxMoves(Id id) const {
    const auto* formation = GetFormation(id);
    return formation ? formation->GetMaxMoves(units) : -1;
}

// Linux XP2 RVA 0x293d400
void Player::SyncMovesRemaining(Id id, Reporter& reports) {
    UpdateAttributes(id, reports);
}

// Native lookup dereferences every ID. The host must resolve all members.
// Linux XP2 RVA 0x293c830
void Player::UpdateAttributes(Id id, Reporter& reports) {
    auto& group = formations.at(id);
    require_members(group, units);
    group.embarked = false;
    group.can_embark = false;
    group.can_attack = false;
    group.includes_ranged = false;
    group.can_capture = false;
    group.ignores_zoc = false;
    group.domain = -1;
    // HasMoved is sticky until explicitly cleared.
    for (const auto member : group.members) {
        const auto& unit = units.at(member);
        group.embarked |= unit.IsEmbarked();
        group.can_embark |= unit.can_embark;
        group.can_attack |= unit.can_attack;
        group.ignores_zoc |= unit.IgnoresZOC();
        group.includes_ranged |= unit.ranged_combat > unit.combat || unit.bombard_combat > unit.combat;
        group.has_moved |= unit.HasMoved();
        if (unit.can_capture) {
            group.can_capture |= *unit.can_capture;
        } else {
            group.can_capture = false;
        }
        if (unit.IsEmbarked()) {
            group.domain = 0;
        } else if (group.domain == -1 || unit.GetDomain() < group.domain) {
            group.domain = unit.GetDomain();
        }
    }
    const auto available = formation_moves(group, units, q8(9001),
        [](const Unit& unit) { return unit.GetMovementMovesRemaining(); });
    if (group.remaining_q8 != available) {
        group.remaining_q8 = available;
        // XP2 reloads both the member end and the balance after each report.
        for (std::size_t i = 0; i < group.members.size(); ++i) {
            reports.Send({EventType::unit_moves, group.members[i], group.remaining_q8});
        }
    }
}

// Linux XP2 RVA 0x2c277f0
bool Player::ChangeUnitMovesRemaining(Id id, int32_t delta_q8, Reporter& reports) {
    auto& unit = units.at(id);
    const auto updated = std::max(0, add(unit.remaining_q8, delta_q8));
    if (updated == unit.remaining_q8) {
        return false;
    }
    if (unit.formation && formations.contains(*unit.formation)) {
        require_members(formations.at(*unit.formation), units);
    }
    unit.remaining_q8 = updated;
    reports.Send({EventType::unit_moves, id, unit.remaining_q8});
    if (unit.remaining_q8 == 0) {
        reports.Send({EventType::unit_exhausted, id, std::nullopt});
    }
    if (unit.formation && formations.contains(*unit.formation)) {
        SyncMovesRemaining(*unit.formation, reports);
    }
    return true;
}

// Linux XP2 RVA 0x293cf50
void Player::ChangeFormationMovesRemaining(Id id, int32_t delta_q8, Reporter& reports) {
    auto& group = formations.at(id);
    require_members(group, units);
    const auto updated = std::max(0, add(group.remaining_q8, delta_q8));
    const bool changed = group.remaining_q8 != updated;
    group.remaining_q8 = updated;
    for (const auto member : group.members) {
        auto& unit = units.at(member);
        unit.eligible_to_heal = unit.can_heal_after_action;
        if (!ChangeUnitMovesRemaining(member, delta_q8, reports) && changed) {
            reports.Send({EventType::formation_moves, id, group.remaining_q8});
        }
    }
    UpdateAttributes(id, reports);
}

// Linux XP2 RVA 0x293cef0
void Player::SetHasMovedIntoZOC(Id id, bool moved, Reporter& reports) {
    formations.at(id).moved_into_zoc = moved;
    reports.Send({EventType::formation_zoc, id, moved});
}

// Linux XP2 RVA 0x26af6c0
void Player::RestoreUnitMovement(Id id, Reporter& reports) {
    auto& unit = units.at(id);
    const auto maximum = q8(unit.GetMaxMoves());
    if (maximum != unit.remaining_q8) {
        ChangeUnitMovesRemaining(id, subtract(maximum, unit.remaining_q8), reports);
        reports.Send({EventType::unit_restored, id, maximum});
    }
    constexpr uint32_t barbarian = 0xd959ec24;
    unit.eligible_to_heal = civilization_level != barbarian
        && (unit.activity != 0x5ff1bbdf || unit.can_heal_after_action);
}

// Linux XP2 RVA 0x26af7d0
void Player::RestoreFormationMovement(Id id, Reporter& reports) {
    auto& group = formations.at(id);
    require_members(group, units);
    for (const auto member : group.members) {
        RestoreUnitMovement(member, reports);
    }
    RestoreMovement(id, reports);
}

// Linux XP2 RVA 0x293d190
void Player::RestoreMovement(Id id, Reporter& reports) {
    auto& group = formations.at(id);
    require_members(group, units);
    const auto maximum = group.GetMaxMoves(units);
    const bool changed = group.remaining_q8 != q8(maximum);
    if ((group.remaining_q8 >> 8) != maximum) {
        group.remaining_q8 = q8(maximum);
    }
    group.SetHasMoved(units, false);
    const bool was_in_zoc = group.moved_into_zoc;
    group.moved_into_zoc = false;
    UpdateAttributes(id, reports);
    if (changed) {
        reports.Send({EventType::formation_moves, id, group.remaining_q8});
    }
    if (was_in_zoc) {
        reports.Send({EventType::formation_zoc, id, group.moved_into_zoc});
    }
}

// Linux XP2 RVA 0x2c27d40
void Player::FinishUnitMoves(Id id, Reporter& reports) {
    auto& unit = units.at(id);
    const auto formation = unit.formation;
    if (unit.remaining_q8 == 0 || !formation || !formations.contains(*formation)) {
        return;
    }
    require_members(formations.at(*formation), units);
    unit.remaining_q8 = 0;
    unit.needs_attention = false;
    reports.Send({EventType::unit_moves, id, 0});
    reports.Send({EventType::unit_exhausted, id, std::nullopt});
    UpdateAttributes(*formation, reports);
}

// Linux XP2 RVA 0x293d350
void Player::FinishFormationMoves(Id id, Reporter& reports) {
    auto& group = formations.at(id);
    require_members(group, units);
    group.remaining_q8 = 0;
    group.has_moved = true;
    for (const auto member : group.members) {
        FinishUnitMoves(member, reports);
    }
    UpdateAttributes(id, reports);
}

}  // namespace c6::movement

#if 0 // XP2 scaffold
// GameCore::AI::Planning::PlotsOnly
// XP2 pending 0x21b78b0
c6::movement::PlotsOnly::PlotsOnly() {
    throw "TODO: reconstruct 0x21b78b0";
}
// XP2 pending 0x21b78c0
c6::movement::PlotsOnly::~PlotsOnly() {
    throw "TODO: reconstruct 0x21b78c0";
}
// XP2 pending 0x213cd30
c6::movement::PlotsOnly::iterator c6::movement::PlotsOnly::begin() {
    throw "TODO: reconstruct 0x213cd30";
}
// XP2 pending 0x213cd40
c6::movement::PlotsOnly::iterator c6::movement::PlotsOnly::end() {
    throw "TODO: reconstruct 0x213cd40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Formation::Instance
// XP2 pending 0x293bdf0
c6::movement::Formation::~Formation() {
    throw "TODO: reconstruct 0x293bdf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Formation::Movement
// XP2 pending 0x2945f30
c6::movement::Movement::~Movement() {
    throw "TODO: reconstruct 0x2945f30";
}
// XP2 pending 0x26b0db0
int c6::movement::Movement::TestMoveTo(GameCore::Pathfinder::ResultNodeArray & ouputPathList, const GameCore::Formation::Instance * pkFormation, const GameCore::PlotCoord kLocation, uint uiModifiers) {
    throw "TODO: reconstruct 0x26b0db0";
}
// XP2 pending 0x2142ae0
GameCore::Formation::Movement & c6::movement::Movement::GetInstance() {
    throw "TODO: reconstruct 0x2142ae0";
}
// XP2 pending 0x2949ce0
int c6::movement::Movement::BreadthFirstPlanningPathNodeAdd<GameCore::AI::Planning::Instance>(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder) {
    throw "TODO: reconstruct 0x2949ce0";
}
// XP2 pending 0x2949f10
int c6::movement::Movement::BreadthFirstPlanningChildNodeAdd<GameCore::AI::Planning::Instance>(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder) {
    throw "TODO: reconstruct 0x2949f10";
}
// XP2 pending 0x2949050
bool c6::movement::Movement::ConsumesAllMoves(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot, const GameCore::Map::Plot::Instance * pkFinalDestPlot) {
    throw "TODO: reconstruct 0x2949050";
}
// XP2 pending 0x2949840
bool c6::movement::Movement::CostsOnlyOne(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot, const GameCore::Map::Plot::Instance * pkFinalDestPlot) {
    throw "TODO: reconstruct 0x2949840";
}
// XP2 pending 0x29498d0
void c6::movement::Movement::BreadthFirstSearch<GameCore::AI::Planning::Instance>(const GameCore::Formation::Instance * pkFormation, GameCore::AI::Planning::Instance & output, bool bResetMovement, int iNumTurns, uint uiModifiers) {
    throw "TODO: reconstruct 0x29498d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Formation::MovementPathFinder
// XP2 pending 0x294b940
c6::movement::MovementPathFinder::~MovementPathFinder() {
    throw "TODO: reconstruct 0x294b940";
}
// XP2 pending 0x294b950
c6::movement::MovementPathFinder::~MovementPathFinder() {
    throw "TODO: reconstruct 0x294b950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Pathfinder::Instance
// XP2 pending 0x2a50340
GameCore::Pathfinder::Instance::Instance() {
    throw "TODO: reconstruct 0x2a50340";
}
// XP2 pending 0x2a50500
GameCore::Pathfinder::Instance::~Instance() {
    throw "TODO: reconstruct 0x2a50500";
}
// XP2 pending 0x2a50570
GameCore::Pathfinder::Instance::~Instance() {
    throw "TODO: reconstruct 0x2a50570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Pathfinder::TwoLayer
// XP2 pending 0x2a53e80
c6::movement::TwoLayer::~TwoLayer() {
    throw "TODO: reconstruct 0x2a53e80";
}
// XP2 pending 0x2a53ec0
c6::movement::TwoLayer::~TwoLayer() {
    throw "TODO: reconstruct 0x2a53ec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Pathfinder::WorkingNode
// XP2 pending 0x2a545d0
c6::movement::PathNode::~PathNode() {
    throw "TODO: reconstruct 0x2a545d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Formations
// XP2 pending 0x2b04de0
c6::movement::Formations::~Formations() {
    throw "TODO: reconstruct 0x2b04de0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Movement::Instance
// XP2 pending 0x2beefe0
c6::movement::Step::~Step() {
    throw "TODO: reconstruct 0x2beefe0";
}
// XP2 pending 0x2becea0
c6::movement::Step::Step() {
    throw "TODO: reconstruct 0x2becea0";
}
// XP2 pending 0x2bece70
bool c6::movement::Step::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2bece70";
}
// XP2 pending 0x2bece90
bool c6::movement::Step::IsFinalKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2bece90";
}
// XP2 pending 0x2bef000
uint c6::movement::Step::GetID() const {
    throw "TODO: reconstruct 0x2bef000";
}
// XP2 pending 0x2becf10
void c6::movement::Step::Uninitialize() {
    throw "TODO: reconstruct 0x2becf10";
}
// XP2 pending 0x2beced0
void c6::movement::Step::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x2beced0";
}
// XP2 pending 0x2becee0
void c6::movement::Step::Write(Serialization::OStream & stream) {
    throw "TODO: reconstruct 0x2becee0";
}
// XP2 pending 0x2bed340
bool c6::movement::Step::IsInEnemyZOC(GameCore::PlayerTypes ePlayer, GameCore::DomainTypes eDomain, GameCore::ReligionTypes eReligion, GameCore::LayeredPlotCoord kLocation, GameCore::PlotCoord kFinalDestinationLocation, bool bWillBeStacked) {
    throw "TODO: reconstruct 0x2bed340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Players::Shared::Instance
// XP2 pending 0x26ae6b0
c6::movement::Placement::Placement() {
    throw "TODO: reconstruct 0x26ae6b0";
}
// XP2 pending 0x26ae740
const char * c6::movement::Placement::GetAgendaName(const char * szAgendaModifierID) {
    throw "TODO: reconstruct 0x26ae740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::MovementModifiers
// XP2 pending 0x2c2cac0
AutoVariableString c6::movement::MovementModifiers::toString() const {
    throw "TODO: reconstruct 0x2c2cac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Pathfinder::ResultNode
// XP2 pending 0x26b0b90
GameCore::Pathfinder::ResultNode & GameCore::Pathfinder::ResultNode::operator=(const GameCore::Pathfinder::ResultNode &) {
    throw "TODO: reconstruct 0x26b0b90";
}
// XP2 pending 0x26b17a0
GameCore::Pathfinder::ResultNode::ResultNode(GameCore::Pathfinder::ResultNode &&) {
    throw "TODO: reconstruct 0x26b17a0";
}
// XP2 pending 0x2c05060
GameCore::Pathfinder::ResultNode::ResultNode(const GameCore::Pathfinder::ResultNode &) {
    throw "TODO: reconstruct 0x2c05060";
}
// XP2 pending 0x2a539b0
AutoVariableString GameCore::Pathfinder::ResultNode::toString() const {
    throw "TODO: reconstruct 0x2a539b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold: outside stock definitions
// XP2 pending 0x2bece60
// DWARF Rules_Movement.cpp:53
GameCore::Rules::Movement::Instance & GameCore::Rules::Movement::Get() {
    throw "TODO: reconstruct 0x2bece60";
}
#endif // XP2 scaffold: outside stock definitions

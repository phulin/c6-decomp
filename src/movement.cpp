#include "c6/movement.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace c6::movement {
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
        if (unit.escort_mobility) {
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
        } else if (found->second.escort_mobility) {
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

bool Grid::IsAdjacentPlotCoord(PlotCoord first, PlotCoord second) const {
    for (int32_t direction = 0; direction < 6; ++direction) {
        if (Map::GetAdjacentPlotCoord(first, direction, width, height, wrap_x, wrap_y) == second) {
            return true;
        }
    }
    return false;
}

int32_t Plot::GetMovementCost(int32_t city_cost) const {
    if (city) {
        return city_cost;
    }
    if (!terrain_cost) {
        return std::numeric_limits<int32_t>::max();
    }
    return add(add(*terrain_cost, feature_change.value_or(0)), improvement_change.value_or(0));
}

void Values::ChangeRegularCost(int32_t delta_q8) {
    regular_q8 = add(regular_q8, delta_q8);
}

void Values::ChangeToPlotExitCost(int32_t delta_q8) {
    to_plot_exit_q8 = add(to_plot_exit_q8, delta_q8);
}

void Values::UpdateHardMinimumCost(int32_t cost_q8) {
    hard_minimum_q8 = std::max(hard_minimum_q8, cost_q8);
}

void Values::UpdateSoftMaximumCost(int32_t cost_q8) {
    soft_maximum_q8 = std::min(soft_maximum_q8, cost_q8);
}

int32_t Values::GetFinalCost() const {
    const auto cost = std::max(std::min(regular_q8, soft_maximum_q8), hard_minimum_q8);
    return cost > 0 ? cost : q8(1);
}

int32_t Values::GetToPlotExitCost() const {
    return to_plot_exit_q8;
}

bool Step::IsRiverCrossing() const {
    return !from.water && !to.water && !from.city && !to.city && river_in_direction;
}

bool Step::IsBridgeBetweenPlots() const {
    return IsRiverCrossing() && usable(from) && from.route->bridged
        && usable(to) && to.route->bridged;
}

void Step::ToPlotCity(Values& values) const {
    if (to.city) {
        values.UpdateSoftMaximumCost(q8(parameters.city_cost));
    }
}

void Step::ToPlotTerrain(Values& values) const {
    if (to.terrain_cost) {
        values.ChangeRegularCost(q8(ignore.terrain ? 1 : *to.terrain_cost));
    }
}

void Step::ToPlotFeature(Values& values) const {
    if (to.feature_change && !ignore.feature) {
        values.ChangeRegularCost(q8(*to.feature_change));
    }
}

void Step::ToPlotImprovement(Values& values) const {
    if (to.improvement_change) {
        values.ChangeRegularCost(q8(*to.improvement_change));
    }
}

void Step::AlongRoute(Values& values) const {
    if (!usable(to) || !usable(from) || (IsRiverCrossing() && !IsBridgeBetweenPlots())
        || !from.route->cost || !to.route->cost) {
        return;
    }
    const float source = *from.route->cost;
    const float destination = *to.route->cost;
    values.UpdateSoftMaximumCost(route_q8(destination > source ? destination : source));
}

void Step::CrossingRiver(Values& values) const {
    if (IsRiverCrossing() && !ignore.rivers) {
        values.ChangeRegularCost(q8(parameters.river_cost));
    }
}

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
    const auto base = q8(moves.base);
    if (base < moves.remaining_q8) {
        values.ChangeToPlotExitCost(subtract(moves.remaining_q8, base));
    }
}

void Step::Embarking(Values& values) const {
    if (can_embark && requires_embark(to) && !from.water) {
        CrossShore(values);
    }
}

void Step::Disembarking(Values& values) const {
    if (can_embark && requires_embark(from) && !to.water) {
        CrossShore(values);
    }
}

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

int32_t Step::MovementCostNoZOC() const {
    Values values;
    ApplyMovementRules(values);
    return values.GetFinalCost();
}

int32_t Step::MovementCost(bool slowed_by_zoc, uint32_t flags) const {
    Values values;
    return MovementCost(values, 0, ZoneOfControl::query, slowed_by_zoc, flags);
}

int32_t Step::MovementCost(Values& values, int32_t exit_moves_q8, ZoneOfControl selector,
                           bool slowed_by_zoc, uint32_t flags) const {
    const bool slowed = (flags & (1u << 11)) == 0 && (selector == ZoneOfControl::slowed
        || (selector == ZoneOfControl::query && slowed_by_zoc));
    const auto penalty = moves.remaining_q8 > 0 ? moves.remaining_q8 : moves.maximum_q8;
    values.UpdateHardMinimumCost(slowed ? penalty : exit_moves_q8);
    ApplyMovementRules(values);
    return values.GetFinalCost();
}

bool Unit::GetIgnoreTerrain(int32_t index) const {
    // XP2 bounds this read using the separate invalid-terrain vector.
    return index >= 0 && static_cast<std::size_t>(index) < invalid_terrain.size()
        && ignore_terrain.at(index);
}

bool Unit::GetIgnoreFeature(int32_t index) const {
    return index >= 0 && static_cast<std::size_t>(index) < ignore_feature.size()
        && ignore_feature[index];
}

int32_t Unit::GetBaseMoves(int32_t requested_domain) const {
    if (!base_moves) {
        return 0;
    }
    if ((requested_domain == 0 && can_embark)
        || (requested_domain == -1 && domain != 1 && embarked)) {
        return fight_while_embarked ? *base_moves
            : add(modifiers.embarked_base, modifiers.embarked_bonus);
    }
    return requested_domain == domain || requested_domain == -1 || domain == 4 || domain == 1
        ? *base_moves : 0;
}

int32_t Unit::GetMaxMoves() const {
    auto total = add(add(GetBaseMoves(), modifiers.extra_moves), modifiers.diplomatic_bonus);
    if (modifiers.plot_cost) {
        if (!embarked && *modifiers.plot_cost == 1) {
            total = add(total, modifiers.clear_terrain_bonus);
        }
        if (modifiers.territory == Territory::friendly) {
            total = add(total, modifiers.friendly_bonus);
        } else if (modifiers.territory == Territory::enemy) {
            total = add(total, modifiers.enemy_bonus);
        }
    }
    return total;
}

int32_t Unit::GetMovesRemaining() const {
    return remaining_q8;
}

bool Unit::CanMove() const {
    return GetMovesRemaining() > 0;
}

bool Unit::HasMoved() const {
    return GetMovesRemaining() < q8(GetMaxMoves());
}

int32_t Unit::GetMaxNumAttacks() const {
    return add(base_attacks == 0 ? 1 : base_attacks, bonus_attacks);
}

bool Unit::HasAttacked() const {
    return attacks_remaining < GetMaxNumAttacks();
}

bool Unit::MovementDisabledThisTurn() const {
    return HasAttacked() && move_after_attacking <= 0;
}

int32_t Unit::GetMovementMovesRemaining() const {
    return MovementDisabledThisTurn() ? 0 : remaining_q8;
}

int32_t Formation::GetBaseMoves(const Units& units) const {
    return formation_moves(*this, units, 9001, [](const Unit& unit) { return unit.GetBaseMoves(); });
}

int32_t Formation::GetMaxMoves(const Units& units) const {
    return formation_moves(*this, units, 9001, [](const Unit& unit) { return unit.GetMaxMoves(); });
}

int32_t Formation::GetMovesRemaining() const {
    return remaining_q8;
}

bool Formation::CanMove() const {
    return remaining_q8 > 0;
}

Ignores Formation::GetIgnores(const Units& units, int32_t terrain, int32_t feature) const {
    return {
        ignores(*this, units, [terrain](const Unit& unit) { return unit.GetIgnoreTerrain(terrain); }),
        ignores(*this, units, [feature](const Unit& unit) { return unit.GetIgnoreFeature(feature); }),
        ignores(*this, units, [](const Unit& unit) { return unit.ignore_rivers; }),
        ignores(*this, units, [](const Unit& unit) { return unit.ignore_shores; }),
    };
}

void Formation::SetHasMoved(Units& units, bool value) {
    has_moved = value;
    for (const auto id : members) {
        if (auto found = units.find(id); found != units.end()) {
            found->second.needs_attention = false;
        }
    }
}

int32_t Player::GetFormationMovesRemaining(Id id) const {
    const auto formation = units.at(id).formation;
    return formation && formations.contains(*formation)
        ? formations.at(*formation).GetMovesRemaining() : q8(-1);
}

int32_t Player::GetFormationMaxMoves(Id id) const {
    const auto formation = units.at(id).formation;
    return formation && formations.contains(*formation)
        ? formations.at(*formation).GetMaxMoves(units) : -1;
}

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
        group.embarked |= unit.embarked;
        group.can_embark |= unit.can_embark;
        group.can_attack |= unit.can_attack;
        group.ignores_zoc |= unit.ignores_zoc;
        group.includes_ranged |= unit.ranged_combat > unit.combat || unit.bombard_combat > unit.combat;
        group.has_moved |= unit.HasMoved();
        if (unit.can_capture) {
            group.can_capture |= *unit.can_capture;
        } else {
            group.can_capture = false;
        }
        if (unit.embarked) {
            group.domain = 0;
        } else if (group.domain == -1 || unit.domain < group.domain) {
            group.domain = unit.domain;
        }
    }
    const auto available = formation_moves(group, units, q8(9001),
        [](const Unit& unit) { return unit.GetMovementMovesRemaining(); });
    if (group.remaining_q8 != available) {
        group.remaining_q8 = available;
        for (const auto member : group.members) {
            reports.Send({EventType::unit_moves, member, group.remaining_q8});
        }
    }
}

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
        UpdateAttributes(*unit.formation, reports);
    }
    return true;
}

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

void Player::SetHasMovedIntoZOC(Id id, bool moved, Reporter& reports) {
    formations.at(id).moved_into_zoc = moved;
    reports.Send({EventType::formation_zoc, id, moved});
}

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

void Player::RestoreFormationMovement(Id id, Reporter& reports) {
    auto& group = formations.at(id);
    require_members(group, units);
    for (const auto member : group.members) {
        RestoreUnitMovement(member, reports);
    }
    RestoreMovement(id, reports);
}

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

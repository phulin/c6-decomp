#include "c6/great_people.hpp"

#include "c6/game_instance.hpp"
#include "c6/great_activation.hpp"
#include "c6/player_events.hpp"
#include "c6/pillage.hpp"
#include "c6/upkeep.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>

// Linux XP2 RVA 0x29ce2b0
bool c6::plot_yield::TimelineEntry::IsValid() const {
    return individual != -1 && person_class != -1 && era != -1;
}

namespace c6::great_people {
namespace {

using Wide = std::int64_t;
constexpr Int maximum = std::numeric_limits<Int>::max();

bool valid(const auto& rows, Int id) { return id >= 0 && std::size_t(id) < rows.size(); }
Int add(Int a, Int b) { return Int(Wide{a} + b); }
Int product(Int a, Int b) { return Int(Wide{a} * b); }
Q8 whole(Int n) { return product(n, 256); }
Q8 fixed(float n) { return Q8(std::floor(n * 256.0f)); }
Q8 multiply(Q8 a, Q8 b) { return Q8((Wide{a} * b) >> 8); }

Q8 city_points(const GreatPeople& game, const CityView& city, Int type) {
    Q8 total = 0;
    for (const auto& district : city.districts) {
        const auto* work = district.instance;
        if (work ? !work->IsComplete() || work->IsPillaged() : !district.complete || district.pillaged) continue;
        const auto district_type = work ? work->GetType() : district.type;
        for (const auto& row : game.district_rules) {
            if (row.source == none || row.source != district_type ||
                row.person_class == none || row.person_class != type) continue;
            total = add(total, whole(district.GetGreatPersonPointAdjuster()));
            const auto percent = add(100, district.GetGreatPersonPointMultiplier());
            total = add(total, whole(product(row.points, percent) / 100));
        }
        total = add(total, district.GetGreatPersonPointChange(type));
        for (const auto& row : game.citizen_rules) {
            if (row.source == none || row.source != district_type ||
                row.person_class == none || row.person_class != type) continue;
            if (district.plot_index == none || !city.citizens) break;
            // GetPlotWorkers dispatches to GetPlotIndexWorkers, which already
            // includes forced workers. This caller adds the forced count again.
            const auto workers = add(city.citizens->GetPlotIndexWorkers(district.plot_index),
                                     city.citizens->GetPlotForcedWorkers(district.plot_index));
            if (workers > 0) total = add(total, whole(product(workers, row.points)));
        }
    }
    if (city.buildings) {
        for (const auto& row : game.building_rules) {
            if (row.person_class != none && row.person_class == type && row.source != none &&
                city.buildings->HasBuilding(row.source) && !city.buildings->IsPillaged(row.source))
                total = add(total, whole(row.points));
        }
    }
    const auto percent = city.GetGreatPersonPointBonusPercent();
    if (percent && total) total = multiply(total, whole(add(100, percent))) / 100;
    return total;
}

GreatPeoplePoints* best_claimant(const GreatPeople& game, Int type, Int person) {
    Q8 best = whole(-1);
    GreatPeoplePoints* winner = nullptr;
    for (auto* player : game.alive) {
        if (!player || !game.CanClaimPerson(*player, person)) continue;
        const auto total = player->GetPointsTotal(type);
        if (total > best) {
            winner = player;
            best = total;
        }
    }
    return winner;
}

} // namespace

// Linux XP2 RVA 0x291f370
Q8 District::GetGreatPersonPointChange(Int type) const {
    const auto& points = instance ? instance->person_points_q8 : changes;
    return valid(points, type) ? points[type] : 0;
}

// Linux XP2 RVA 0x291f320
void District::ChangeGreatPersonPointChange(Int type, Q8 delta) {
    auto& points = instance ? instance->person_points_q8 : changes;
    if (valid(points, type)) points[type] = add(points[type], delta);
}

// Linux XP2 RVA 0x2b14620
Int District::GetGreatPersonPointMultiplier() const {
    return instance ? instance->person_multiplier : multiplier;
}

// Linux XP2 RVA 0x2428860
void District::ChangeGreatPersonPointMultiplier(Q8 delta) {
    auto& value = instance ? instance->person_multiplier : multiplier;
    value = add(value, delta >> 8);
}

// Linux XP2 RVA 0x2b14610
Int District::GetGreatPersonPointAdjuster() const {
    return instance ? instance->person_adjuster : adjuster;
}

// Linux XP2 RVA 0x24288a0
void District::ChangeGreatPersonPointAdjuster(Q8 delta) {
    auto& value = instance ? instance->person_adjuster : adjuster;
    value = add(value, delta >> 8);
}

// Linux XP2 RVA 0x2b146b0
Int CityView::GetGreatPersonPointBonusPercent() const {
    return record ? record->great_person_bonus_percent : bonus_percent;
}

// Linux XP2 RVA 0x2428560
void CityView::ChangeGreatPersonPointBonusPercent(Int delta) {
    auto& value = record ? record->great_person_bonus_percent : bonus_percent;
    value = add(value, delta);
}

// Linux XP2 RVA 0x2897f00
Q8 CityView::GetCityHappinessGreatPersonModifier(Happiness state, Int type) const {
    Q8 total = 0;
    if (record && record->yields) {
        for (const auto& row : record->yields->happiness_modifiers)
            if (row.happiness == state && row.person_class == type)
                total = add(total, whole(row.points));
        return total;
    }
    for (const auto& row : happiness_bonuses)
        if (row.happiness == state && row.person_class == type)
            total = add(total, whole(row.amount));
    return total;
}

// The host binds the definition collection. Archive synchronisation is external.
// Linux XP2 RVA 0x2b11300
GreatPeoplePoints::GreatPeoplePoints(GreatPeople& game) : game(game), player(nullptr) {}

// A null owner supports isolated queries before the component is attached.
GreatPeoplePoints::GreatPeoplePoints(GreatPeople& game, Player* owner) : GreatPeoplePoints(game) {
    if (owner) Initialize(*owner);
    else Reset();
}

// Linux XP2 RVA 0x2b11290
void GreatPeoplePoints::Initialize(Player& owner) {
    player = &owner;
    archive_id = NotificationTarget{std::int16_t(GetPlayer()->id), 0x1c, 0}.GetBits();
    Reset();
}

// Linux XP2 RVA 0x2b11850
void GreatPeoplePoints::Reset() {
    free_points = refund_percent = 0;
    no_faith = no_gold = false;
    totals.assign(game.classes.size(), 0);
    earned.assign(game.classes.size(), 0);
    bonus.assign(game.classes.size(), 0);
    bonus_percent.assign(game.classes.size(), 0);
    patronage_discounts.assign(game.yield_count, 0);
    yield_modifiers.assign(game.yield_count, 0);
    if (player && player->plot_player) player->plot_player->resource_modifiers.clear();
    earned_boosts.clear();
    blocked_classes.clear();
}

// Linux XP2 RVA 0x2b11a80
void GreatPeoplePoints::Uninitialize() {
    totals.clear();
    earned.clear();
    bonus.clear();
    bonus_percent.clear();
    patronage_discounts.clear();
    yield_modifiers.clear();
    if (player && player->plot_player) player->plot_player->resource_modifiers.clear();
    // Parent, scalars, earned boosts and exclusions survive until Reset.
    archive_id = UINT32_MAX;
}

// Linux XP2 RVA 0x2b145d0
Player& GreatPeoplePoints::EditPlayer() {
    return *player;
}

// Linux XP2 RVA 0x2b131b0
void GreatPeoplePoints::OnProjectAdvanced(Int project, std::uint32_t id, const initialization::Player& listener) {
    if (!valid(game.projects, project) || !game.projects[project].present) return;
    const auto required = game.projects[project].prerequisite_district;
    const found_city::Record* city = nullptr;
    if (const auto* roster = listener.GetCities()) {
        const auto& cities = roster->GetList();
        if (const auto it = cities.find(id); it != cities.end()) city = &it->second;
    } else {
        for (const auto& view : GetPlayer()->cities)
            if (view.record && view.record->GetID() == id) {
                city = view.record;
                break;
            }
    }
    Int percent = 100;
    if (city && required != none && city->GetDistricts().production) {
        const auto& districts = *city->GetDistricts().production;
        const auto* district = districts.GetDistrict(required, true);
        const auto* plot = district ? district->GetPlot(districts.world.map) : nullptr;
        if (plot && !district->IsPillaged() && district->IsComplete()) {
            const auto count = city->GetBuildings().GetNumBuildingsAtLocation(plot->index);
            const auto& properties = listener.GetDynamicProperties();
            if (const auto it = properties.find(0x27be6039); it != properties.end())
                percent = add(percent, product(count, it->second.AsInt()));
        }
    }
    for (const auto& row : game.project_rules) {
        const auto type = row.person_class;
        if (row.project != project || !valid(game.classes, type)) continue;
        const auto base = IsGreatPersonClassNoPoints(type) ? 0 : row.points;
        auto amount = product(base, percent) / 100;
        if (row.model == 1) {
            const auto* active = listener.active_upkeep();
            if (!active) throw std::logic_error("missing project research progress");
            const auto tech = active->techs.GetPercentCompleteAllTechs(active->tech_rules);
            const auto civic = active->culture.GetPercentCompleteAllCivics(active->civic_rules);
            const auto progress = tech > civic ? active->techs.GetPercentCompleteAllTechs(active->tech_rules)
                                               : active->culture.GetPercentCompleteAllCivics(active->civic_rules);
            amount = ProductionCosts{}.ComputeCostEscalation(row.model, amount, row.parameter, progress);
        }
        auto& income = earned.at(type);
        income = add(income, whole(amount));
        ChangePointsTotal(type, whole(amount));
    }
}

// Linux XP2 RVA 0x2b134e0
void GreatPeoplePoints::OnGreatPersonCreated(const initialization::StartingUnit& unit, Int, Int, Int,
                                             PlayerUpkeep& active, Random& gameplay) {
    for (const auto& row : GetGreatPersonEarnedBoosts(GreatActivation::GetClass(unit))) {
        const bool foreign = unit.GetOwner() != GetPlayer()->id;
        if (row.other_players != foreign) continue;
        if (row.tech_boost)
            active.techs.GrantRandomBoostGoodyHut(active.tech_rules, 1, gameplay, 2, active.research_effects);
        else
            active.culture.GrantRandomBoostGoodyHut(active.civic_rules, 1, gameplay, 2);
    }
}

// Linux XP2 RVA 0x2b13610
std::vector<GreatPersonEarnedBoost> GreatPeoplePoints::GetGreatPersonEarnedBoosts(Int type) const {
    std::vector<GreatPersonEarnedBoost> result;
    for (const auto& row : earned_boosts)
        if (row.person_class == type) result.push_back(row);
    return result;
}

// Linux XP2 RVA 0x2b13690
void GreatPeoplePoints::AddGreatPersonEarnedBoost(Int type, bool tech_boost, bool other_players) {
    earned_boosts.push_back({type, tech_boost, other_players});
}

// Linux XP2 RVA 0x2b13920
bool GreatPersonEarnedBoost::operator==(const GreatPersonEarnedBoost& row) const {
    return person_class == row.person_class && tech_boost == row.tech_boost &&
           other_players == row.other_players;
}

// Linux XP2 RVA 0x2b136c0
void GreatPeoplePoints::RemoveGreatPersonEarnedBoost(Int type, bool tech_boost, bool other_players) {
    std::erase(earned_boosts, GreatPersonEarnedBoost{type, tech_boost, other_players});
}

// Linux XP2 RVA 0x2b13940
Player* GreatPeoplePoints::GetPlayer() const {
    return player;
}

// Linux XP2 RVA 0x2b11c10
bool GreatPeoplePoints::CanEarnPoints() const {
    return player && player->alive && player->can_earn_great_people.value_or(false);
}

// Linux XP2 RVA 0x2b12a00
bool GreatPeoplePoints::IsGreatPersonClassNoPoints(Int type) const {
    return std::ranges::find(blocked_classes, type) != blocked_classes.end();
}

// Linux XP2 RVA 0x2b137e0
void GreatPeoplePoints::SetGreatPersonClassNoPoints(Int type, bool blocked) {
    if (type == none) return;
    if (blocked) blocked_classes.push_back(type);
    else if (auto it = std::ranges::find(blocked_classes, type); it != blocked_classes.end())
        blocked_classes.erase(it);
}

// Linux XP2 RVA 0x29d3be0
Int GreatPeoplePoints::GetFreeGreatPersonPoints() const {
    return free_points;
}

// Linux XP2 RVA 0x2b127d0
void GreatPeoplePoints::ChangeFreeGreatPersonPoints(Int delta) {
    free_points = add(free_points, delta);
    if (game.report_points) game.report_points(player->id);
}

// Linux XP2 RVA 0x2b12830
Int GreatPeoplePoints::GetPointsRefundPercent() const {
    return refund_percent;
}

// Linux XP2 RVA 0x2b12840
void GreatPeoplePoints::ChangePointsRefundPercent(Int delta) {
    refund_percent = std::clamp(add(refund_percent, delta), 0, 100);
}

// Linux XP2 RVA 0x2b128b0
Int GreatPeoplePoints::GetPatronageDiscountPercent(Int yield) const {
    return valid(patronage_discounts, yield) ? patronage_discounts[yield] : 0;
}

// Linux XP2 RVA 0x2b128f0
void GreatPeoplePoints::ChangePatronageDiscountPercent(Int yield, Int delta) {
    if (valid(patronage_discounts, yield))
        patronage_discounts[yield] = std::clamp(add(patronage_discounts[yield], delta), 0, 100);
}

// Linux XP2 RVA 0x2b12990
bool GreatPeoplePoints::IsNoPatronageWith(Int yield) const {
    if (!game.grants) throw std::logic_error("missing patronage yield types");
    const auto& types = game.grants->defs.types;
    if (yield == types.gold) return no_gold;
    return yield == types.faith && no_faith;
}

// Linux XP2 RVA 0x2b129c0
void GreatPeoplePoints::SetNoPatronageWith(Int yield, bool blocked) {
    if (!game.grants) throw std::logic_error("missing patronage yield types");
    const auto& types = game.grants->defs.types;
    if (yield == types.gold) no_gold = blocked;
    else if (yield == types.faith) no_faith = blocked;
}

// Linux XP2 RVA 0x2b123f0
Q8 GreatPeoplePoints::GetPointsTotal(Int type) const {
    return valid(totals, type) ? add(totals[type], whole(free_points)) : 0;
}

// Linux XP2 RVA 0x2b12460
void GreatPeoplePoints::SetPointsTotal(Int type, Q8 amount) {
    if (!valid(totals, type)) return;
    amount = std::max(0, amount);
    const auto old = totals[type];
    if ((!CanEarnPoints() && amount > old) || amount == old) return;
    totals[type] = amount;
    const auto delta = amount - old;
    if (game.points_changed) game.points_changed(player->id, type, amount, delta);
    if (game.parent) game.parent->GetSignals().great_person_points.Emit(this, type, amount, delta);
    else if (game.has_game) game.OnGreatPersonPointsChanged(this, type, amount, delta);
    if (game.report_points) game.report_points(player->id);
}

// Linux XP2 RVA 0x2b12350
void GreatPeoplePoints::ChangePointsTotal(Int type, Q8 delta) {
    if (!valid(totals, type) || (!CanEarnPoints() && delta > 0)) return;
    SetPointsTotal(type, add(totals[type], delta));
}

// Linux XP2 RVA 0x20a10a0
Q8 GreatPeoplePoints::GetPointsEarnedThisTurn(Int type) const {
    return earned.at(type);
}

// Linux XP2 RVA 0x2b125d0
Q8 GreatPeoplePoints::GetBonusPointsPerTurn(Int type) const {
    return valid(bonus, type) ? bonus[type] : 0;
}

// Linux XP2 RVA 0x2b12620
void GreatPeoplePoints::SetBonusPointsPerTurn(Int type, Q8 amount) {
    if (valid(bonus, type)) bonus[type] = (amount >> 8) < 0 ? 0 : amount;
}

// Linux XP2 RVA 0x2b12680
void GreatPeoplePoints::ChangeBonusPointsPerTurn(Int type, Q8 delta) {
    if (valid(bonus, type)) SetBonusPointsPerTurn(type, add(bonus[type], delta));
}

// Linux XP2 RVA 0x2b126f0
Int GreatPeoplePoints::GetBonusPointsPerTurnPercent(Int type) const {
    return valid(bonus, type) ? add(bonus_percent[type], player->government_percent) : 0;
}

// Linux XP2 RVA 0x2b12750
void GreatPeoplePoints::ChangeBonusPointsPerTurnPercent(Int type, Int delta) {
    if (valid(bonus, type)) bonus_percent[type] = std::max(0, add(bonus_percent[type], delta));
}

Q8 GreatPeoplePoints::apply_bonuses(Int type, Q8 total) const {
    total = add(total, whole(GetBonusPointsPerTurn(type) >> 8));
    const auto percent = GetBonusPointsPerTurnPercent(type);
    if (percent > 0) total = add(total, multiply(total, whole(percent) / 100));
    return total;
}

// Linux XP2 RVA 0x2b11cb0
Q8 GreatPeoplePoints::CalculatePointsPerTurn(Int type) {
    if (!CanEarnPoints() || IsGreatPersonClassNoPoints(type)) return 0;
    Q8 total = 0;
    for (const auto& city : player->cities) {
        const auto amount = city_points(game, city, type);
        total = add(total, amount);
        if (city.pseudo_yields) city.pseudo_yields->at(game.classes.at(type).pseudo_yield) = amount;
    }
    for (const auto& city : player->cities)
        total = add(total, city.GetCityHappinessGreatPersonModifier(city.happiness, type));
    return apply_bonuses(type, total);
}

// Linux XP2 RVA 0x2b12a50
Q8 GreatPeoplePoints::GetCachedPointsPerTurn(Int type) const {
    if (!CanEarnPoints()) return 0;
    Q8 total = 0;
    for (const auto& city : player->cities) {
        if (city.pseudo_yields)
            total = add(total, city.pseudo_yields->at(game.classes.at(type).pseudo_yield));
        total = add(total, city.GetCityHappinessGreatPersonModifier(city.happiness, type));
    }
    return apply_bonuses(type, total);
}

// Linux XP2 RVA 0x2b11b20
void GreatPeoplePoints::DoTurn() {
    if (!CanEarnPoints()) return;
    for (Int type = 0; valid(game.classes, type); ++type) {
        const auto points = CalculatePointsPerTurn(type);
        earned.at(type) = points;
        if (points != 0) ChangePointsTotal(type, points);
    }
}

// Linux XP2 RVA 0x2b12c20
Q8 GreatPeoplePoints::GetFaithFromUnusedGreatPeoplePoints() const {
    Q8 total = 0;
    for (Int type = 0; valid(game.classes, type); ++type)
        if (!game.CanEverEarnClass(*this, type, false))
            total = add(total, GetPointsEarnedThisTurn(type));
    return total > 0 ? multiply(fixed(game.faith_per_unused_point), total) : 0;
}

// Linux XP2 RVA 0x2b12e50
Q8 GreatPeoplePoints::GetYieldModifierPerEarnedGreatPerson(Int yield) const {
    return valid(yield_modifiers, yield) ? yield_modifiers[yield] : 0;
}

// Linux XP2 RVA 0x2b12ea0
void GreatPeoplePoints::SetYieldModifierPerEarnedGreatPerson(Int yield, Q8 amount) {
    if (valid(yield_modifiers, yield)) yield_modifiers[yield] = amount;
}

// Linux XP2 RVA 0x24220a0
void GreatPeoplePoints::ChangeYieldModifierPerEarnedGreatPerson(Int yield, Q8 delta) {
    SetYieldModifierPerEarnedGreatPerson(yield, add(GetYieldModifierPerEarnedGreatPerson(yield), delta));
}

// Linux XP2 RVA 0x2b12d50
Q8 GreatPeoplePoints::GetYieldModifierFromEarnedGreatPeople(Int yield) const {
    Q8 total = 0;
    if (game.has_game) {
        const auto per_person = GetYieldModifierPerEarnedGreatPerson(yield);
        if (per_person > 0)
            total = multiply(per_person, whole(game.past.CountPeopleReceivedByPlayer(none, player->id)));
    }
    return std::min(total, whole(game.yield_modifier_cap));
}

// Linux XP2 RVA 0x26adcb0
Int GreatPeople::GetLastEra() const {
    Int last = none, highest = std::numeric_limits<Int>::min();
    for (Int id = 0; valid(eras, id); ++id) {
        if (eras[id].chronology > highest) {
            highest = eras[id].chronology;
            last = id;
        }
    }
    return last;
}

// Linux XP2 RVA 0x26add40
Int GreatPeople::GetNextEra(Int era) const {
    if (!valid(eras, era)) return era;
    Int next = era, lowest = maximum;
    for (Int id = 0; valid(eras, id); ++id) {
        if (eras[id].chronology > eras[era].chronology && eras[id].chronology < lowest) {
            lowest = eras[id].chronology;
            next = id;
        }
    }
    return next;
}

// Linux XP2 RVA 0x2be38b0
Int GreatPeople::AdjustForGameSpeed(Int cost) const {
    return economic.AdjustForGameSpeed(whole(cost)) >> 8;
}

// Linux XP2 RVA 0x29d2bb0
Int GreatPeople::CalculatePersonCost(Int, Int era) const {
    Int cost = valid(eras, era) ? eras[era].base_cost : maximum;
    if (has_game && valid(eras, start_era) && current_era != era && current_era != start_era &&
        current_era != none && GetMaxEra(eras, era, current_era) == era) {
        std::uint32_t steps = 0;
        auto cursor = current_era;
        while (cursor != GetLastEra() && steps <= eras.size()) {
            ++steps;
            cursor = GetNextEra(cursor);
            if (cursor == era) break;
        }
        // Each step uses the same rate based on the full era distance.
        const auto percent = 30u * steps;
        while (steps) {
            cost = add(cost, Int((percent * std::uint32_t(cost)) / 100u));
            --steps;
        }
    }
    cost = AdjustForGameSpeed(cost);
    if (purchase_divisor <= 0) throw std::invalid_argument("invalid purchase divisor");
    return cost - cost % purchase_divisor;
}

// Linux XP2 RVA 0x29d2d30
Int GreatPeople::CalculateNewPersonEra() const {
    return has_game ? current_era : none;
}

// Linux XP2 RVA 0x29d2500
bool GreatPeople::IsPersonAnywhereInTimeline(Int person) const {
    return std::ranges::find(past.timeline, person, &Entry::individual) != past.timeline.end()
        || GetAvailablePerson(person);
}

// Linux XP2 RVA 0x29d0db0
Int GreatPeople::CountPeopleReceivedByPlayerInEra(Int era, Int player) const {
    Int count = 0;
    for (const auto& row : past.timeline)
        if ((era == none || row.era == era) && row.player == player) count = add(count, 1);
    return count;
}

// Linux XP2 RVA 0x29d24b0
Int GreatPeople::GetPersonBeenRecruitedBy(Int person) const {
    for (const auto& row : past.timeline)
        if (row.individual == person) return row.player;
    return none;
}

// Linux XP2 RVA 0x29d2580
bool GreatPeople::IsPersonClaimedAnywhereInTimeline(Int person, Int player) const {
    const auto matches = [&](const Entry& row) {
        return row.individual == person && row.player == player;
    };
    return std::ranges::any_of(past.timeline, matches) || std::ranges::any_of(present, matches);
}

// Linux XP2 RVA 0x29d2620
Int GreatPeople::CountPeopleAnywhereInTimeline(Int type) const {
    const auto matches = [&](const Entry& row) {
        return row.IsValid() && (type == none || row.person_class == type);
    };
    return Int(std::ranges::count_if(past.timeline, matches) + std::ranges::count_if(present, matches));
}

// Linux XP2 RVA 0x29d26f0
Int GreatPeople::GetMaximumPeopleAllowedInTimeline(Int type, bool ignore_map) const {
    Int limit = maximum;
    if (!ignore_map) {
        if (!has_map_definition) return 0;
        for (const auto& row : map_limits)
            if (row.max_world_instances && row.person_class != none && row.person_class == type)
                limit = std::min(limit, *row.max_world_instances);
    }
    if (!has_game || !valid(classes, type) || !classes[type].has_unit) return 0;
    if (!classes[type].found_religion) return limit;
    Int first = 0, other = 0;
    for (auto belief : belief_classes) {
        if (belief == 1) ++first;
        else if (belief != none) ++other;
    }
    return std::min({limit, first, other});
}

// Linux XP2 RVA 0x29d28d0
void GreatPeople::FindNewPeopleCandidates(Int type, Int era, bool ignore_map, Int player,
                                           std::vector<Int>& candidates) const {
    candidates.clear();
    if (type == none || era == none ||
        CountPeopleAnywhereInTimeline(type) >= GetMaximumPeopleAllowedInTimeline(type, ignore_map)) return;
    for (Int person = 0; valid(individuals, person); ++person) {
        const auto& row = individuals[person];
        if (row.person_class != type || row.era != era) continue;
        if (classes[type].generate_duplicates) {
            if (player == none || IsPersonClaimedAnywhereInTimeline(person, player)) continue;
        } else if (IsPersonAnywhereInTimeline(person)) continue;
        candidates.push_back(person);
    }
}

// Linux XP2 RVA 0x29d4220
Int ChooseAtRandom(std::span<const Int> candidates, Random& gameplay) {
    if (candidates.empty()) throw std::invalid_argument("empty Great Person candidate list");
    return candidates[gameplay.Get(std::uint16_t(candidates.size()))];
}

// Linux XP2 RVA 0x29ce270
Entry NewTimelineEntry() { return {}; }

// Linux XP2 RVA 0x29ce290
Entry NewTimelineEntry(Int person, Int type, Int era, Int cost) {
    return {type, none, person, era, cost};
}

// Linux XP2 RVA 0x29ce430
Rejection::Rejection() : individual(none), player(none) {}

// Linux XP2 RVA 0x29ce440
Rejection::Rejection(Int person, Int owner) : individual(person), player(owner) {}

// Linux XP2 RVA 0x29d2a30
Entry GreatPeople::RollNewPerson(Int type, Int era, bool ignore_map, Int player) {
    std::vector<Int> candidates;
    Int last = none;
    while (era != last && era != none && candidates.empty()) {
        FindNewPeopleCandidates(type, era, ignore_map, player, candidates);
        last = era;
        era = GetNextEra(era);
    }
    if (candidates.empty()) return NewTimelineEntry();
    if (!gameplay) throw std::logic_error("missing Great People gameplay RNG");
    auto& stream = parent && &parent->gameplay == gameplay ? initialization::EditGameplay(*parent) : *gameplay;
    const auto person = ChooseAtRandom(candidates, stream);
    const auto actual = GetClassOfIndividual(person);
    if (actual == none) return NewTimelineEntry();
    const auto selected_era = individuals[person].era;
    return NewTimelineEntry(person, actual, selected_era, CalculatePersonCost(actual, selected_era));
}

void Listeners::Clear() {
    for (auto* handle : {&points, &game_era, &player_era})
        if (*handle) std::exchange(*handle, {})();
}

Listeners::~Listeners() { Clear(); }

// Linux XP2 RVA 0x29d2d50
void GreatPeople::Reset() {
    timeline_initialized = false;
    past.timeline.clear();
    present.assign(classes.size(), NewTimelineEntry());
    for (Int type = 0; valid(present, type); ++type) present[type].person_class = type;
    rejections.clear();
    guarantees.clear();
}

// Linux XP2 RVA 0x29d2fc0
void GreatPeople::OnGameEraChanged(Int, Int next) {
    if (next != none) CheckGuarantees(next, none);
}

// Linux XP2 RVA 0x29d2fe0
void GreatPeople::OnPlayerEraChanged(Int player, Int, Int next) {
    if (player != none && next != none) CheckGuarantees(next, player);
}

// Linux XP2 RVA 0x29ce8e0
void GreatPeople::SubscribeToSignals(bool has_game_eras) {
    listeners.Clear();
    if (!parent) return;
    auto& events = parent->GetSignals();
    listeners.points = events.great_person_points.Subscribe(
        [this](GreatPeoplePoints* owner, Int type, Q8 total, Q8 delta) {
            OnGreatPersonPointsChanged(owner, type, total, delta);
        });
    if (has_game_eras) {
        listeners.game_era = events.game_era_changed.Subscribe(
            [this](Int previous, Int next) { OnGameEraChanged(previous, next); });
    } else {
        listeners.player_era = events.player_era_changed.Subscribe(
            [this](Int owner, Int previous, Int next) { OnPlayerEraChanged(owner, previous, next); });
    }
}

// Linux XP2 RVA 0x29ceb50
void GreatPeople::UnsubscribeFromSignals() { listeners.Clear(); }

// Linux XP2 RVA 0x29ce8c0
void GreatPeople::Initialize(initialization::Initializer* game, bool has_game_eras) {
    parent = game;
    has_game = game != nullptr;
    gameplay = game ? &game->gameplay : nullptr;
    Reset();
    SubscribeToSignals(has_game_eras);
    if (initialize_logging) initialize_logging();
}

// Linux XP2 RVA 0x29ceb30
void GreatPeople::Uninitialize() {
    Reset();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x29cf4e0
void GreatPeople::InitializeTimeline(bool already_initialized) {
    if (already_initialized || !valid(eras, start_era)) return;
    for (Int type = 0; valid(classes, type); ++type) {
        if (!classes[type].available_in_timeline) continue;
        const auto person = RollNewPerson(type, start_era, false, none);
        if (person.IsValid()) present.at(type) = person;
    }
    if (report_timeline) report_timeline();
}

// Linux XP2 RVA 0x29d3580
bool Rejection::MatchesIndividual(Int person) const { return individual == person; }

// Linux XP2 RVA 0x29d00f0
bool GreatPeople::RemoveAndReplacePerson(Entry& entry) {
    if (!entry.IsValid()) return false;
    const auto old = entry;
    past.timeline.push_back(old);
    auto& slot = present.at(old.person_class);
    slot = Entry{old.person_class};
    const auto era = GetMaxEra(eras, CalculateNewPersonEra(), old.era);
    const auto replacement = RollNewPerson(old.person_class, era, false, none);
    if (replacement.IsValid()) slot = replacement;
    // The native code discards remove_if's new end. The compacted tail
    // remains part of the rejection vector.
    auto out = rejections.begin();
    for (const auto& rejection : rejections)
        if (!rejection.MatchesIndividual(old.individual)) *out++ = rejection;
    return true;
}

// Linux XP2 RVA 0x29ceba0
const Entry* GreatPeople::GetAvailablePersonForClass(Int type) const {
    return valid(present, type) ? &present[type] : nullptr;
}

// Linux XP2 RVA 0x29d0530
Entry* GreatPeople::EditAvailablePersonForClass(Int type) {
    return valid(present, type) ? &present[type] : nullptr;
}

// Linux XP2 RVA 0x29ced60
const Entry* GreatPeople::GetAvailablePerson(Int person) const {
    for (const auto& row : present) if (row.individual == person) return &row;
    return nullptr;
}

// Linux XP2 RVA 0x29cf9a0
Entry* GreatPeople::EditAvailablePerson(Int person) {
    for (auto& row : present) if (row.individual == person) return &row;
    return nullptr;
}

// Linux XP2 RVA 0x29ceb80
bool GreatPeople::IsClassAvailable(Int type) const {
    const auto* row = GetAvailablePersonForClass(type);
    return row && row->IsValid();
}

// Linux XP2 RVA 0x29cebe0
Int GreatPeople::GetAvailablePersonByClass(Int type) const {
    const auto* row = GetAvailablePersonForClass(type);
    return row && row->IsValid() ? row->individual : none;
}

// Linux XP2 RVA 0x29cec10
Int GreatPeople::GetAvailablePersonEraByClass(Int type) const {
    const auto* row = GetAvailablePersonForClass(type);
    return row && row->IsValid() ? row->era : none;
}

// Linux XP2 RVA 0x29cecb0
Int GreatPeople::GetNumActiveClaims(Int player) const {
    return Int(std::ranges::count(present, player, &Entry::player));
}

// Linux XP2 RVA 0x242f9e0
const Individual* GreatPeople::IndividualAt(std::uint32_t key) const {
    return key < individuals.size() ? &individuals[key] : nullptr;
}

// Linux XP2 RVA 0x2869e40
const Individual* GreatPeople::FindIndividual(std::uint32_t key) const {
    if (const auto* row = IndividualAt(key)) return row;
    // The loaded collection is in insertion order. Equal hashes were
    // inserted at lower_bound in the separate hash index.
    const auto it = std::find_if(individuals.rbegin(), individuals.rend(),
        [key](const Individual& row) { return row.hash == key; });
    return it == individuals.rend() ? nullptr : &*it;
}

// Linux XP2 RVA 0x29581b0
Int GreatPeople::GetIndividualTypeIndex(std::uint32_t key) const {
    if (key < individuals.size()) return Int(key);
    if (!IsHash(key)) return none;
    const auto* row = FindIndividual(key);
    return row ? Int(row - individuals.data()) : none;
}

// Linux XP2 RVA 0x2952a30
Int GreatPeople::GetIndividualIndex(std::uint32_t key) const {
    return GetIndividualTypeIndex(key);
}

// Linux XP2 RVA 0x29cf040
Int GreatPeople::GetClassOfIndividual(Int person) const {
    return valid(individuals, person) ? individuals[person].person_class : none;
}

// Linux XP2 RVA 0x29d05c0
bool GreatPeople::CanEverEarnClass(const GreatPeoplePoints& points, Int type, bool spawn) const {
    if (!IsClassAvailable(type) || !valid(classes, type)) return false;
    bool eligible = points.CanEarnPoints();
    const auto* player = points.GetPlayer();
    if (!player) return false;
    const auto& rule = classes[type];
    if (player->leader_traits && player->civilization_traits) {
        for (auto trait : rule.exclusions) {
            if (trait == none) continue;
            if (std::ranges::find(*player->civilization_traits, trait) != player->civilization_traits->end()
                || std::ranges::find(*player->leader_traits, trait) != player->leader_traits->end())
                eligible = false;
        }
    }
    if (rule.max_player_instances &&
        past.CountPeopleReceivedByPlayer(type, player->id) >= *rule.max_player_instances) eligible = false;
    if (spawn) {
        if (grants) eligible &= GetBestSpawnLocation(type, player->id).IsValid();
        else if (!player->has_spawn_location || !player->has_spawn_location(type)) eligible = false;
    }
    return eligible;
}

// Linux XP2 RVA 0x29cee80
bool GreatPeople::CanEverEarnIndividual(const GreatPeoplePoints& points, Int person) const {
    const auto* row = GetAvailablePerson(person);
    if (!row || !row->IsValid()) return false;
    const auto type = GetClassOfIndividual(person);
    if (type == none || !CanEverEarnClass(points, type, true)) return false;
    const auto id = points.GetPlayer()->id;
    if (row->player != none && row->player != id) return false;
    for (const auto& rejection : rejections)
        if (rejection.player == id && rejection.individual == person) return false;
    return true;
}

// Linux XP2 RVA 0x29cee30
Int GreatPeople::GetRecruitCost(const GreatPeoplePoints& points, Int person) const {
    if (!CanEverEarnIndividual(points, person)) return maximum;
    const auto* row = GetAvailablePerson(person);
    return row && row->IsValid() ? row->cost : maximum;
}

// Linux XP2 RVA 0x29cf080
Int GreatPeople::GetRejectCost(const GreatPeoplePoints& points, Int person) const {
    if (!CanEverEarnIndividual(points, person)) return maximum;
    const auto* row = GetAvailablePerson(person);
    return row && row->IsValid() ? row->cost / 5 : maximum;
}

// Linux XP2 RVA 0x29cedb0
bool GreatPeople::CanRecruitPerson(const GreatPeoplePoints& points, Int person) const {
    if (!CanEverEarnIndividual(points, person)) return false;
    const auto balance = points.GetPointsTotal(GetClassOfIndividual(person)) >> 8;
    return balance >= GetRecruitCost(points, person);
}

// Linux XP2 RVA 0x29ced00
bool GreatPeople::CanClaimPerson(const GreatPeoplePoints& points, Int person) const {
    const auto* row = GetAvailablePerson(person);
    return row && row->IsValid() && CanRecruitPerson(points, person) && row->player == none;
}

// Linux XP2 RVA 0x29cf0e0
bool GreatPeople::CanRejectPerson(const GreatPeoplePoints& points, Int person) const {
    const auto* row = GetAvailablePerson(person);
    if (!row || !row->IsValid() || row->player != points.GetPlayer()->id) return false;
    const auto balance = points.GetPointsTotal(GetClassOfIndividual(person)) >> 8;
    return balance >= GetRejectCost(points, person) && GetRecruitCost(points, person) > 0;
}

// Linux XP2 RVA 0x29d2e60
void GreatPeople::OnGreatPersonPointsChanged(GreatPeoplePoints* points, Int type, Q8, Q8) {
    if (!points || !points->CanEarnPoints()) return;
    auto* row = EditAvailablePersonForClass(type);
    if (!row || !row->IsValid()) return;
    const auto* winner = best_claimant(*this, type, row->individual);
    if (winner && winner->GetPlayer()->id == points->GetPlayer()->id)
        ClaimPerson(*points, row->individual);
}

// Linux XP2 RVA 0x29cf8f0
void GreatPeople::ClaimPerson(GreatPeoplePoints& points, Int person) {
    if (!CanClaimPerson(points, person)) return;
    auto* row = EditAvailablePerson(person);
    if (!row || !row->IsValid()) return;
    row->player = points.GetPlayer()->id;
    if (notify_claim) notify_claim(row->player);
    if (!points.GetPlayer()->human) RecruitPerson(points, person);
    if (report_timeline) report_timeline();
}

// Linux XP2 RVA 0x29cf9f0
void GreatPeople::RecruitPerson(GreatPeoplePoints& points, Int person) {
    person = GetIndividualIndex(person);
    if (person == none || !CanRecruitPerson(points, person)) return;
    const auto type = GetClassOfIndividual(person);
    auto* row = EditAvailablePerson(person);
    if (!row || !row->IsValid()) return;
    const auto cost = GetRecruitCost(points, person);
    if (!grants && !grant_person) throw std::logic_error("missing Great Person grant");
    const auto player = points.GetPlayer()->id;
    if (!(grants ? GrantPerson(*row, player) : grant_person(*row, player))) return;
    Q8 delta = whole(Int(-Wide{cost}));
    const auto refund = points.GetPointsRefundPercent();
    if (refund > 0) delta = add(delta, fixed(float(product(refund, cost)) / 100.0f));
    points.ChangePointsTotal(type, delta);
}

// Linux XP2 RVA 0x29cf190
Int GreatPeople::GetPatronizeCost(const GreatPeoplePoints& points, Int person, Int yield) const {
    if (!grants) throw std::logic_error("missing patronage yield types");
    const auto& types = grants->defs.types;
    const bool gold = yield == types.gold;
    if ((!gold && yield != types.faith) || !CanEverEarnIndividual(points, person)) return maximum;
    const auto balance = points.GetPointsTotal(GetClassOfIndividual(person)) >> 8;
    const auto missing = add(GetRecruitCost(points, person), -balance);
    Int cost = gold ? 200 : 150;
    if (missing > 0) cost = add(cost, product(missing, gold ? 15 : 10));
    const auto discount = points.GetPatronageDiscountPercent(yield);
    if (discount > 0) cost = add(cost, -(multiply(whole(cost), whole(discount) / 100) >> 8));
    return std::max(1, cost);
}

// Linux XP2 RVA 0x29cf310
bool GreatPeople::CanPatronizePerson(const GreatPeoplePoints& points, Int person, Int yield) const {
    if (!CanEverEarnIndividual(points, person)) return false;
    const auto* row = GetAvailablePerson(person);
    const auto player = points.GetPlayer()->id;
    if (!row || !row->IsValid() || row->player == player) return false;
    if (!grants) throw std::logic_error("missing patronage balances");
    const auto& types = grants->defs.types;
    const auto& units = grants->units;
    Q8 balance;
    if (yield == types.gold) balance = units.players.at(player).treasury.GetGoldBalance();
    else if (yield == types.faith) balance = units.faith.players.at(player).GetFaithBalance();
    else return false;
    return balance >= whole(GetPatronizeCost(points, person, yield)) && !points.IsNoPatronageWith(yield);
}

// Linux XP2 RVA 0x29d0240
void GreatPeople::PatronizePerson(GreatPeoplePoints& points, Int person, Int yield) {
    if (!grants) throw std::logic_error("missing patronage balances");
    const auto& types = grants->defs.types;
    if ((yield != types.gold && yield != types.faith) || !CanPatronizePerson(points, person, yield)) return;
    const auto player = points.GetPlayer()->id;
    const auto type = GetClassOfIndividual(person);
    auto* row = EditAvailablePerson(person);
    if (!row || !row->IsValid()) return;
    const auto balance = points.GetPointsTotal(type) >> 8;
    const auto price = GetPatronizeCost(points, person, yield);
    const auto cost = GetRecruitCost(points, person);
    NewPersonInitializationParameters parameters;
    parameters.finish_moves = true;
    parameters.yield = yield;
    if (cost != 0) {
        if (!whole(cost)) throw std::overflow_error("Great Person cost outside Q8 range");
        const auto fraction = Q8(Wide{whole(add(cost, -balance))} * 256 / whole(cost));
        parameters.percent = multiply(fraction, whole(100)) >> 8;
    }
    if (!GrantPerson(*row, player, parameters)) return;
    Q8 delta = whole(add(points.GetFreeGreatPersonPoints(), -balance));
    const auto refund = points.GetPointsRefundPercent();
    if (refund > 0) delta = add(delta, fixed(float(product(refund, cost)) / 100.0f));
    points.ChangePointsTotal(type, delta);
    auto& units = grants->units;
    auto& owner = units.State(player);
    if (yield == types.gold) owner.treasury.ChangeGoldBalance(whole(-price));
    else owner.religion.ChangeFaithBalance(whole(-price), units.faith, units.faith_effects);
}

// Linux XP2 RVA 0x29cfe60
void GreatPeople::RejectPerson(GreatPeoplePoints& points, Int person) {
    if (!CanRejectPerson(points, person)) return;
    const auto type = GetClassOfIndividual(person);
    auto* row = EditAvailablePerson(person);
    if (!row || !row->IsValid()) return;
    const auto cost = GetRejectCost(points, person);
    row->player = none;
    rejections.push_back({person, points.GetPlayer()->id});
    points.ChangePointsTotal(type, whole(-cost));
    row->cost = std::max(0, Int(Wide{row->cost} - cost));
    if (auto* winner = best_claimant(*this, type, person)) {
        ClaimPerson(*winner, person);
    } else if (std::ranges::none_of(alive, [&](auto* p) {
                   return p && CanEverEarnIndividual(*p, person);
               })) {
        row->player = none;
        if (has_game) row->turn = turn;
        RemoveAndReplacePerson(*row);
    }
    if (report_timeline) report_timeline();
}

// Linux XP2 RVA 0x29cf880
void GreatPeople::CheckLapsedClaims() {
    for (auto& entry : present) {
        if (!entry.IsValid() || entry.player == none) continue;
        for (auto* points : alive) {
            if (points && points->GetPlayer()->id == entry.player) {
                RecruitPerson(*points, entry.individual);
                break;
            }
        }
    }
}

} // namespace c6::great_people

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>
// XP2 pending 0x2246c80
c6::great_people::GreatPeople::DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2246c80";
}
// XP2 pending 0x2248f10
c6::great_people::GreatPeople::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2248f10";
}
// XP2 pending 0x22a1710
void c6::great_people::GreatPeople::clear() {
    throw "TODO: reconstruct 0x22a1710";
}
// XP2 pending 0x22d7ff0
void c6::great_people::GreatPeople::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x22d7ff0";
}
// XP2 pending 0x22d8030
void c6::great_people::GreatPeople::push_back(GameCore::Definition::GreatPersonIndividual * value) {
    throw "TODO: reconstruct 0x22d8030";
}
// XP2 pending 0x2295f70
c6::great_people::GreatPeople::iterator c6::great_people::GreatPeople::begin() {
    throw "TODO: reconstruct 0x2295f70";
}
// XP2 pending 0x25c5b70
c6::great_people::GreatPeople::const_iterator c6::great_people::GreatPeople::begin() const {
    throw "TODO: reconstruct 0x25c5b70";
}
// XP2 pending 0x2295f80
c6::great_people::GreatPeople::iterator c6::great_people::GreatPeople::end() {
    throw "TODO: reconstruct 0x2295f80";
}
// XP2 pending 0x25c5b80
c6::great_people::GreatPeople::const_iterator c6::great_people::GreatPeople::end() const {
    throw "TODO: reconstruct 0x25c5b80";
}
// XP2 pending 0x228cc80
const GameCore::Definition::GreatPersonIndividual * c6::great_people::GreatPeople::AtRow(int32_t rowid) const {
    throw "TODO: reconstruct 0x228cc80";
}
// XP2 pending 0x205b740
uint32_t c6::great_people::GreatPeople::size() const {
    throw "TODO: reconstruct 0x205b740";
}
// XP2 pending 0x205b730
uint32_t c6::great_people::GreatPeople::GetCount() const {
    throw "TODO: reconstruct 0x205b730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::GreatPeople
// XP2 pending 0x29ce530
c6::great_people::GreatPeople::GreatPeople() {
    throw "TODO: reconstruct 0x29ce530";
}
// XP2 pending 0x29ce810
c6::great_people::GreatPeople::~GreatPeople() {
    throw "TODO: reconstruct 0x29ce810";
}
// XP2 pending 0x29ce8a0
c6::great_people::GreatPeople::~GreatPeople() {
    throw "TODO: reconstruct 0x29ce8a0";
}
// XP2 pending 0x29d0d70
void c6::great_people::GreatPeople::GetEarnConditionsText(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText) const {
    throw "TODO: reconstruct 0x29d0d70";
}
// XP2 pending 0x29d0e10
void c6::great_people::GreatPeople::GetActionNameText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText, bool bIncludePastGreatWorks) const {
    throw "TODO: reconstruct 0x29d0e10";
}
// XP2 pending 0x29d0fb0
void c6::great_people::GreatPeople::GetActionUsageText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText, bool bIncludePastGreatWorks) const {
    throw "TODO: reconstruct 0x29d0fb0";
}
// XP2 pending 0x29d1c90
void c6::great_people::GreatPeople::GetActionEffectText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText, bool bIncludePastGreatWorks) const {
    throw "TODO: reconstruct 0x29d1c90";
}
// XP2 pending 0x29d20e0
void c6::great_people::GreatPeople::GetPassiveNameText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText) const {
    throw "TODO: reconstruct 0x29d20e0";
}
// XP2 pending 0x29d2240
void c6::great_people::GreatPeople::GetPassiveEffectText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText) const {
    throw "TODO: reconstruct 0x29d2240";
}
// XP2 pending 0x29ceaa0
void c6::great_people::GreatPeople::InitializeLogging() const {
    throw "TODO: reconstruct 0x29ceaa0";
}
// XP2 pending 0x29d3040
void c6::great_people::GreatPeople::LogPersonGrantedToPlayer(const c6::great_people::GreatPeople::TimelineEntry & kEntry) const {
    throw "TODO: reconstruct 0x29d3040";
}
// XP2 pending 0x29d2e40
void c6::great_people::GreatPeople::LogPersonAddedToPresentTimeline(const c6::great_people::GreatPeople::TimelineEntry & kEntry) const {
    throw "TODO: reconstruct 0x29d2e40";
}
// XP2 pending 0x29d32c0
void c6::great_people::GreatPeople::LogEvent(const char * sEvent, const c6::great_people::GreatPeople::TimelineEntry & kEntry) const {
    throw "TODO: reconstruct 0x29d32c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::GreatPeople::GuaranteeEntry
// XP2 pending 0x29ce4d0
AutoVariableString c6::great_people::GuaranteeEntry::toString() const {
    throw "TODO: reconstruct 0x29ce4d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::GreatPeople::RejectionEntry
// XP2 pending 0x29ce450
AutoVariableString c6::great_people::Rejection::toString() const {
    throw "TODO: reconstruct 0x29ce450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::GreatPeople::TimelineEntry
// XP2 pending 0x29ce2d0
AutoVariableString GameCore::Game::GreatPeople::TimelineEntry::toString() const {
    throw "TODO: reconstruct 0x29ce2d0";
}
// XP2 pending 0x29ce340
String::Basic GameCore::Game::GreatPeople::TimelineEntry::toLogString() const {
    throw "TODO: reconstruct 0x29ce340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::GreatPeoplePoints
// XP2 pending 0x2b33f70
c6::great_people::GreatPeoplePoints::~GreatPeoplePoints() {
    throw "TODO: reconstruct 0x2b33f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Era::Shared::Instance
// XP2 pending 0x26adc10
GameCore::Rules::Era::Shared::Instance::Instance() {
    throw "TODO: reconstruct 0x26adc10";
}
// XP2 pending 0x26adfb0
GameCore::EraTypes GameCore::Rules::Era::Shared::Instance::GetEraOfPrereqs(GameCore::DistrictTypes district) {
    throw "TODO: reconstruct 0x26adfb0";
}
// XP2 pending 0x26ae150
GameCore::EraTypes GameCore::Rules::Era::Shared::Instance::GetEraOfPrereqs(GameCore::PolicyTypes policy) {
    throw "TODO: reconstruct 0x26ae150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>
// XP2 pending 0x29d4200
GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedVector() {
    throw "TODO: reconstruct 0x29d4200";
}
// XP2 pending 0x29d4270
GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::~WeightedVector() {
    throw "TODO: reconstruct 0x29d4270";
}
// XP2 pending 0x29d41c0
unsigned int GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::push_back(const GameCore::GreatPersonIndividualTypes & element, int iWeight) {
    throw "TODO: reconstruct 0x29d41c0";
}
// XP2 pending 0x29d4190
void GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::clear() {
    throw "TODO: reconstruct 0x29d4190";
}
// XP2 pending 0x29d4210
int GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::size() const {
    throw "TODO: reconstruct 0x29d4210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement
// XP2 pending 0x29d9330
GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement::WeightedElement() {
    throw "TODO: reconstruct 0x29d9330";
}
// XP2 pending 0x29d94b0
GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement::WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::WeightedElement & source) {
    throw "TODO: reconstruct 0x29d94b0";
}
#endif // XP2 scaffold

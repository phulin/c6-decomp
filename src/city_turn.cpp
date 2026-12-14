#include "c6/city_turn.hpp"
#include "c6/estimates.hpp"
#include "c6/city_yield.hpp"
#include "c6/identity.hpp"
#include "c6/found_city.hpp"
#include "c6/map_instance.hpp"
#include "c6/turn.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace c6 {

// Linux XP2 RVA 0x28c0a60
FreePowerSource::FreePowerSource() : FreePowerSource(0, -1, 0, PlotCoord::Default()) {}

// Linux XP2 RVA 0x28c10d0
TemporaryPowerSource::TemporaryPowerSource() : TemporaryPowerSource(0, -1, {-1, UINT32_MAX}) {}

// Linux XP2 RVA 0x28c1b20
GeneratedPowerSource::GeneratedPowerSource()
    : GeneratedPowerSource(0, -1, 0, {-1, UINT32_MAX}, PlotCoord::Default()) {}

// Linux XP2 RVA 0x28be590
CityPower CityPower::Construct() noexcept { return {}; }

namespace {

std::int32_t Add(std::int32_t a, std::int32_t b) noexcept {
    return static_cast<std::int32_t>(std::int64_t{a} + b);
}

std::int32_t FromWhole(std::int32_t value) noexcept {
    return static_cast<std::int32_t>(std::int64_t{value} * 256);
}

// Local view for the live map and the resolved rows used by isolated callers.
// Keep each read separate so a neighbor check never evaluates plot yields.
struct InfluenceTiles {
    const PlotInfluence& rules;
    const PlotInfluence::Live* live = rules.live;

    std::size_t size() const {
        return live ? live->yields.plots.size() : rules.plots.size();
    }
    std::int32_t owner(const Map::Plot& plot) const {
        return live ? live->yields.plots[plot.index].GetOwner() : rules.plots[plot.index].owner;
    }
    std::uint32_t purchased_by(const Map::Plot& plot) const {
        return live ? live->purchases.GetPurchasedByCityID(plot.location).id
                    : rules.plots[plot.index].purchased_by_city;
    }
    bool resource(const Map::Plot& plot) const {
        if (!live) return rules.plots[plot.index].visible_resource;
        const auto& yields = live->yields;
        const auto* player = yields.players.GetValidPlayer(rules.owner);
        if (!player) throw std::logic_error("border expansion requires the owner's resource state");
        const auto type = GrowthPlots::GetResourceType(yields.plots[plot.index]);
        return yields.GetPlayerVisibleResource(*player, type) != -1;
    }
    bool water(const Map::Plot& plot) const {
        return live ? live->yields.plots[plot.index].IsWater(live->yields.defs)
                    : rules.plots[plot.index].water;
    }
    std::int32_t improvement(const Map::Plot& plot) const {
        return live ? live->yields.plots[plot.index].GetImprovementType() : rules.plots[plot.index].improvement;
    }
    bool wonder(const Map::Plot& plot) const {
        return live ? live->yields.plots[plot.index].IsNaturalWonder(live->yields.defs)
                    : rules.plots[plot.index].natural_wonder;
    }
    void each_yield(const Map::Plot& plot, const auto& visit) const {
        if (live) {
            for (std::int32_t i = 0; i < std::ssize(live->yields.defs.yields); ++i)
                visit(live->yields.GetYield(plot, i, rules.owner, false));
        } else {
            for (const auto yield : rules.plots[plot.index].yields) visit(yield);
        }
    }
};

const ProjectPower* ActiveProject(const CityPower& power, const PowerContext& context) {
    const auto& queue = power.parent ? power.GetCity().GetBuildQueue() : context.queue;
    const auto project = queue.GetCurrentProduction(ProductionKind::project);
    if (project == -1) {
        return nullptr;
    }
    const auto rows = context.rules.projects;
    const auto row = std::ranges::find(rows, project, &ProjectPower::project);
    return row == rows.end() ? nullptr : &*row;
}

}  // namespace

// Aggregate defaults initialize both sentinels, the Q8 balance and all counters.
// Linux XP2 RVA 0x287fd90
CityCulture CityCulture::Construct() noexcept { return {}; }

// Member destruction releases the Great Work rows before the tourism rows.
// The borrowed city has no ownership or release operation.
// Linux XP2 RVA 0x287fe50
CityCulture::~CityCulture() = default;

// Linux XP2 RVA 0x28b0c50
CityCulture& CityCulture::operator=(const CityCulture&) = default;

// Linux XP2 RVA 0x28b09d0
void CityCulture::Reset() { *this = Construct(); }

// Linux XP2 RVA 0x287fe70
void CityCulture::Initialize(found_city::Record& city) { parent = &city; }

// Linux XP2 RVA 0x2882fa0
found_city::Record& CityCulture::EditCity() {
    if (!parent) throw std::logic_error("City culture requires a parent city");
    return *parent;
}

// Linux XP2 RVA 0x2882cf0
const found_city::Record& CityCulture::GetCity() const {
    if (!parent) throw std::logic_error("City culture requires a parent city");
    return *parent;
}

// Linux XP2 RVA 0x287fea0
const initialization::GrantPlayer& CityCulture::GetPlayer(const initialization::StartingGrants& grants) const {
    return grants.players.at(GetCity().GetOwner());
}

// Linux XP2 RVA 0x287fee0
initialization::GrantPlayer& CityCulture::EditPlayer(initialization::StartingGrants& grants) const {
    return grants.players.at(GetCity().GetOwner());
}

// Linux XP2 RVA 0x2880490
std::int32_t CityCulture::GetCultureYield() const {
    const auto& rates = GetCity().yields.value();
    return rates.GetYield(rates.rules.defs.types.culture);
}

// Linux XP2 RVA 0x242b350
void CityCulture::ChangeTourismFromGreenEnergyModifier(std::int32_t delta) {
    green_percent = Add(green_percent, delta);
}

// Linux XP2 RVA 0x28830b0
std::int32_t CityCulture::GetTourismFromGreenEnergyModifier() const { return green_percent; }

// Linux XP2 RVA 0x2881060
std::int32_t CityCulture::GetTourismFromGreenEnergy() const {
    if (GetTourismFromGreenEnergyModifier() <= 0) return 0;
    const auto power = GetCity().GetPower().GetFreePower() >> 8;
    if (power <= 0) return 0;
    const auto product = std::int64_t{power} * GetTourismFromGreenEnergyModifier();
    return static_cast<std::int32_t>(product) / 100;
}

// Linux XP2 RVA 0x24204f0
void CityCulture::SetMinEraEnhancedTourismModifier(std::int32_t era, std::int32_t percent) {
    min_era = era;
    enhanced_percent = percent;
}

// Linux XP2 RVA 0x2a81450
std::int32_t CityCulture::GetMinEraEnhancedTourism() const { return min_era; }

// Linux XP2 RVA 0x2a81460
std::int32_t CityCulture::GetEnhancedTourismModifier() const { return enhanced_percent; }

// Linux XP2 RVA 0x2881830
void CityCulture::ChangeGreatWorkYieldModifier(std::int32_t object, std::int32_t yield,
                                              std::int32_t change, std::int32_t percent) {
    if (change > 0 || percent > 0) {
        great_work_yields.push_back({object, yield, change, percent});
    } else if (change < 0 || percent < 0) {
        std::erase(great_work_yields, GreatWorkYield{object, yield, static_cast<std::int32_t>(0u - change),
                                                    static_cast<std::int32_t>(0u - percent)});
    }
}

// Linux XP2 RVA 0x2881940
std::int32_t CityCulture::GetGreatWorkYieldModifier(std::int32_t object, std::int32_t yield) const {
    std::int32_t result = 100;
    for (const auto& row : great_work_yields) {
        if (row.object == object && row.yield == yield && row.percent > 0)
            result = static_cast<std::int32_t>(std::int64_t{row.percent} * result) / 100;
    }
    return result;
}

// Linux XP2 RVA 0x28819c0
std::int32_t CityCulture::GetGreatWorkYieldChange(std::int32_t object, std::int32_t yield) const {
    for (const auto& row : great_work_yields) {
        if (row.object == object && row.yield == yield && row.change > 0) return row.change;
    }
    return 0;
}

// Linux XP2 RVA 0x2715590
std::int32_t CityCulture::GetCurrentCityCulture() const noexcept { return stored_q8; }

// Linux XP2 RVA 0x27155b0
std::int32_t CityCulture::GetNextPlot() const noexcept { return next_plot; }

// Linux XP2 RVA 0x241faf0
void CityCulture::ChangeBorderExpansionModifier(std::int32_t delta) noexcept {
    expansion_modifier = Add(expansion_modifier, delta);
}

// Linux XP2 RVA 0x2882d50
std::int32_t CityCulture::GetBorderExpansionModifier() const noexcept {
    return expansion_modifier;
}

// Linux XP2 RVA 0x242d6c0
void CityCulture::SetNoCultureBorderExpansion(bool value) noexcept {
    no_expansion = value;
}

// Linux XP2 RVA 0x2882d30
bool CityCulture::GetNoCultureBorderExpansion() const noexcept {
    return no_expansion;
}

// Linux XP2 RVA 0x28804c0
std::int32_t CityCulture::GetCultureCostNextPlot(
    const BorderExpansion& border, const Economic& economic) const {
    const auto base = static_cast<std::int32_t>(std::int64_t{plots_from_culture} * border.later_multiplier);
    const auto cost = std::pow(static_cast<double>(base), static_cast<double>(border.later_exponent));
    // cvttsd2si returns INT_MIN for a nonrepresentable result.
    const auto increase = cost >= -2147483648.0 && cost < 2147483648.0
        ? static_cast<std::int32_t>(cost) : std::numeric_limits<std::int32_t>::min();
    return economic.AdjustForGameSpeed(FromWhole(Add(border.first_cost, increase))) >> 8;
}

// Linux XP2 RVA 0x2880950
std::int32_t CityCulture::GetTurnsLeft(const BorderExpansion& border, const Economic& economic) const {
    const auto cost = GetCultureCostNextPlot(border, economic);
    const auto rate = border.culture_yield_q8 ? border.culture_yield_q8() : GetCultureYield();
    return Utilities::ComputeTurnsLeft(cost, stored_q8, rate);
}

// Linux XP2 RVA 0x2881e20
void CityCulture::GetBuyablePlotList(const Map& map, const PlotInfluence& rules,
    std::vector<std::int32_t>& candidates) const {
    const auto* center = map.GetPlot(rules.center);
    const InfluenceTiles tiles{rules};
    if (!center || tiles.size() != map.GetPlotCount()) {
        throw std::invalid_argument("border expansion requires a city and matching map plots");
    }
    const auto& costs = rules.costs;
    candidates.reserve(16);
    auto best = std::numeric_limits<std::int32_t>::max();
    const auto limit = std::int64_t{costs.max_distance};
    for (auto dx = -limit; dx <= limit; ++dx) {
        for (auto dy = -limit; dy <= limit; ++dy) {
            const auto* plot = map.GetPlotFromDeltaWithRangeCheck(center->location,
                static_cast<std::int32_t>(dx), static_cast<std::int32_t>(dy), costs.max_distance);
            if (!plot || tiles.owner(*plot) != -1) {
                continue;
            }
            bool adjacent = false;
            for (int direction = 0; direction < 6; ++direction) {
                if (const auto* neighbor = map.GetAdjacentPlot(plot->location, direction)) {
                    if (tiles.owner(*neighbor) == rules.owner && tiles.purchased_by(*neighbor) == rules.city) {
                        adjacent = true;
                        break;
                    }
                }
            }
            if (!adjacent) {
                continue;
            }
            const auto distance = map.GetPlotDistance(plot->location, center->location);
            auto score = static_cast<std::int32_t>(
                std::int64_t{distance} * costs.distance_multiplier * 2);
            if (score <= 0) {
                continue;
            }
            if (tiles.resource(*plot)) {
                if (distance <= 3) {
                    score = Add(score, costs.resource_cost);
                }
            } else {
                if (tiles.water(*plot)) {
                    score = Add(score, costs.water_cost);
                }
                if (distance > 3) {
                    score = Add(score, costs.ring_cost);
                }
            }
            const auto improvement = tiles.improvement(*plot);
            if (improvement != -1) {
                score = Add(score, improvement == rules.barbarian_camp
                    ? costs.ring_cost : costs.improvement_cost);
            }
            if (tiles.wonder(*plot)) {
                score = Add(score, costs.natural_wonder_cost);
            }
            tiles.each_yield(*plot, [&](std::int32_t yield) {
                score = Add(score, static_cast<std::int32_t>(std::int64_t{yield} * costs.yield_point_cost));
            });
            bool near_wonder = false;
            for (int direction = 0; direction < 6; ++direction) {
                const auto* neighbor = map.GetAdjacentPlot(plot->location, direction);
                if (!neighbor || tiles.owner(*neighbor) != -1) {
                    continue;
                }
                const auto adjacent_distance = map.GetPlotDistance(neighbor->location, center->location);
                if (tiles.resource(*neighbor)) {
                    score = Add(score, -1);
                }
                if (tiles.wonder(*neighbor)) {
                    score = Add(score, -1);
                    if (adjacent_distance < 4) {
                        near_wonder = true;
                    }
                }
            }
            if (near_wonder) {
                score = Add(score, -1);
            }
            if (score < best) {
                candidates.clear();
                best = score;
            }
            if (score == best) {
                candidates.push_back(plot->index);
            }
        }
    }
}

// Linux XP2 RVA 0x2880530
const Map::Plot* CityCulture::GetNextBuyablePlot(const BorderExpansion& border) const {
    const auto candidates = border.buyable_plots();
    if (static_cast<std::int32_t>(candidates.size()) <= 0) {
        return nullptr;
    }
    const auto choice = border.gameplay.Get(static_cast<std::uint16_t>(candidates.size()));
    return border.map.GetPlot(candidates[choice]);
}

// Linux XP2 RVA 0x2880290
void CityCulture::DoBorderExpansion(const BorderExpansion& border, const Economic& economic) {
    if (!border.capability || GetNoCultureBorderExpansion() || !border.has_city || !border.can_annex) {
        return;
    }
    if (*border.can_annex) {
        auto amount = border.culture_yield_q8 ? border.culture_yield_q8() : GetCultureYield();
        const auto modifier = GetBorderExpansionModifier();
        if (modifier != 0) {
            // The multiply stores a signed Q8 intermediate before the division.
            const auto scale = FromWhole(Add(100, modifier));
            amount = static_cast<std::int32_t>((std::int64_t{amount} * scale) >> 8) / 100;
        }
        stored_q8 = Add(stored_q8, amount);
        const auto cost = FromWhole(GetCultureCostNextPlot(border, economic));
        if (stored_q8 >= cost) {
            stored_q8 = static_cast<std::int32_t>(std::int64_t{stored_q8} - cost);
            auto* plot = next_plot == -1 ? nullptr : border.map.GetPlot(next_plot);
            if (!plot || border.owner(plot->index) != -1) {
                plot = GetNextBuyablePlot(border);
            }
            if (plot) {
                border.annex(plot->location);
                plots_from_culture = Add(plots_from_culture, 1);
            }
        }
    }

    // A valid level refreshes the candidate even if it cannot annex tiles.
    next_plot = -1;
    if (const auto* plot = GetNextBuyablePlot(border)) {
        next_plot = plot->index;
    }
}

// Linux XP2 RVA 0x24284d0
void CityCombat::ChangeAttacksPerTurn(std::int32_t delta) noexcept {
    attacks_per_turn = Add(attacks_per_turn, delta);
}

// Linux XP2 RVA 0x291cc00
std::int32_t CityCombat::GetAttacksPerTurn() const noexcept {
    return attacks_per_turn;
}

// Linux XP2 RVA 0x2420410
void CityCombat::ChangeRangedStrikeStrengthModifier(std::int32_t delta) noexcept {
    ranged_modifier = Add(ranged_modifier, delta);
}

// Linux XP2 RVA 0x2921ab0
std::int32_t CityCombat::GetRangedStrikeStrengthModifier() const noexcept {
    return ranged_modifier;
}

// Linux XP2 RVA 0x241f760
void CityCombat::ChangeHitPointsModifier(std::int32_t delta) noexcept {
    hit_points_modifier = Add(hit_points_modifier, delta);
}

// Linux XP2 RVA 0x2872100
std::int32_t CityCombat::GetHitPointsModifier() const noexcept {
    return hit_points_modifier;
}

// Linux XP2 RVA 0x2871c20
std::int32_t CityCombat::GetOuterDefenseHitPoints(
    const CityDefenses& defenses, const CityBuildings& buildings) const {
    auto hp = defenses.urban_defenses;
    if (defenses.free_cities) {
        hp = defenses.free_city_defenses.value_or(0);
    } else if (const auto* production = parent ? GetCity().GetBuildQueue().effects.buildings : nullptr;
               production && production->player) {
        hp = production->player->GetCityUrbanDefenses();
    }
    if (hp <= 0) {
        hp = 0;
        for (std::size_t i = 0; i < defenses.building_hit_points.size(); ++i) {
            // XP2 only checks ownership here, including pillaged buildings.
            if (buildings.HasBuilding(static_cast<std::int32_t>(i))) {
                hp = Add(hp, defenses.building_hit_points[i].value_or(0));
            }
        }
    }
    return std::max(0, Add(hp, GetHitPointsModifier()));
}

// Linux XP2 RVA 0x291f760
std::int32_t DistrictCombat::GetDamage(Defense type) const noexcept {
    if (type == Defense::garrison) {
        return damage;
    }
    return type == Defense::outer ? outer_damage : 0;
}

// Linux XP2 RVA 0x291f6b0
std::int32_t DistrictCombat::GetMaxDamage(Defense type, std::int32_t outer_hp) const noexcept {
    if (type == Defense::garrison) {
        return hit_points.value_or(0);
    }
    return type == Defense::outer && GetMaxDamage(Defense::garrison, outer_hp) > 0 ? outer_hp : 0;
}

// Linux XP2 RVA 0x2002ca0
bool DistrictCombat::HasWalls(std::int32_t outer_hp) const noexcept {
    return GetDamage(Defense::outer) < GetMaxDamage(Defense::outer, outer_hp);
}

// Linux XP2 RVA 0x2920150
std::int32_t DistrictCombat::GetAttackStrength(bool ignore_walls, std::int32_t outer_hp,
    std::int32_t max_ranged, const CityCombat& city) const noexcept {
    if (!HasWalls(outer_hp) && !ignore_walls) {
        return 0;
    }
    return Add(FromWhole(max_ranged), FromWhole(city.GetRangedStrikeStrengthModifier()));
}

// Linux XP2 RVA 0x21433e0
bool DistrictCombat::CanAttack(std::int32_t outer_hp, std::int32_t max_ranged,
    const CityCombat& city) const noexcept {
    return GetAttackStrength(false, outer_hp, max_ranged, city) > 0;
}

// Linux XP2 RVA 0x291cb60
void DistrictCombat::Restore(std::int32_t outer_hp, std::int32_t max_ranged,
    const CityCombat& city) noexcept {
    if (CanAttack(outer_hp, max_ranged, city) && has_city) {
        attacks_remaining = city.GetAttacksPerTurn();
    }
}

// Linux XP2 RVA 0x2871ba0
void CityCombat::Restore(const CityDefenses& defenses, const CityBuildings& buildings) const {
    for (const auto id : defenses.districts) {
        if (auto* district = defenses.find_district(id)) {
            district->Restore(GetOuterDefenseHitPoints(defenses, buildings),
                defenses.max_ranged_strength_trained, *this);
        }
    }
}

// Linux XP2 RVA 0x28c0430
RequiredPowerSource::RequiredPowerSource(std::int32_t amount, std::int32_t building,
    std::int32_t project) noexcept : amount_q8(amount), building(building), project(project) {}

// Linux XP2 RVA 0x28bfc80
bool RequiredPowerSource::Matches(std::int32_t building_id, std::int32_t project_id) const noexcept {
    return building == building_id && project == project_id;
}

// Linux XP2 RVA 0x28c0140
std::int32_t CityPower::GetModifiedFreePower() const noexcept {
    return free_percent;
}

// Linux XP2 RVA 0x28bec90
std::int32_t CityPower::GetFreePower() const noexcept {
    if (GetModifiedFreePower() <= 0) {
        return free_q8;
    }
    const auto percentage = FromWhole(Add(100, GetModifiedFreePower()));
    return static_cast<std::int32_t>(std::int64_t{free_q8} * percentage / (100 * 256));
}

// Linux XP2 RVA 0x21d6920
std::int32_t CityPower::GetTemporaryPower() const noexcept {
    return temporary_q8;
}

// Linux XP2 RVA 0x28bec70
std::int32_t CityPower::GetRequiredPower() const noexcept {
    return required_q8;
}

// Linux XP2 RVA 0x21d5390
std::int32_t CityPower::GetMissingPower() const noexcept {
    return static_cast<std::int32_t>(
        std::int64_t{GetRequiredPower()} - GetFreePower() - GetTemporaryPower());
}

// Linux XP2 RVA 0x28bf6a0
bool CityPower::IsFullyPoweredByActiveProject(const PowerContext& context) const {
    const auto* project = ActiveProject(*this, context);
    return project && project->fully_powered.value_or(false);
}

// Linux XP2 RVA 0x28bec20
bool CityPower::IsFullyPowered(const PowerContext& context) const {
    return GetMissingPower() <= 0 || IsFullyPoweredByActiveProject(context);
}

// Linux XP2 RVA 0x28bf870
void CityPower::ResetRequiredPower() noexcept {
    required_q8 = 0;
    sources.clear();
}

// Linux XP2 RVA 0x28bf890
void CityPower::ChangeRequiredPower(std::int32_t delta_q8, std::int32_t building, std::int32_t project) {
    if ((building != -1 && project != -1) || delta_q8 == 0) {
        return;
    }
    required_q8 = std::max(0, Add(required_q8, delta_q8));
    for (auto& source : sources) {
        if (source.Matches(building, project)) {
            source.amount_q8 = std::max(0, Add(source.amount_q8, delta_q8));
            return;
        }
    }
    sources.emplace_back(std::max(0, delta_q8), building, project);
}

// Linux XP2 RVA 0x28bf620
void CityPower::ChangeRequiredPowerFromModifiers(std::int32_t delta_q8, const PowerContext& context) {
    if (delta_q8 != 0) {
        required_from_modifiers_q8 = std::max(0, Add(required_from_modifiers_q8, delta_q8));
        RecalculatePower(context);
    }
}

// Linux XP2 RVA 0x28bf090
void CityPower::ChangeModifiedFreePower(std::int32_t delta, const PowerContext& context) {
    free_percent = Add(free_percent, delta);
    RecalculatePower(context);
}

// Linux XP2 RVA 0x28be6f0
void CityPower::RecalculatePower(const PowerContext& context) {
    ResetRequiredPower();
    // The first shortage sample is taken *after* discarding the old demand.
    const bool missing_before = GetMissingPower() > 0;
    const auto& rules = context.rules;
    if (rules.major) {
        const auto& buildings = parent ? GetCity().GetBuildings() : context.buildings;
        for (const auto& [building, required] : rules.buildings) {
            const auto amount = FromWhole(required);
            if (amount > 0 && building != -1 && buildings.HasBuilding(building)
                && !buildings.IsPillaged(building)) {
                ChangeRequiredPower(amount, building, -1);
            }
        }
        if (const auto* project = ActiveProject(*this, context); project && project->required != 0) {
            ChangeRequiredPower(FromWhole(project->required), -1, project->project);
        }
        if (required_from_modifiers_q8 != 0) {
            ChangeRequiredPower(required_from_modifiers_q8, -1, -1);
        }
    }

    if (rules.signal) {
        const bool first_power = !ever_powered && Add(GetFreePower(), GetTemporaryPower()) > 0;
        rules.signal(first_power);
        if (!ever_powered && first_power) {
            ever_powered = true;
        }
    }
    if (missing_before != (GetMissingPower() > 0) && rules.report) {
        rules.report(0xd210fbfbu);
    }
}

// Linux XP2 RVA 0x28be6e0
void CityPower::DoTurnActivate(const PowerContext& context) {
    RecalculatePower(context);
}

namespace {

// Re-read ownership, amenities and power at each use. Production can complete
// a building between the production query and the growth query.
GrowthSources CurrentSources(const CityTurnState& state, const CityTurnInputs& inputs,
                              std::vector<GrowthBuilding>& rows) {
    const auto& completion = inputs.completion;
    const auto& buildings = completion.buildings;
    auto sources = inputs.growth;
    rows.assign(sources.buildings.begin(), sources.buildings.end());
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const auto index = static_cast<std::int32_t>(i);
        rows[i].present = buildings.HasBuilding(index);
        rows[i].pillaged = buildings.IsPillaged(index);
        rows[i].food.era_created = buildings.GetEraCreated(index);
    }
    sources.buildings = rows;
    sources.food.current_era = completion.game_era;
    sources.amenities.queue = &state.queue;
    sources.amenities.fully_powered = state.power.IsFullyPowered({buildings, state.queue, inputs.power});
    return sources;
}

std::int32_t Loyalty(const CityTurnInputs& inputs) {
    return inputs.identity ? inputs.identity->local.GetLoyalty() : inputs.loyalty_q8;
}

void RefreshYields(CityYields& yields, const CityTurnInputs& inputs,
                   const GrowthSources& sources, std::int32_t amenities) {
    yields.game_era = inputs.completion.game_era;
    yields.fully_powered = sources.amenities.fully_powered;
    yields.loyalty_q8 = Loyalty(inputs);
    yields.happiness = CityGrowth::GetHappiness(yields.city, amenities, inputs.completion.economic);
}

} // namespace

GrowthInputs CityTurnState::ResolveGrowth(const CityTurnInputs& inputs) const {
    std::vector<GrowthBuilding> rows;
    auto sources = CurrentSources(*this, inputs, rows);
    std::vector<std::int32_t> food;
    if (!inputs.yields && sources.food.plot_food.empty() && inputs.population) {
        const auto& workers = inputs.population->workers;
        food.resize(workers.plots.size());
        for (std::size_t i = 0; i < food.size(); ++i) {
            const auto index = static_cast<std::int32_t>(i);
            if (citizens.GetPlotIndexWorkers(index) > 0) {
                food[i] = workers.get_yield(index, workers.food_index, workers.city.owner);
            }
        }
        sources.food.plot_food = food;
    }
    GrowthInputs growth{};
    if (auto* yields = inputs.yields) {
        growth.amenities = CityGrowth::GetAmenities(sources, inputs.completion.economic);
        growth.housing = CityGrowth::GetHousing(sources);
        RefreshYields(*yields, inputs, sources, growth.amenities);
        growth.food_yield_q8 = yields->GetYield(yields->rules.defs.types.food);
    } else {
        growth = CityGrowth::ResolveInputs(city, sources, citizens, inputs.completion.economic);
    }
    growth.loyalty_q8 = Loyalty(inputs);
    growth.city_modifier_q8 = inputs.city_modifier_q8;
    growth.start_era_growth_percent = inputs.start_era_growth_percent;
    growth.start_era_rates = inputs.start_era_rates;
    return growth;
}

// Linux XP2 RVA 0x2d8f8e0
bool CityTurnState::GetProjectProduction() const noexcept {
    return project_production;
}

// Linux XP2 RVA 0x28c9010
void CityTurnState::SetProjectProduction(bool value) noexcept {
    project_production = value;
}

// Linux XP2 RVA 0x28be6a0
void CityPower::Initialize(const found_city::Record& city) {
    parent = &city;
    InitializeLists();
}

// Linux XP2 RVA 0x28c0130
const found_city::Record& CityPower::GetCity() const {
    if (!parent) throw std::logic_error("City power requires a parent city");
    return *parent;
}

// Linux XP2 RVA 0x28c8f30
void CityTurnManager::Initialize(found_city::Record& city) { state = &city.turn; }

// Linux XP2 RVA 0x28c8f40
void CityTurnManager::DoFoundCity() {}

// Linux XP2 RVA 0x28c8f50
void CityTurnManager::DoTurnActivate(const CityTurnInputs& inputs) const {
    if (!state) {
        return;
    }
    const auto& completion = inputs.completion;
    if (inputs.growth.buildings.size() != completion.buildings.entries.size()) {
        throw std::invalid_argument("growth and production require the same building catalog");
    }
    if (inputs.population && &inputs.population->citizens != &state->citizens) {
        throw std::invalid_argument("population effects must use the active city's citizens");
    }
    if (const auto& identity = inputs.identity) {
        if (&identity->local.city != &state->city || identity->local.owner != identity->record.owner ||
            !identity->world.find(identity->local.owner)) {
            throw std::invalid_argument("identity must belong to the active city and its owner");
        }
    }
    if (auto* yields = inputs.yields) {
        if (&yields->city != &state->city || &yields->citizens != &state->citizens ||
            &yields->queue != &state->queue || yields->state.buildings != &completion.buildings ||
            yields->buildings.size() != completion.buildings.entries.size()) {
            throw std::invalid_argument("yield queries must use the active city's state and catalog");
        }
        std::vector<GrowthBuilding> rows;
        const auto sources = CurrentSources(*state, inputs, rows);
        RefreshYields(*yields, inputs, sources, CityGrowth::GetAmenities(sources, completion.economic));
        const BuildYields production{
            [yields](auto kind) {
                return yields->CalculateYield(yields->rules.defs.types.production, kind);
            },
            [yields] { yields->ClearProjectYields(); }};
        state->queue.DoTurnActivate(inputs.production, production, &completion);
    } else {
        state->queue.DoTurnActivate(inputs.production, inputs.yield_q8, inputs.base_q8, &completion);
    }
    auto growth_turn = inputs.growth_turn;
    if (!growth_turn.housing) growth_turn.housing = [&] {
        std::vector<GrowthBuilding> rows;
        return CityGrowth::GetHousing(CurrentSources(*state, inputs, rows));
    };
    if (!growth_turn.amenities) growth_turn.amenities = [&] {
        std::vector<GrowthBuilding> rows;
        return CityGrowth::GetAmenities(CurrentSources(*state, inputs, rows), completion.economic);
    };
    CityGrowth::DoCityGrowth(state->city, state->ResolveGrowth(inputs), completion.economic,
                             inputs.population, growth_turn);
    state->culture.DoBorderExpansion(inputs.border, completion.economic);
    if (const auto& identity = inputs.identity) {
        auto& local = identity->local;
        if (inputs.yields && inputs.yields->religion) {
            local.majority_religion = inputs.yields->religion->GetMajorityReligion();
        }
        local.DoTurnActivate(identity->world);
        identity->record.transfer_player = local.GetTransferPlayer();
        if (inputs.yields) inputs.yields->loyalty_q8 = local.GetLoyalty();
    } else {
        inputs.activate_identity();
    }
    if (inputs.population) {
        state->citizens.AssignCitizens(state->city, inputs.population->workers);
    } else {
        inputs.assign_citizens();
    }
    state->combat.Restore(inputs.defenses, completion.buildings);
    state->SetProjectProduction(false);
    state->power.DoTurnActivate({completion.buildings, state->queue, inputs.power});
}

}  // namespace c6

#if 0 // XP2 scaffold
// GameCore::City::Combat
// XP2 pending 0x28adcb0
c6::CityCombat::CityCombat() {
    /* XP2 assembly
    0x28adcb0: jmp    1ee2da0 <GameCore::ParentPtr<GameCore::City::Instance>::ParentPtr()@plt>
    */
    throw "TODO: reconstruct 0x28adcb0";
}
// XP2 pending 0x28ae750
c6::CityCombat::~CityCombat() {
    /* XP2 assembly
    0x28ae750: jmp    1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    */
    throw "TODO: reconstruct 0x28ae750";
}
// XP2 pending 0x28ae770
GameCore::City::Combat & c6::CityCombat::operator=(GameCore::City::Combat &&) {
    /* XP2 assembly
    0x28ae770: push   r14
    0x28ae772: push   rbx
    0x28ae773: push   rax
    0x28ae774: mov    r14,rsi
    0x28ae777: mov    rbx,rdi
    0x28ae77a: call   1fb69a0 <GameCore::ParentPtr<GameCore::City::Instance>::operator=(GameCore::ParentPtr<GameCore::City::Instance> const&)@plt>
    0x28ae77f: movups xmm0,XMMWORD PTR [r14+0x8]
    0x28ae784: movups xmm1,XMMWORD PTR [r14+0x18]
    0x28ae789: movups XMMWORD PTR [rbx+0x8],xmm0
    0x28ae78d: movups XMMWORD PTR [rbx+0x18],xmm1
    0x28ae791: mov    eax,DWORD PTR [r14+0x28]
    0x28ae795: mov    DWORD PTR [rbx+0x28],eax
    0x28ae798: mov    rax,rbx
    0x28ae79b: add    rsp,0x8
    0x28ae79f: pop    rbx
    0x28ae7a0: pop    r14
    0x28ae7a2: ret
    */
    throw "TODO: reconstruct 0x28ae770";
}
// XP2 pending 0x2872030
AutoVariableString c6::CityCombat::toString() const {
    /* XP2 assembly
    0x2872030: push   r14
    0x2872032: push   rbx
    0x2872033: push   rax
    0x2872034: mov    rbx,rsi
    0x2872037: mov    r14,rdi
    0x287203a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x287203f: mov    esi,0x80
    0x2872044: mov    rdi,r14
    0x2872047: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x287204c: mov    edx,DWORD PTR [rbx+0x8]
    0x287204f: mov    ecx,DWORD PTR [rbx+0xc]
    0x2872052: mov    r8d,DWORD PTR [rbx+0x10]
    0x2872056: movzx  r9d,BYTE PTR [rbx+0x18]
    0x287205b: lea    rsi,[rip+0x6af502]        # 2f21564 <Serialization::CurrentVersion+0x4>
    0x2872062: xor    eax,eax
    0x2872064: mov    rdi,r14
    0x2872067: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x287206c: mov    rax,r14
    0x287206f: add    rsp,0x8
    0x2872073: pop    rbx
    0x2872074: pop    r14
    0x2872076: ret
    0x2872077: mov    rbx,rax
    0x287207a: mov    rdi,r14
    0x287207d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2872082: mov    rdi,rbx
    0x2872085: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2872030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Culture
// XP2 pending 0x2882430
AutoVariableString c6::CityCulture::toString() const {
    /* XP2 assembly
    0x2882430: push   r14
    0x2882432: push   rbx
    0x2882433: push   rax
    0x2882434: mov    rbx,rsi
    0x2882437: mov    r14,rdi
    0x288243a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x288243f: mov    esi,0x40
    0x2882444: mov    rdi,r14
    0x2882447: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x288244c: lea    rdi,[rbx+0x8]
    0x2882450: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2882455: mov    edx,eax
    0x2882457: mov    ecx,DWORD PTR [rbx+0xc]
    0x288245a: mov    r8d,DWORD PTR [rbx+0x10]
    0x288245e: mov    r9d,DWORD PTR [rbx+0x14]
    0x2882462: mov    eax,DWORD PTR [rbx+0x1c]
    0x2882465: mov    DWORD PTR [rsp],eax
    0x2882468: lea    rsi,[rip+0x69fcc2]        # 2f22131 <typeinfo name for GameCore::City::Culture::AnnexPlot(GameCore::PlotCoord)::$_2+0x51>
    0x288246f: xor    eax,eax
    0x2882471: mov    rdi,r14
    0x2882474: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2882479: mov    rax,r14
    0x288247c: add    rsp,0x8
    0x2882480: pop    rbx
    0x2882481: pop    r14
    0x2882483: ret
    0x2882484: mov    rbx,rax
    0x2882487: mov    rdi,r14
    0x288248a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x288248f: mov    rdi,rbx
    0x2882492: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2882430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::FreePowerSource
// XP2 pending 0x28b6f50
GameCore::City::FreePowerSource & c6::FreePowerSource::operator=(const GameCore::City::FreePowerSource &) {
    /* XP2 assembly
    0x28b6f50: push   r14
    0x28b6f52: push   rbx
    0x28b6f53: push   rax
    0x28b6f54: mov    r14,rsi
    0x28b6f57: mov    rbx,rdi
    0x28b6f5a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28b6f5f: movups xmm0,XMMWORD PTR [r14+0x4]
    0x28b6f64: movups XMMWORD PTR [rbx+0x4],xmm0
    0x28b6f68: mov    rax,rbx
    0x28b6f6b: add    rsp,0x8
    0x28b6f6f: pop    rbx
    0x28b6f70: pop    r14
    0x28b6f72: ret
    */
    throw "TODO: reconstruct 0x28b6f50";
}
// XP2 pending 0x28b7070
c6::FreePowerSource::FreePowerSource(const GameCore::City::FreePowerSource &) {
    /* XP2 assembly
    0x28b7070: push   r14
    0x28b7072: push   rbx
    0x28b7073: push   rax
    0x28b7074: mov    r14,rsi
    0x28b7077: mov    rbx,rdi
    0x28b707a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28b707f: mov    rax,QWORD PTR [r14+0x4]
    0x28b7083: mov    QWORD PTR [rbx+0x4],rax
    0x28b7087: add    rbx,0xc
    0x28b708b: add    r14,0xc
    0x28b708f: mov    rdi,rbx
    0x28b7092: mov    rsi,r14
    0x28b7095: add    rsp,0x8
    0x28b7099: pop    rbx
    0x28b709a: pop    r14
    0x28b709c: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x28b7070";
}
// XP2 pending 0x28c0bd0
c6::FreePowerSource::FreePowerSource(GameCore::City::FreePowerSource &&) {
    /* XP2 assembly
    0x28c0bd0: push   r14
    0x28c0bd2: push   rbx
    0x28c0bd3: push   rax
    0x28c0bd4: mov    r14,rsi
    0x28c0bd7: mov    rbx,rdi
    0x28c0bda: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28c0bdf: mov    rax,QWORD PTR [r14+0x4]
    0x28c0be3: mov    QWORD PTR [rbx+0x4],rax
    0x28c0be7: add    rbx,0xc
    0x28c0beb: add    r14,0xc
    0x28c0bef: mov    rdi,rbx
    0x28c0bf2: mov    rsi,r14
    0x28c0bf5: add    rsp,0x8
    0x28c0bf9: pop    rbx
    0x28c0bfa: pop    r14
    0x28c0bfc: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    throw "TODO: reconstruct 0x28c0bd0";
}
// XP2 pending 0x28c0c20
GameCore::City::FreePowerSource & c6::FreePowerSource::operator=(GameCore::City::FreePowerSource &&) {
    /* XP2 assembly
    0x28c0c20: push   r14
    0x28c0c22: push   rbx
    0x28c0c23: push   rax
    0x28c0c24: mov    r14,rsi
    0x28c0c27: mov    rbx,rdi
    0x28c0c2a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28c0c2f: mov    rax,QWORD PTR [r14+0x4]
    0x28c0c33: mov    QWORD PTR [rbx+0x4],rax
    0x28c0c37: mov    rax,QWORD PTR [r14+0xc]
    0x28c0c3b: mov    QWORD PTR [rbx+0xc],rax
    0x28c0c3f: mov    rax,rbx
    0x28c0c42: add    rsp,0x8
    0x28c0c46: pop    rbx
    0x28c0c47: pop    r14
    0x28c0c49: ret
    */
    throw "TODO: reconstruct 0x28c0c20";
}
// XP2 pending 0x28c0500
AutoVariableString c6::FreePowerSource::toString() const {
    /* XP2 assembly
    0x28c0500: push   r14
    0x28c0502: push   rbx
    0x28c0503: push   rax
    0x28c0504: mov    rbx,rsi
    0x28c0507: mov    r14,rdi
    0x28c050a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28c050f: mov    esi,0x80
    0x28c0514: mov    rdi,r14
    0x28c0517: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28c051c: mov    rdi,rbx
    0x28c051f: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28c0524: cvtss2sd xmm0,xmm0
    0x28c0528: mov    edx,DWORD PTR [rbx+0x4]
    0x28c052b: mov    ecx,DWORD PTR [rbx+0x8]
    0x28c052e: mov    r8d,DWORD PTR [rbx+0xc]
    0x28c0532: mov    r9d,DWORD PTR [rbx+0x10]
    0x28c0536: lea    rsi,[rip+0x664314]        # 2f24851 <Serialization::CurrentVersion+0x169>
    0x28c053d: mov    al,0x1
    0x28c053f: mov    rdi,r14
    0x28c0542: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28c0547: mov    rax,r14
    0x28c054a: add    rsp,0x8
    0x28c054e: pop    rbx
    0x28c054f: pop    r14
    0x28c0551: ret
    0x28c0552: mov    rbx,rax
    0x28c0555: mov    rdi,r14
    0x28c0558: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28c055d: mov    rdi,rbx
    0x28c0560: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28c0500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::GeneratedPowerSource
// XP2 pending 0x28c0660
AutoVariableString c6::GeneratedPowerSource::toString() const {
    /* XP2 assembly
    0x28c0660: push   rbp
    0x28c0661: push   r15
    0x28c0663: push   r14
    0x28c0665: push   r12
    0x28c0667: push   rbx
    0x28c0668: sub    rsp,0x20
    0x28c066c: mov    rbx,rsi
    0x28c066f: mov    r14,rdi
    0x28c0672: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28c0677: mov    esi,0x100
    0x28c067c: mov    rdi,r14
    0x28c067f: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28c0684: mov    rdi,rbx
    0x28c0687: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28c068c: cvtss2sd xmm0,xmm0
    0x28c0690: movsd  QWORD PTR [rsp+0x18],xmm0
    0x28c0696: mov    r15d,DWORD PTR [rbx+0x4]
    0x28c069a: lea    rdi,[rbx+0x8]
    0x28c069e: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28c06a3: cvtss2sd xmm0,xmm0
    0x28c06a7: movsd  QWORD PTR [rsp+0x10],xmm0
    0x28c06ad: lea    rbp,[rbx+0x10]
    0x28c06b1: mov    rdi,rbp
    0x28c06b4: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x28c06b9: mov    r12d,eax
    0x28c06bc: mov    rdi,rbp
    0x28c06bf: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x28c06c4: mov    ebp,eax
    0x28c06c6: mov    r9d,DWORD PTR [rbx+0x18]
    0x28c06ca: mov    eax,DWORD PTR [rbx+0x1c]
    0x28c06cd: mov    DWORD PTR [rsp],eax
    0x28c06d0: lea    rsi,[rip+0x664247]        # 2f2491e <Serialization::CurrentVersion+0x236>
    0x28c06d7: mov    al,0x2
    0x28c06d9: mov    rdi,r14
    0x28c06dc: movsd  xmm0,QWORD PTR [rsp+0x18]
    0x28c06e2: mov    edx,r15d
    0x28c06e5: movsd  xmm1,QWORD PTR [rsp+0x10]
    0x28c06eb: mov    ecx,r12d
    0x28c06ee: mov    r8d,ebp
    0x28c06f1: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28c06f6: mov    rax,r14
    0x28c06f9: add    rsp,0x20
    0x28c06fd: pop    rbx
    0x28c06fe: pop    r12
    0x28c0700: pop    r14
    0x28c0702: pop    r15
    0x28c0704: pop    rbp
    0x28c0705: ret
    0x28c0706: mov    rbx,rax
    0x28c0709: mov    rdi,r14
    0x28c070c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28c0711: mov    rdi,rbx
    0x28c0714: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28c0660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Power
// XP2 pending 0x28b68f0
GameCore::City::Power & c6::CityPower::operator=(const GameCore::City::Power &) {
    /* XP2 assembly
    0x28b68f0: push   r14
    0x28b68f2: push   rbx
    0x28b68f3: push   rax
    0x28b68f4: mov    r14,rsi
    0x28b68f7: mov    rbx,rdi
    0x28b68fa: call   1fb69a0 <GameCore::ParentPtr<GameCore::City::Instance>::operator=(GameCore::ParentPtr<GameCore::City::Instance> const&)@plt>
    0x28b68ff: lea    rdi,[rbx+0x8]
    0x28b6903: lea    rsi,[r14+0x8]
    0x28b6907: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28b690c: lea    rdi,[rbx+0x10]
    0x28b6910: lea    rsi,[r14+0x10]
    0x28b6914: call   1f1c230 <eastl::vector<GameCore::City::FreePowerSource, eastl::allocator>::operator=(eastl::vector<GameCore::City::FreePowerSource, eastl::allocator> const&)@plt>
    0x28b6919: lea    rdi,[rbx+0x30]
    0x28b691d: lea    rsi,[r14+0x30]
    0x28b6921: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28b6926: lea    rdi,[rbx+0x38]
    0x28b692a: lea    rsi,[r14+0x38]
    0x28b692e: call   1ee7540 <eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator>::operator=(eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator> const&)@plt>
    0x28b6933: lea    rdi,[rbx+0x58]
    0x28b6937: lea    rsi,[r14+0x58]
    0x28b693b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28b6940: lea    rdi,[rbx+0x5c]
    0x28b6944: lea    rsi,[r14+0x5c]
    0x28b6948: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28b694d: lea    rdi,[rbx+0x60]
    0x28b6951: lea    rsi,[r14+0x60]
    0x28b6955: call   1eb5950 <eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator>::operator=(eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator> const&)@plt>
    0x28b695a: mov    rdi,rbx
    0x28b695d: sub    rdi,0xffffffffffffff80
    0x28b6961: mov    rsi,r14
    0x28b6964: sub    rsi,0xffffffffffffff80
    0x28b6968: call   1e94840 <eastl::vector<GameCore::City::GeneratedPowerSource, eastl::allocator>::operator=(eastl::vector<GameCore::City::GeneratedPowerSource, eastl::allocator> const&)@plt>
    0x28b696d: mov    rax,QWORD PTR [r14+0xa0]
    0x28b6974: mov    QWORD PTR [rbx+0xa0],rax
    0x28b697b: mov    eax,DWORD PTR [r14+0xa8]
    0x28b6982: mov    DWORD PTR [rbx+0xa8],eax
    0x28b6988: mov    rax,rbx
    0x28b698b: add    rsp,0x8
    0x28b698f: pop    rbx
    0x28b6990: pop    r14
    0x28b6992: ret
    */
    throw "TODO: reconstruct 0x28b68f0";
}
// XP2 pending 0x28be660
c6::CityPower::~CityPower() {
    /* XP2 assembly
    0x28be660: push   rbx
    0x28be661: mov    rbx,rdi
    0x28be664: sub    rdi,0xffffffffffffff80
    0x28be668: call   1e79100 <eastl::vector<GameCore::City::GeneratedPowerSource, eastl::allocator>::~vector()@plt>
    0x28be66d: lea    rdi,[rbx+0x60]
    0x28be671: call   1ede6d0 <eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator>::~vector()@plt>
    0x28be676: lea    rdi,[rbx+0x38]
    0x28be67a: call   1e8ef70 <eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator>::~vector()@plt>
    0x28be67f: lea    rdi,[rbx+0x10]
    0x28be683: call   1e99aa0 <eastl::vector<GameCore::City::FreePowerSource, eastl::allocator>::~vector()@plt>
    0x28be688: mov    rdi,rbx
    0x28be68b: pop    rbx
    0x28be68c: jmp    1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    */
    throw "TODO: reconstruct 0x28be660";
}
// XP2 pending 0x28bed00
GameCore::FixedPoint c6::CityPower::GetFreePowerAtPlot(GameCore::PlotCoord kLocation) const {
    /* XP2 assembly
    0x28bed00: push   rbp
    0x28bed01: push   r15
    0x28bed03: push   r14
    0x28bed05: push   r13
    0x28bed07: push   r12
    0x28bed09: push   rbx
    0x28bed0a: sub    rsp,0x28
    0x28bed0e: mov    r12,rdx
    0x28bed11: mov    r15,rsi
    0x28bed14: mov    rbx,rdi
    0x28bed17: mov    rdi,r15
    0x28bed1a: call   1f0c020 <GameCore::City::Power::GetModifiedFreePower() const@plt>
    0x28bed1f: test   eax,eax
    0x28bed21: jle    28bedb8
    0x28bed27: mov    QWORD PTR [rsp+0x8],rbx
    0x28bed2c: lea    r13,[r15+0x10]
    0x28bed30: mov    rdi,r13
    0x28bed33: call   1e363c0 <eastl::vector<GameCore::City::FreePowerSource, eastl::allocator>::begin() const@plt>
    0x28bed38: mov    rbx,rax
    0x28bed3b: mov    rdi,r13
    0x28bed3e: call   1ed9690 <eastl::vector<GameCore::City::FreePowerSource, eastl::allocator>::end() const@plt>
    0x28bed43: mov    rbp,rax
    0x28bed46: lea    r14,[rsp+0x20]
    0x28bed4b: mov    rdi,r14
    0x28bed4e: mov    rsi,r12
    0x28bed51: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x28bed56: mov    rdi,rbx
    0x28bed59: mov    rsi,rbp
    0x28bed5c: mov    rdx,r14
    0x28bed5f: call   28bedf0 <GameCore::City::FreePowerSource const* eastl::find_if<GameCore::City::FreePowerSource const*, GameCore::City::Power::GetFreePowerAtPlot(GameCore::PlotCoord) const::$_0>(GameCore::City::FreePowerSource const*, GameCore::City::FreePowerSource const*, GameCore::City::Power::GetFreePowerAtPlot(GameCore::PlotCoord) const::$_0)>
    0x28bed64: mov    rbx,rax
    0x28bed67: test   rbx,rbx
    0x28bed6a: je     28bedc7
    0x28bed6c: mov    rdi,r13
    0x28bed6f: call   1ed9690 <eastl::vector<GameCore::City::FreePowerSource, eastl::allocator>::end() const@plt>
    0x28bed74: cmp    rbx,rax
    0x28bed77: je     28bedc7
    0x28bed79: lea    r14,[rsp+0x18]
    0x28bed7e: mov    rdi,r14
    0x28bed81: mov    rsi,rbx
    0x28bed84: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28bed89: mov    rdi,r15
    0x28bed8c: call   1f0c020 <GameCore::City::Power::GetModifiedFreePower() const@plt>
    0x28bed91: lea    esi,[rax+0x64]
    0x28bed94: lea    rbx,[rsp+0x10]
    0x28bed99: mov    rdi,rbx
    0x28bed9c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28beda1: xor    ecx,ecx
    0x28beda3: mov    rbp,QWORD PTR [rsp+0x8]
    0x28beda8: mov    rdi,rbp
    0x28bedab: mov    rsi,r14
    0x28bedae: mov    rdx,rbx
    0x28bedb1: call   1e7c870 <FixedPointT<8u>::ScaleByPercentage(FixedPointT<8u> const&, bool*) const@plt>
    0x28bedb6: jmp    28bedd6
    0x28bedb8: xor    esi,esi
    0x28bedba: mov    rdi,rbx
    0x28bedbd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28bedc2: mov    rax,rbx
    0x28bedc5: jmp    28bedd9
    0x28bedc7: xor    esi,esi
    0x28bedc9: mov    rbp,QWORD PTR [rsp+0x8]
    0x28bedce: mov    rdi,rbp
    0x28bedd1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28bedd6: mov    rax,rbp
    0x28bedd9: add    rsp,0x28
    0x28beddd: pop    rbx
    0x28bedde: pop    r12
    0x28bede0: pop    r13
    0x28bede2: pop    r14
    0x28bede4: pop    r15
    0x28bede6: pop    rbp
    0x28bede7: ret
    */
    throw "TODO: reconstruct 0x28bed00";
}
// XP2 pending 0x271d3a0
const GameCore::City::FreePowerSourceList & c6::CityPower::GetFreePowerSources() const {
    /* XP2 assembly
    0x271d3a0: lea    rax,[rdi+0x10]
    0x271d3a4: ret
    */
    throw "TODO: reconstruct 0x271d3a0";
}
// XP2 pending 0x271d440
const GameCore::City::TemporaryPowerSourceList & c6::CityPower::GetTemporaryPowerSources() const {
    /* XP2 assembly
    0x271d440: lea    rax,[rdi+0x38]
    0x271d444: ret
    */
    throw "TODO: reconstruct 0x271d440";
}
// XP2 pending 0x271d4e0
const GameCore::City::RequiredPowerSourceList & c6::CityPower::GetRequiredPowerSources() const {
    /* XP2 assembly
    0x271d4e0: lea    rax,[rdi+0x60]
    0x271d4e4: ret
    */
    throw "TODO: reconstruct 0x271d4e0";
}
// XP2 pending 0x271d570
const GameCore::City::GeneratedPowerSourceList & c6::CityPower::GetGeneratedPowerSources() const {
    /* XP2 assembly
    0x271d570: sub    rdi,0xffffffffffffff80
    0x271d574: mov    rax,rdi
    0x271d577: ret
    */
    throw "TODO: reconstruct 0x271d570";
}
// XP2 pending 0x28bf750
AutoVariableString c6::CityPower::toString() const {
    /* XP2 assembly
    0x28bf750: push   r14
    0x28bf752: push   rbx
    0x28bf753: sub    rsp,0x18
    0x28bf757: mov    rbx,rsi
    0x28bf75a: mov    r14,rdi
    0x28bf75d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28bf762: mov    esi,0x100
    0x28bf767: mov    rdi,r14
    0x28bf76a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28bf76f: lea    rdi,[rbx+0x8]
    0x28bf773: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28bf778: cvtss2sd xmm0,xmm0
    0x28bf77c: movsd  QWORD PTR [rsp+0x10],xmm0
    0x28bf782: lea    rdi,[rbx+0x30]
    0x28bf786: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28bf78b: cvtss2sd xmm0,xmm0
    0x28bf78f: movsd  QWORD PTR [rsp+0x8],xmm0
    0x28bf795: lea    rdi,[rbx+0x58]
    0x28bf799: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28bf79e: cvtss2sd xmm0,xmm0
    0x28bf7a2: movsd  QWORD PTR [rsp],xmm0
    0x28bf7a7: lea    rdi,[rbx+0x5c]
    0x28bf7ab: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28bf7b0: cvtss2sd xmm3,xmm0
    0x28bf7b4: movzx  edx,BYTE PTR [rbx+0xa0]
    0x28bf7bb: mov    ecx,DWORD PTR [rbx+0xa4]
    0x28bf7c1: lea    rsi,[rip+0x664f74]        # 2f2473c <Serialization::CurrentVersion+0x54>
    0x28bf7c8: mov    al,0x4
    0x28bf7ca: mov    rdi,r14
    0x28bf7cd: movsd  xmm0,QWORD PTR [rsp+0x10]
    0x28bf7d3: movsd  xmm1,QWORD PTR [rsp+0x8]
    0x28bf7d9: movsd  xmm2,QWORD PTR [rsp]
    0x28bf7de: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28bf7e3: lea    rsi,[rip+0x664ffd]        # 2f247e7 <Serialization::CurrentVersion+0xff>
    0x28bf7ea: mov    rdi,r14
    0x28bf7ed: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x28bf7f2: lea    rsi,[rbx+0x10]
    0x28bf7f6: mov    rdi,r14
    0x28bf7f9: call   1eb39a0 <AutoVariableString& operator<< <GameCore::City::FreePowerSource, eastl::allocator>(AutoVariableString&, eastl::vector<GameCore::City::FreePowerSource, eastl::allocator> const&)@plt>
    0x28bf7fe: lea    rsi,[rip+0x664ff9]        # 2f247fe <Serialization::CurrentVersion+0x116>
    0x28bf805: mov    rdi,r14
    0x28bf808: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x28bf80d: lea    rsi,[rbx+0x38]
    0x28bf811: mov    rdi,r14
    0x28bf814: call   1e665b0 <AutoVariableString& operator<< <GameCore::City::TemporaryPowerSource, eastl::allocator>(AutoVariableString&, eastl::vector<GameCore::City::TemporaryPowerSource, eastl::allocator> const&)@plt>
    0x28bf819: lea    rsi,[rip+0x664ffa]        # 2f2481a <Serialization::CurrentVersion+0x132>
    0x28bf820: mov    rdi,r14
    0x28bf823: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x28bf828: lea    rsi,[rbx+0x60]
    0x28bf82c: mov    rdi,r14
    0x28bf82f: call   1dfebd0 <AutoVariableString& operator<< <GameCore::City::RequiredPowerSource, eastl::allocator>(AutoVariableString&, eastl::vector<GameCore::City::RequiredPowerSource, eastl::allocator> const&)@plt>
    0x28bf834: lea    rsi,[rip+0x664ffa]        # 2f24835 <Serialization::CurrentVersion+0x14d>
    0x28bf83b: mov    rdi,r14
    0x28bf83e: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x28bf843: sub    rbx,0xffffffffffffff80
    0x28bf847: mov    rdi,r14
    0x28bf84a: mov    rsi,rbx
    0x28bf84d: call   1f970d0 <AutoVariableString& operator<< <GameCore::City::GeneratedPowerSource, eastl::allocator>(AutoVariableString&, eastl::vector<GameCore::City::GeneratedPowerSource, eastl::allocator> const&)@plt>
    0x28bf852: mov    rax,r14
    0x28bf855: add    rsp,0x18
    0x28bf859: pop    rbx
    0x28bf85a: pop    r14
    0x28bf85c: ret
    0x28bf85d: mov    rbx,rax
    0x28bf860: mov    rdi,r14
    0x28bf863: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28bf868: mov    rdi,rbx
    0x28bf86b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28bf750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::RequiredPowerSource
// XP2 pending 0x28b7570
GameCore::City::RequiredPowerSource & c6::RequiredPowerSource::operator=(const GameCore::City::RequiredPowerSource &) {
    /* XP2 assembly
    0x28b7570: push   r14
    0x28b7572: push   rbx
    0x28b7573: push   rax
    0x28b7574: mov    r14,rsi
    0x28b7577: mov    rbx,rdi
    0x28b757a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28b757f: mov    rax,QWORD PTR [r14+0x4]
    0x28b7583: mov    QWORD PTR [rbx+0x4],rax
    0x28b7587: mov    rax,rbx
    0x28b758a: add    rsp,0x8
    0x28b758e: pop    rbx
    0x28b758f: pop    r14
    0x28b7591: ret
    */
    throw "TODO: reconstruct 0x28b7570";
}
// XP2 pending 0x28b7690
c6::RequiredPowerSource::RequiredPowerSource(const GameCore::City::RequiredPowerSource &) {
    /* XP2 assembly
    0x28b7690: push   r14
    0x28b7692: push   rbx
    0x28b7693: push   rax
    0x28b7694: mov    rbx,rsi
    0x28b7697: mov    r14,rdi
    0x28b769a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28b769f: mov    rax,QWORD PTR [rbx+0x4]
    0x28b76a3: mov    QWORD PTR [r14+0x4],rax
    0x28b76a7: add    rsp,0x8
    0x28b76ab: pop    rbx
    0x28b76ac: pop    r14
    0x28b76ae: ret
    */
    throw "TODO: reconstruct 0x28b7690";
}
// XP2 pending 0x28c15d0
c6::RequiredPowerSource::RequiredPowerSource(GameCore::City::RequiredPowerSource &&) {
    /* XP2 assembly
    0x28c15d0: push   r14
    0x28c15d2: push   rbx
    0x28c15d3: push   rax
    0x28c15d4: mov    rbx,rsi
    0x28c15d7: mov    r14,rdi
    0x28c15da: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28c15df: mov    rax,QWORD PTR [rbx+0x4]
    0x28c15e3: mov    QWORD PTR [r14+0x4],rax
    0x28c15e7: add    rsp,0x8
    0x28c15eb: pop    rbx
    0x28c15ec: pop    r14
    0x28c15ee: ret
    */
    throw "TODO: reconstruct 0x28c15d0";
}
// XP2 pending 0x28c1760
GameCore::City::RequiredPowerSource & c6::RequiredPowerSource::operator=(GameCore::City::RequiredPowerSource &&) {
    /* XP2 assembly
    0x28c1760: push   r14
    0x28c1762: push   rbx
    0x28c1763: push   rax
    0x28c1764: mov    r14,rsi
    0x28c1767: mov    rbx,rdi
    0x28c176a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28c176f: mov    rax,QWORD PTR [r14+0x4]
    0x28c1773: mov    QWORD PTR [rbx+0x4],rax
    0x28c1777: mov    rax,rbx
    0x28c177a: add    rsp,0x8
    0x28c177e: pop    rbx
    0x28c177f: pop    r14
    0x28c1781: ret
    */
    throw "TODO: reconstruct 0x28c1760";
}
// XP2 pending 0x28c15f0
c6::RequiredPowerSource::RequiredPowerSource() {
    /* XP2 assembly
    0x28c15f0: push   r14
    0x28c15f2: push   rbx
    0x28c15f3: push   rax
    0x28c15f4: mov    rbx,rdi
    0x28c15f7: mov    r14,rsp
    0x28c15fa: xor    esi,esi
    0x28c15fc: mov    rdi,r14
    0x28c15ff: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28c1604: mov    edx,0xffffffff
    0x28c1609: mov    ecx,0xffffffff
    0x28c160e: mov    rdi,rbx
    0x28c1611: mov    rsi,r14
    0x28c1614: call   1e168e0 <GameCore::City::RequiredPowerSource::RequiredPowerSource(FixedPointT<8u>, GameCore::BuildingTypes, GameCore::ProjectTypes)@plt>
    0x28c1619: add    rsp,0x8
    0x28c161d: pop    rbx
    0x28c161e: pop    r14
    0x28c1620: ret
    */
    throw "TODO: reconstruct 0x28c15f0";
}
// XP2 pending 0x28c0600
AutoVariableString c6::RequiredPowerSource::toString() const {
    /* XP2 assembly
    0x28c0600: push   r14
    0x28c0602: push   rbx
    0x28c0603: push   rax
    0x28c0604: mov    rbx,rsi
    0x28c0607: mov    r14,rdi
    0x28c060a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28c060f: mov    esi,0x80
    0x28c0614: mov    rdi,r14
    0x28c0617: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28c061c: mov    rdi,rbx
    0x28c061f: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28c0624: cvtss2sd xmm0,xmm0
    0x28c0628: mov    edx,DWORD PTR [rbx+0x4]
    0x28c062b: mov    ecx,DWORD PTR [rbx+0x8]
    0x28c062e: lea    rsi,[rip+0x6642b1]        # 2f248e6 <Serialization::CurrentVersion+0x1fe>
    0x28c0635: mov    al,0x1
    0x28c0637: mov    rdi,r14
    0x28c063a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28c063f: mov    rax,r14
    0x28c0642: add    rsp,0x8
    0x28c0646: pop    rbx
    0x28c0647: pop    r14
    0x28c0649: ret
    0x28c064a: mov    rbx,rax
    0x28c064d: mov    rdi,r14
    0x28c0650: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28c0655: mov    rdi,rbx
    0x28c0658: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28c0600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::TemporaryPowerSource
// XP2 pending 0x28b7250
GameCore::City::TemporaryPowerSource & c6::TemporaryPowerSource::operator=(const GameCore::City::TemporaryPowerSource &) {
    /* XP2 assembly
    0x28b7250: push   r14
    0x28b7252: push   rbx
    0x28b7253: push   rax
    0x28b7254: mov    rbx,rsi
    0x28b7257: mov    r14,rdi
    0x28b725a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28b725f: mov    eax,DWORD PTR [rbx+0x4]
    0x28b7262: mov    DWORD PTR [r14+0x4],eax
    0x28b7266: lea    rdi,[r14+0x8]
    0x28b726a: add    rbx,0x8
    0x28b726e: mov    rsi,rbx
    0x28b7271: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x28b7276: mov    rax,r14
    0x28b7279: add    rsp,0x8
    0x28b727d: pop    rbx
    0x28b727e: pop    r14
    0x28b7280: ret
    */
    throw "TODO: reconstruct 0x28b7250";
}
// XP2 pending 0x28b7380
c6::TemporaryPowerSource::TemporaryPowerSource(const GameCore::City::TemporaryPowerSource &) {
    /* XP2 assembly
    0x28b7380: push   r14
    0x28b7382: push   rbx
    0x28b7383: push   rax
    0x28b7384: mov    r14,rsi
    0x28b7387: mov    rbx,rdi
    0x28b738a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28b738f: mov    eax,DWORD PTR [r14+0x4]
    0x28b7393: mov    DWORD PTR [rbx+0x4],eax
    0x28b7396: add    rbx,0x8
    0x28b739a: add    r14,0x8
    0x28b739e: mov    rdi,rbx
    0x28b73a1: mov    rsi,r14
    0x28b73a4: add    rsp,0x8
    0x28b73a8: pop    rbx
    0x28b73a9: pop    r14
    0x28b73ab: jmp    1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    */
    throw "TODO: reconstruct 0x28b7380";
}
// XP2 pending 0x28c10a0
c6::TemporaryPowerSource::TemporaryPowerSource(GameCore::City::TemporaryPowerSource &&) {
    /* XP2 assembly
    0x28c10a0: push   r14
    0x28c10a2: push   rbx
    0x28c10a3: push   rax
    0x28c10a4: mov    r14,rsi
    0x28c10a7: mov    rbx,rdi
    0x28c10aa: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28c10af: mov    eax,DWORD PTR [r14+0x4]
    0x28c10b3: mov    DWORD PTR [rbx+0x4],eax
    0x28c10b6: add    rbx,0x8
    0x28c10ba: add    r14,0x8
    0x28c10be: mov    rdi,rbx
    0x28c10c1: mov    rsi,r14
    0x28c10c4: add    rsp,0x8
    0x28c10c8: pop    rbx
    0x28c10c9: pop    r14
    0x28c10cb: jmp    1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    */
    throw "TODO: reconstruct 0x28c10a0";
}
// XP2 pending 0x28c1240
GameCore::City::TemporaryPowerSource & c6::TemporaryPowerSource::operator=(GameCore::City::TemporaryPowerSource &&) {
    /* XP2 assembly
    0x28c1240: push   r14
    0x28c1242: push   rbx
    0x28c1243: push   rax
    0x28c1244: mov    rbx,rsi
    0x28c1247: mov    r14,rdi
    0x28c124a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28c124f: mov    eax,DWORD PTR [rbx+0x4]
    0x28c1252: mov    DWORD PTR [r14+0x4],eax
    0x28c1256: lea    rdi,[r14+0x8]
    0x28c125a: add    rbx,0x8
    0x28c125e: mov    rsi,rbx
    0x28c1261: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x28c1266: mov    rax,r14
    0x28c1269: add    rsp,0x8
    0x28c126d: pop    rbx
    0x28c126e: pop    r14
    0x28c1270: ret
    */
    throw "TODO: reconstruct 0x28c1240";
}
// XP2 pending 0x28c0570
AutoVariableString c6::TemporaryPowerSource::toString() const {
    /* XP2 assembly
    0x28c0570: push   rbp
    0x28c0571: push   r15
    0x28c0573: push   r14
    0x28c0575: push   rbx
    0x28c0576: push   rax
    0x28c0577: mov    rbx,rsi
    0x28c057a: mov    r14,rdi
    0x28c057d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28c0582: mov    esi,0x80
    0x28c0587: mov    rdi,r14
    0x28c058a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28c058f: mov    rdi,rbx
    0x28c0592: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28c0597: cvtss2sd xmm0,xmm0
    0x28c059b: movsd  QWORD PTR [rsp],xmm0
    0x28c05a0: mov    r15d,DWORD PTR [rbx+0x4]
    0x28c05a4: add    rbx,0x8
    0x28c05a8: mov    rdi,rbx
    0x28c05ab: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x28c05b0: mov    ebp,eax
    0x28c05b2: mov    rdi,rbx
    0x28c05b5: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x28c05ba: mov    ebx,eax
    0x28c05bc: lea    rsi,[rip+0x6642d4]        # 2f24897 <Serialization::CurrentVersion+0x1af>
    0x28c05c3: mov    al,0x1
    0x28c05c5: mov    rdi,r14
    0x28c05c8: movsd  xmm0,QWORD PTR [rsp]
    0x28c05cd: mov    edx,r15d
    0x28c05d0: mov    ecx,ebp
    0x28c05d2: mov    r8d,ebx
    0x28c05d5: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28c05da: mov    rax,r14
    0x28c05dd: add    rsp,0x8
    0x28c05e1: pop    rbx
    0x28c05e2: pop    r14
    0x28c05e4: pop    r15
    0x28c05e6: pop    rbp
    0x28c05e7: ret
    0x28c05e8: mov    rbx,rax
    0x28c05eb: mov    rdi,r14
    0x28c05ee: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28c05f3: mov    rdi,rbx
    0x28c05f6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28c0570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::TurnManager
// XP2 pending 0x28c8f10
c6::CityTurnManager::CityTurnManager() {
    /* XP2 assembly
    0x28c8f10: ret
    */
    throw "TODO: reconstruct 0x28c8f10";
}
// XP2 pending 0x28c8f20
c6::CityTurnManager::~CityTurnManager() {
    /* XP2 assembly
    0x28c8f20: ret
    */
    throw "TODO: reconstruct 0x28c8f20";
}
// XP2 pending 0x28c8fe0
void c6::CityTurnManager::DoTurn() {
    /* XP2 assembly
    0x28c8fe0: ret
    */
    throw "TODO: reconstruct 0x28c8fe0";
}
// XP2 pending 0x28c8ff0
void c6::CityTurnManager::DoTurnDeactivate() {
    /* XP2 assembly
    0x28c8ff0: push   rax
    0x28c8ff1: mov    rdi,QWORD PTR [rdi]
    0x28c8ff4: test   rdi,rdi
    0x28c8ff7: je     28c9007
    0x28c8ff9: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x28c8ffe: mov    rdi,rax
    0x28c9001: pop    rax
    0x28c9002: jmp    1e1b110 <GameCore::City::BuildQueue::DoTurnDeactivate()@plt>
    0x28c9007: pop    rax
    0x28c9008: ret
    */
    throw "TODO: reconstruct 0x28c8ff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::District::Combat
// XP2 pending 0x2921270
c6::DistrictCombat::DistrictCombat() {
    /* XP2 assembly
    0x2921270: jmp    1e2a1f0 <GameCore::ParentPtr<GameCore::District::Instance>::ParentPtr()@plt>
    */
    throw "TODO: reconstruct 0x2921270";
}
// XP2 pending 0x2921280
c6::DistrictCombat::~DistrictCombat() {
    /* XP2 assembly
    0x2921280: jmp    1ebb4b0 <GameCore::ParentPtr<GameCore::District::Instance>::~ParentPtr()@plt>
    */
    throw "TODO: reconstruct 0x2921280";
}
#endif // XP2 scaffold

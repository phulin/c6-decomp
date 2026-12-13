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
    throw "TODO: reconstruct 0x28adcb0";
}
// XP2 pending 0x28ae750
c6::CityCombat::~CityCombat() {
    throw "TODO: reconstruct 0x28ae750";
}
// XP2 pending 0x28ae770
GameCore::City::Combat & c6::CityCombat::operator=(GameCore::City::Combat &&) {
    throw "TODO: reconstruct 0x28ae770";
}
// XP2 pending 0x2872030
AutoVariableString c6::CityCombat::toString() const {
    throw "TODO: reconstruct 0x2872030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Culture
// XP2 pending 0x2882430
AutoVariableString GameCore::City::Culture::toString() const {
    throw "TODO: reconstruct 0x2882430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::FreePowerSource
// XP2 pending 0x28b6f50
GameCore::City::FreePowerSource & c6::FreePowerSource::operator=(const GameCore::City::FreePowerSource &) {
    throw "TODO: reconstruct 0x28b6f50";
}
// XP2 pending 0x28b7070
c6::FreePowerSource::FreePowerSource(const GameCore::City::FreePowerSource &) {
    throw "TODO: reconstruct 0x28b7070";
}
// XP2 pending 0x28c0bd0
c6::FreePowerSource::FreePowerSource(GameCore::City::FreePowerSource &&) {
    throw "TODO: reconstruct 0x28c0bd0";
}
// XP2 pending 0x28c0c20
GameCore::City::FreePowerSource & c6::FreePowerSource::operator=(GameCore::City::FreePowerSource &&) {
    throw "TODO: reconstruct 0x28c0c20";
}
// XP2 pending 0x28c0a60
c6::FreePowerSource::FreePowerSource() {
    throw "TODO: reconstruct 0x28c0a60";
}
// XP2 pending 0x28c0500
AutoVariableString c6::FreePowerSource::toString() const {
    throw "TODO: reconstruct 0x28c0500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::GeneratedPowerSource
// XP2 pending 0x28b7850
GameCore::City::GeneratedPowerSource & c6::GeneratedPowerSource::operator=(const GameCore::City::GeneratedPowerSource &) {
    throw "TODO: reconstruct 0x28b7850";
}
// XP2 pending 0x28b7990
c6::GeneratedPowerSource::GeneratedPowerSource(const GameCore::City::GeneratedPowerSource &) {
    throw "TODO: reconstruct 0x28b7990";
}
// XP2 pending 0x28c1ad0
c6::GeneratedPowerSource::GeneratedPowerSource(GameCore::City::GeneratedPowerSource &&) {
    throw "TODO: reconstruct 0x28c1ad0";
}
// XP2 pending 0x28c1cb0
GameCore::City::GeneratedPowerSource & c6::GeneratedPowerSource::operator=(GameCore::City::GeneratedPowerSource &&) {
    throw "TODO: reconstruct 0x28c1cb0";
}
// XP2 pending 0x28c1b20
c6::GeneratedPowerSource::GeneratedPowerSource() {
    throw "TODO: reconstruct 0x28c1b20";
}
// XP2 pending 0x28c0660
AutoVariableString c6::GeneratedPowerSource::toString() const {
    throw "TODO: reconstruct 0x28c0660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Power
// XP2 pending 0x28b68f0
GameCore::City::Power & c6::CityPower::operator=(const GameCore::City::Power &) {
    throw "TODO: reconstruct 0x28b68f0";
}
// XP2 pending 0x28be590
c6::CityPower::CityPower() {
    throw "TODO: reconstruct 0x28be590";
}
// XP2 pending 0x28be660
c6::CityPower::~CityPower() {
    throw "TODO: reconstruct 0x28be660";
}
// XP2 pending 0x28bed00
GameCore::FixedPoint c6::CityPower::GetFreePowerAtPlot(GameCore::PlotCoord kLocation) const {
    throw "TODO: reconstruct 0x28bed00";
}
// XP2 pending 0x271d3a0
const GameCore::City::FreePowerSourceList & c6::CityPower::GetFreePowerSources() const {
    throw "TODO: reconstruct 0x271d3a0";
}
// XP2 pending 0x271d440
const GameCore::City::TemporaryPowerSourceList & c6::CityPower::GetTemporaryPowerSources() const {
    throw "TODO: reconstruct 0x271d440";
}
// XP2 pending 0x271d4e0
const GameCore::City::RequiredPowerSourceList & c6::CityPower::GetRequiredPowerSources() const {
    throw "TODO: reconstruct 0x271d4e0";
}
// XP2 pending 0x271d570
const GameCore::City::GeneratedPowerSourceList & c6::CityPower::GetGeneratedPowerSources() const {
    throw "TODO: reconstruct 0x271d570";
}
// XP2 pending 0x28bf750
AutoVariableString c6::CityPower::toString() const {
    throw "TODO: reconstruct 0x28bf750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::RequiredPowerSource
// XP2 pending 0x28b7570
GameCore::City::RequiredPowerSource & c6::RequiredPowerSource::operator=(const GameCore::City::RequiredPowerSource &) {
    throw "TODO: reconstruct 0x28b7570";
}
// XP2 pending 0x28b7690
c6::RequiredPowerSource::RequiredPowerSource(const GameCore::City::RequiredPowerSource &) {
    throw "TODO: reconstruct 0x28b7690";
}
// XP2 pending 0x28c15d0
c6::RequiredPowerSource::RequiredPowerSource(GameCore::City::RequiredPowerSource &&) {
    throw "TODO: reconstruct 0x28c15d0";
}
// XP2 pending 0x28c1760
GameCore::City::RequiredPowerSource & c6::RequiredPowerSource::operator=(GameCore::City::RequiredPowerSource &&) {
    throw "TODO: reconstruct 0x28c1760";
}
// XP2 pending 0x28c15f0
c6::RequiredPowerSource::RequiredPowerSource() {
    throw "TODO: reconstruct 0x28c15f0";
}
// XP2 pending 0x28c0600
AutoVariableString c6::RequiredPowerSource::toString() const {
    throw "TODO: reconstruct 0x28c0600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::TemporaryPowerSource
// XP2 pending 0x28b7250
GameCore::City::TemporaryPowerSource & c6::TemporaryPowerSource::operator=(const GameCore::City::TemporaryPowerSource &) {
    throw "TODO: reconstruct 0x28b7250";
}
// XP2 pending 0x28b7380
c6::TemporaryPowerSource::TemporaryPowerSource(const GameCore::City::TemporaryPowerSource &) {
    throw "TODO: reconstruct 0x28b7380";
}
// XP2 pending 0x28c10a0
c6::TemporaryPowerSource::TemporaryPowerSource(GameCore::City::TemporaryPowerSource &&) {
    throw "TODO: reconstruct 0x28c10a0";
}
// XP2 pending 0x28c1240
GameCore::City::TemporaryPowerSource & c6::TemporaryPowerSource::operator=(GameCore::City::TemporaryPowerSource &&) {
    throw "TODO: reconstruct 0x28c1240";
}
// XP2 pending 0x28c10d0
c6::TemporaryPowerSource::TemporaryPowerSource() {
    throw "TODO: reconstruct 0x28c10d0";
}
// XP2 pending 0x28c0570
AutoVariableString c6::TemporaryPowerSource::toString() const {
    throw "TODO: reconstruct 0x28c0570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::TurnManager
// XP2 pending 0x28c8f10
c6::CityTurnManager::CityTurnManager() {
    throw "TODO: reconstruct 0x28c8f10";
}
// XP2 pending 0x28c8f20
c6::CityTurnManager::~CityTurnManager() {
    throw "TODO: reconstruct 0x28c8f20";
}
// XP2 pending 0x28c8fe0
void c6::CityTurnManager::DoTurn() {
    throw "TODO: reconstruct 0x28c8fe0";
}
// XP2 pending 0x28c8ff0
void c6::CityTurnManager::DoTurnDeactivate() {
    throw "TODO: reconstruct 0x28c8ff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::District::Combat
// XP2 pending 0x2921270
c6::DistrictCombat::DistrictCombat() {
    throw "TODO: reconstruct 0x2921270";
}
// XP2 pending 0x2921280
c6::DistrictCombat::~DistrictCombat() {
    throw "TODO: reconstruct 0x2921280";
}
#endif // XP2 scaffold

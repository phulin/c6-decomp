#include "c6/stats.hpp"
#include "c6/found_city.hpp"
#include "c6/tourism.hpp"
#include "c6/relics.hpp"
#include "c6/game_stats.hpp"
#include "c6/player_events.hpp"
#include "c6/ranged_operations.hpp"
#include "c6/score.hpp"
#include "c6/starting_grants.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::stats {
namespace {
using Wide = std::int64_t;
using Formation = combat::MilitaryFormation;
constexpr Int sea = 0, air = 1, land = 2;

Int add(Int a, Int b) { return static_cast<Int>(Wide{a} + b); }
Int subtract(Int a, Int b) { return static_cast<Int>(Wide{a} - b); }
Int whole(Int value) { return static_cast<Int>(Wide{value} * 256); }

template<class T>
T& required(T* component) {
    if (!component) throw std::logic_error("unbound player statistics component");
    return *component;
}

Int sum_yields(const Stats& stats, auto query) {
    Int sum = 0;
    for (const auto* city : stats.cities) {
        for (std::size_t i = 0; i < stats.yield_count; ++i) {
            sum = add(sum, std::invoke(query, *city, static_cast<Int>(i)));
        }
    }
    return sum;
}

Int combat_count(const Stats& stats, Int domain, std::optional<Formation> formation = {}) {
    Int count = 0;
    for (const auto& unit : stats.units) {
        if (domain != -1 && unit.domain != domain) continue;
        if (unit.melee.GetCombat(false) <= 0 && unit.GetRangedCombat() <= 0 &&
            unit.GetBombardCombat() <= 0) continue;
        if (!unit.melee.delayed_death && (!formation || unit.melee.formation == *formation)) ++count;
    }
    return count;
}

void record_strength(Stats& stats, const Unit& unit) {
    if (!stats.IsUnitAffectMaxStrengthStats(unit.type)) return;
    auto& owner = required(stats.player);
    owner.UpdateMaxMeleeStrengthTrained(unit.melee.GetCombat(false));
    owner.UpdateMaxRangedStrengthTrained(unit.GetRangedCombat());
    stats.UpdateMaxBombardStrengthTrained(unit.GetBombardCombat());
}

Int best_unit(const Stats& stats, const Training& training, auto matches) {
    Int best = -1, strength = 0;
    for (std::size_t i = 0; i < stats.definitions.size(); ++i) {
        const auto& def = stats.definitions[i];
        const auto type = static_cast<Int>(i);
        if (!training.can_ever_train(type) || def.must_purchase || !matches(def)) continue;
        if (def.tech != -1 && !required(stats.player).techs.HasTech(training.techs, def.tech)) continue;
        if (def.civic != -1 && !required(stats.player).culture.HasCivic(training.culture, def.civic)) continue;
        const auto candidate = std::max(def.combat, def.ranged);
        if (candidate >= strength) {
            best = type;
            strength = candidate;
        }
    }
    return best;
}

bool met_other(const Stats& stats, Int other) {
    return other != stats.congress.id && stats.congress.met.contains(other);
}
} // namespace

// Linux XP2 RVA 0x2a1bda0
void GameStats::Initialize(initialization::GameSignals& signals, std::size_t units, std::size_t count) {
    archive_id = NotificationTarget{-1, 0xa, 0}.GetBits();
    if (unsubscribe) unsubscribe();
    unsubscribe = signals.building_constructed.Subscribe(
        [this](auto*, Int type, Int plot, bool built) { buildings.OnBuildingConstructed(type, plot, built); });
    unit_count = units;
    building_count = count;
    Reset();
}

// Linux XP2 RVA 0x2a1beb0
void GameStats::Uninitialize() {
    archive_id = UINT32_MAX;
    if (unsubscribe) unsubscribe();
    unsubscribe = {};
}

// Linux XP2 RVA 0x2a1bee0
void GameStats::Reset() {
    constructed.assign(unit_count, 0);
    buildings.counts.assign(building_count, 0);
    buildings.fallback = 0;
    alliances = 0;
    emergency_alliances = 0;
    free_cities = 0;
    smallest = 0;
    largest = 0;
    average = 0;
    killed = 0;
}

// Linux XP2 RVA 0x2a1c010
void GameStats::DoTurn() {}

// Linux XP2 RVA 0x2a1c020
void GameStats::UnitConstructed(const initialization::StartingUnit* unit) {
    if (unit) IncrementNumUnitsConstructed(unit->GetType());
}

// Linux XP2 RVA 0x2a1c040
void GameStats::IncrementNumUnitsConstructed(Int type) {
    if (static_cast<std::size_t>(type) >= unit_count) return;
    auto& count = constructed.at(type);
    count = add(count, 1);
}

// Linux XP2 RVA 0x29c7510
GameStats::Int GameStats::GetNumUnitsConstructed(Int type) const {
    return constructed.at(type);
}

// Linux XP2 RVA 0x2a1c080
void GameStats::OnCombatOccuredBeforeSignal(const ranged_operations::Results& result) {
    const auto delayed = [&](ranged_operations::Slot slot) {
        const auto* unit = result.GetUnit(slot);
        return unit && unit->orders.operations.IsDelayedDeath();
    };
    if (delayed(ranged_operations::Slot::attacker) || delayed(ranged_operations::Slot::defender))
        killed = add(killed, 1);
}

// Linux XP2 RVA 0x241f0f0
GameStats::Int GameStats::GetNumUnitsKilled() const { return killed; }

// Linux XP2 RVA 0x2c88de0
GameStats::Int GameStats::GetTotalAlliancesFormed() const { return alliances; }

// Linux XP2 RVA 0x2c88df0
GameStats::Int GameStats::GetTotalEmergencyAlliances() const { return emergency_alliances; }

// Linux XP2 RVA 0x2c88e00
GameStats::Int GameStats::GetTotalFreeCities() const { return free_cities; }

// Linux XP2 RVA 0x2c88e10
GameStats::Int GameStats::GetSmallestEmergencyAllianceSize() const { return smallest; }

// Linux XP2 RVA 0x2c88e20
GameStats::Int GameStats::GetLargestEmergencyAllianceSize() const { return largest; }

// Linux XP2 RVA 0x2c88e30
float GameStats::GetAverageEmergencyAllianceSize() const { return average; }

// Linux XP2 RVA 0x20a9180
Int Unit::GetDamage() const {
    return melee.damage;
}

// Linux XP2 RVA 0x2c287f0
Int Unit::GetRangedCombat() const {
    Wide value = Wide{ranged} + std::max(0, ranged_modifier);
    if (value > 0 && melee.formation != Formation::standard) {
        const auto bonus = melee.formation == Formation::corps ? 10 : 17;
        value = Wide{static_cast<Int>(value)} + add(bonus, melee.formation_adjustment);
    }
    return value > 0 ? add(static_cast<Int>(value), melee.GetEraStrengthModifier()) : static_cast<Int>(value);
}

// Linux XP2 RVA 0x2c288d0
Int Unit::GetBombardCombat() const {
    Wide value = Wide{bombard} + std::max(0, bombard_modifier);
    if (value > 0 && melee.formation != Formation::standard) {
        value = Wide{static_cast<Int>(value)} + (melee.formation == Formation::corps ? 10 : 17);
    }
    return value > 0 ? add(static_cast<Int>(value), melee.GetEraStrengthModifier()) : static_cast<Int>(value);
}

// Linux XP2 RVA 0x2037a80
Int GetDiplomaticFavor(const congress::Player& player) {
    return player.favor;
}

// Linux XP2 RVA 0x2897410
Int GetYieldFromDistricts(const CityYields& city, Int yield) {
    return city.CalculateYieldFromDistricts(yield).Value();
}

// Linux XP2 RVA 0x2b7dbc0
Stats Stats::Construct(initialization::GrantPlayer& owner, congress::Player& voter) {
    return {.treasury = owner.treasury, .congress = voter, .player = &owner, .yields_q8 = {}};
}

// Linux XP2 RVA 0x2b7f6a0
void Stats::Initialize(initialization::GrantPlayer& owner, bool is_scratch) {
    player = &owner;
    scratch = is_scratch;
    history.observations = {};
    if (subscription) {
        subscription(Signal::transfer, true);
        if (!scratch) subscription(Signal::damage, true);
    }
    Reset();
}

// Linux XP2 RVA 0x2b7f670
void Stats::Uninitialize() {
    if (subscription) {
        subscription(Signal::transfer, false);
        subscription(Signal::damage, false);
    }
}

// Linux XP2 RVA 0x2b7d5b0
void Stats::Reset() {
    constructed.assign(definitions.size(), 0);
    projects.counts.assign(project_count, 0);
    lost_plots.clear();
    yields_q8.assign(yield_count, 0);
    if (player) player->max_melee = player->max_ranged = 0;
    if (score) score->tiles_pillaged = 0;
    congress.victory_points_q8 = 0;
    history = {};
}

// Linux XP2 RVA 0x2b85320
const initialization::GrantPlayer* Stats::GetPlayer() const {
    return player;
}

// Linux XP2 RVA 0x2b7fc20
void Stats::DoTurnActivate() {
    history.military = CalculateMilitaryStrength(-1);
    history.strength[air] = CalculateMilitaryStrength(air);
    history.strength[land] = CalculateMilitaryStrength(land);
    history.strength[sea] = CalculateMilitaryStrength(sea);
    history.gold_strength = (treasury.GetGoldBalance() / 12) >> 8;
    const auto count = yield_order.empty() ? yield_count : yield_order.size();
    for (std::size_t i = 0; i < count; ++i) {
        const auto index = yield_order.empty() ? static_cast<Int>(i) : yield_order[i];
        yields_q8.at(index) = GetYield(index, false);
    }
    history.previous_favor = history.current_favor;
    history.current_favor = GetDiplomaticFavor(congress);
    history.favor_gains = add(history.favor_gains, std::max(0, GetNewFavor()));
    if (GetScienceVictoryPointsPerTurn() != 0) {
        ChangeScienceVictoryPoints(GetScienceVictoryPointsPerTurn());
    }
}

// Linux XP2 RVA 0x2b7fe40
Int Stats::CalculateMilitaryStrength(Int domain) const {
    Int total = 0;
    for (const auto& unit : units) {
        if (domain != -1 && unit.domain != domain) continue;
        const auto melee = unit.melee.GetCombat(false);
        const auto strength = std::max(melee, unit.GetRangedCombat());
        const auto remaining = subtract(unit.melee.max_damage, unit.GetDamage());
        const auto weighted = static_cast<Int>((Wide{whole(strength)} * whole(remaining)) >> 8);
        const auto maximum = whole(unit.melee.max_damage);
        if (!maximum) throw std::domain_error("zero maximum unit damage");
        total = add(total, static_cast<Int>(Wide{weighted} * 256 / maximum));
    }
    if (domain == -1) total = add(total, treasury.GetGoldBalance() / 12);
    return total >> 8;
}

// Linux XP2 RVA 0x2b81ab0
Int Stats::GetMilitaryStrength(Int domain, bool include_gold) const {
    if (domain >= sea && domain <= land) return history.strength[domain];
    return subtract(history.military, include_gold ? 0 : history.gold_strength);
}

// Linux XP2 RVA 0x2b80080
Int Stats::GetYield(Int yield, bool cached) const {
    if (cached) return yields_q8.at(yield);
    Int total = 0;
    if (yield != -1) {
        for (const auto* city : cities) total = add(total, city->GetYield(yield));
    }
    return total;
}

// Linux XP2 RVA 0x2b83f90
Int Stats::GetBuildingYields() const {
    return sum_yields(*this, &CityYields::GetYieldFromBuildings);
}

// Linux XP2 RVA 0x2b840b0
Int Stats::GetPopulationYields() const {
    return sum_yields(*this, &CityYields::GetYieldFromPopulation);
}

// Linux XP2 RVA 0x2b841d0
Int Stats::GetOutgoingTradeRouteYields() const {
    return sum_yields(*this, &CityYields::GetYieldFromOutgoingTradeRoutes);
}

// Linux XP2 RVA 0x2b845f0
Int Stats::GetTileYields() const {
    return sum_yields(*this, &CityYields::GetYieldFromTiles);
}

// Linux XP2 RVA 0x2b84710
Int Stats::GetDistrictYields() const {
    return sum_yields(*this, GetYieldFromDistricts);
}

// Linux XP2 RVA 0x2b83670
Int Stats::GetNewFavor() const {
    return subtract(history.current_favor, history.previous_favor);
}

// Linux XP2 RVA 0x2b837f0
Int Stats::GetScienceVictoryPoints() const {
    return history.science_q8;
}

// Linux XP2 RVA 0x2b801c0
Int Stats::GetScienceVictoryPointsPerTurn() const {
    return history.science_per_turn_q8;
}

// Linux XP2 RVA 0x2b83850
Int Stats::GetScienceVictoryPointsTotalNeeded(Int required, const Economic& economic) const {
    return economic.AdjustForGameSpeed(whole(required));
}

// Linux XP2 RVA 0x2b801e0
void Stats::ChangeScienceVictoryPoints(Int delta_q8) {
    history.science_q8 = add(history.science_q8, delta_q8);
    if (delta_q8 && science_changed) science_changed(congress.id);
}

// Linux XP2 RVA 0x23d4c80
bool AdjustPlayerScienceVPPerTurn::Initialize(Int value_q8) {
    amount_q8 = value_q8;
    return true;
}

// Linux XP2 RVA 0x23d4d10
bool AdjustPlayerScienceVPPerTurn::Apply(Stats& player) const {
    player.ChangeScienceVictoryPointsPerTurn(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23d4d50
bool AdjustPlayerScienceVPPerTurn::Remove(Stats& player) const {
    player.ChangeScienceVictoryPointsPerTurn(subtract(0, amount_q8));
    return true;
}

// Linux XP2 RVA 0x2b83810
void Stats::ChangeScienceVictoryPointsPerTurn(Int delta_q8) {
    history.science_per_turn_q8 = add(history.science_per_turn_q8, delta_q8);
}

// Linux XP2 RVA 0x2b83680
const Int& Stats::GetDiplomaticVictoryPoints() const {
    return congress.victory_points_q8;
}

// Linux XP2 RVA 0x2b83690
Int& Stats::ChangeDiplomaticVictoryPoints() {
    return congress.victory_points_q8;
}

void Stats::AddDiplomaticStep(Hash source, Int priority, Int delta_q8) {
    Int removed = 0;
    std::erase_if(history.diplomatic_steps, [&](const DiplomaticStep& step) {
        if (step.source != source) return false;
        removed = add(removed, step.points.Value());
        return true;
    });
    auto& points = ChangeDiplomaticVictoryPoints();
    points = subtract(points, removed);
    const auto replacement = add(removed, delta_q8);
    if (history.include_diplomatic_steps)
        history.diplomatic_steps.push_back({source, {replacement}, priority});
    points = add(points, replacement);
}

// Linux XP2 RVA 0x2b836a0
void Stats::ChangeDiplomaticVictoryPointsBasedOnTooltip(const char* tooltip, Int delta) {
    AddDiplomaticStep(initialization::MakeHash(tooltip), 0, whole(delta));
    SendDiploVPSignal(delta, false);
}

// Linux XP2 RVA 0x2b837a0
void Stats::SendDiploVPSignal(Int delta, bool flag) const {
    if (game_signals) game_signals->diplomatic_vp_changed.Emit(congress.id, delta, flag);
    if (diplomatic_changed) diplomatic_changed(congress.id, delta, flag);
}

// Linux XP2 RVA 0x2b83240
Int Stats::GetNumGreatWorks() const {
    const auto& culture = required(congress.visitor_stats);
    Int total = 0;
    for (const auto& city : culture.cities) {
        std::vector<Int> works;
        culture.GetGreatWorksInCity(city.record.key.id, works);
        total = add(total, Int(works.size()));
    }
    return total;
}

// Linux XP2 RVA 0x2b80a10
Int Stats::GetNumCivicsCulturevated(const civics::GameCulture& game) const {
    return player ? GetPlayer()->culture.GetNumCivicsCompleted(game, false) : 0;
}

// Linux XP2 RVA 0x2645850
Int Stats::GetNumCivicsCompleted(const civics::GameCulture& game) const {
    return GetNumCivicsCulturevated(game);
}

// Linux XP2 RVA 0x2b80a40
Int Stats::GetNumCivicsCulturevatedPerEra(const civics::GameCulture& game, Int era) const {
    if (!player || static_cast<std::size_t>(era) >= game.eras.size()) return 0;
    Int count = 0;
    for (const auto civic : game.eras[era].civics) count += player->culture.HasCivic(game, civic);
    return count;
}

// Linux XP2 RVA 0x2b80ad0
Int Stats::GetNumTechsResearched() const {
    return player ? GetPlayer()->techs.GetNumTechsResearched(false) : 0;
}

// Linux XP2 RVA 0x2b80b00
Int Stats::GetNumTechnologiesResearchedPerEra(const research::GameTechs& game, Int era) const {
    if (!player || static_cast<std::size_t>(era) >= game.eras.size()) return 0;
    Int count = 0;
    for (const auto tech : game.eras[era].technologies) count += player->techs.HasTech(game, tech);
    return count;
}

// Linux XP2 RVA 0x2b80b90
Int Stats::GetNumBuildingsOfType(Int type) const {
    return required(score).GetNumBuildings(type);
}

// Linux XP2 RVA 0x2b80d70
Int Stats::GetNumThemedBuildings() const {
    Int total = 0;
    for (const auto& city : required(congress.visitor_stats).cities) {
        const auto& works = required(city.rules.great_works);
        for (std::size_t i = 0; i < works.rules.buildings.size(); ++i) {
            const auto type = static_cast<Int>(i);
            if (!city.record.buildings.HasBuilding(type)) continue;
            total = add(total, required(city.buildings).IsBuildingThemedCorrectly(
                type, works, player ? &player->culture : nullptr));
        }
    }
    return total;
}

// Linux XP2 RVA 0x2b80880
Int Stats::GetOverallHappiness() const {
    Int total = 0;
    for (const auto* city : cities) total = add(total, static_cast<Int>(city->happiness));
    return total;
}

// Linux XP2 RVA 0x2b80770
Int Stats::GetNumOwnedTiles(const plot_yield::Rules& map) const {
    Int count = 0;
    for (const auto& plot : map.plots) count += plot.owner == congress.id;
    return count;
}

// Linux XP2 RVA 0x2b807f0
Int Stats::GetNumOwnedCoastalLandTiles(const plot_yield::Rules& map,
    const std::function<bool(Int, Int)>& coastal_land) const {
    Int count = 0;
    for (std::size_t i = 0; i < map.plots.size(); ++i) {
        if (map.plots[i].owner == congress.id && coastal_land(static_cast<Int>(i), -1)) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b80370
Int Stats::GetNumImprovedTiles(const plot_yield::Rules& map, Int camp) const {
    Int count = 0;
    for (const auto& plot : map.plots) {
        if (plot.owner == congress.id && plot.GetDistrictType() == -1 &&
            plot.improvement != -1 && plot.improvement != camp && !plot.pillaged) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b82640
Int Stats::GetNumImprovementsOfType(const plot_yield::Rules& map, Int type) const {
    Int count = 0;
    for (const auto& plot : map.plots) {
        if (plot.owner == congress.id && plot.improvement == type && !plot.pillaged) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b80950
Int Stats::GetNumUnpillagedImprovements(const plot_yield::Rules& map,
    std::span<const Int> improvement_plots) const {
    Int count = 0;
    for (const auto index : improvement_plots) count += !map.plots.at(index).pillaged;
    return count;
}

// Linux XP2 RVA 0x20e3580
bool IsMountain(const plot_yield::Plot& plot) {
    return plot.terrain >= 2 && plot.terrain <= 14 && plot.terrain % 3 == 2;
}

// Linux XP2 RVA 0x2b842f0
Int Stats::CalculateImprovedTilePercentage(const plot_yield::Rules& map,
    std::span<const std::vector<Int>> purchased_by_city) const {
    Int eligible = 0, improved = 0;
    for (const auto& plots : purchased_by_city) {
        eligible = add(eligible, whole(static_cast<Int>(plots.size())));
        for (const auto index : plots) {
            const auto& plot = map.plots.at(index);
            if (plot.district || plot.IsNaturalWonder(map.defs) || IsMountain(plot)) {
                eligible = subtract(eligible, 256);
            } else if (plot.improvement != -1) {
                improved = add(improved, 256);
            }
        }
    }
    if (eligible <= 0) return 0;
    const auto ratio = static_cast<Int>(Wide{improved} * 256 / eligible);
    return static_cast<Int>(Wide{ratio} * 100) >> 8;
}

// Linux XP2 RVA 0x2b81d40
Int Stats::GetBestUnitOfPromotionClass(Int promotion, const Training& training) const {
    return best_unit(*this, training, [promotion](const UnitDefinition& def) {
        return def.promotion_class != -1 && def.promotion_class == promotion;
    });
}

// Linux XP2 RVA 0x2b81ed0
Int Stats::GetBestUnitOfDomain(Int domain, const Training& training) const {
    return best_unit(*this, training, [domain](const UnitDefinition& def) {
        return def.domain == domain;
    });
}

// Linux XP2 RVA 0x2b80eb0
Int Stats::GetNumUnitsOfType(Int type, Int formation, bool levies, bool production) const {
    Int count = 0;
    for (const auto& unit : units) {
        if (unit.type != type || unit.melee.delayed_death || (!levies && unit.levied)) continue;
        const Int actual = unit.no_formation ? -1 : static_cast<Int>(unit.melee.formation);
        if ((!formation && actual == -1) || actual == formation) ++count;
    }
    if (production) {
        for (const auto* city : cities) {
            if (city->queue.GetCurrentProduction(ProductionKind::unit) == type) ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2b810c0
Int Stats::GetNumUnitsOfPromotionClass(Int promotion) const {
    Int count = 0;
    for (const auto& unit : units) {
        if (unit.melee.delayed_death) continue;
        if (static_cast<std::size_t>(unit.type) >= definitions.size()) {
            throw std::out_of_range("missing unit definition");
        }
        const auto ref = definitions[unit.type].promotion_class;
        if (ref != -1 && ref == promotion) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b811e0
Int Stats::GetNumCombatUnits() const {
    return combat_count(*this, -1);
}

// Linux XP2 RVA 0x2b812c0
Int Stats::GetNumLandUnits() const {
    return combat_count(*this, land);
}

// Linux XP2 RVA 0x2b81970
Int Stats::GetNumNavalUnits() const {
    return combat_count(*this, sea);
}

// Linux XP2 RVA 0x2b813c0
Int Stats::GetNumReligiousUnits(bool healers) const {
    Int count = 0;
    for (const auto& unit : units) {
        if ((unit.spread_charges > 0 || (healers && unit.heal_charges > 0)) &&
            !unit.melee.delayed_death) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b814f0
Int Stats::GetNumCorps() const {
    return combat_count(*this, land, Formation::corps);
}

// Linux XP2 RVA 0x2b81610
Int Stats::GetNumArmy() const {
    return combat_count(*this, land, Formation::army);
}

// Linux XP2 RVA 0x2b81730
Int Stats::GetNumFleet() const {
    return combat_count(*this, sea, Formation::corps);
}

// Linux XP2 RVA 0x2b81850
Int Stats::GetNumArmada() const {
    return combat_count(*this, sea, Formation::army);
}

// Linux XP2 RVA 0x2b81a70
Int Stats::GetMaxMeleeStrengthTrained() const {
    return required(player).max_melee;
}

// Linux XP2 RVA 0x2b81a80
Int Stats::GetMaxRangedStrengthTrained(Int minimum_city_strike) const {
    return std::max(required(player).max_ranged, minimum_city_strike);
}

// Linux XP2 RVA 0x2b81aa0
Int Stats::GetMaxBombardStrengthTrained() const {
    return history.max_bombard;
}

// Linux XP2 RVA 0x2b81c30
void Stats::UpdateMaxBombardStrengthTrained(Int strength) {
    if (strength > history.max_bombard) history.max_bombard = strength;
}

// Linux XP2 RVA 0x2b81b60
bool Stats::IsUnitAffectMaxStrengthStats(Int type) const {
    if (static_cast<std::size_t>(type) >= definitions.size()) return false;
    const auto& row = definitions[type];
    return row.domain != air && !row.exclude_from_strength && row.can_form.value_or(true);
}

// Linux XP2 RVA 0x2b81c50
void Stats::IncrementNumUnitsConstructed(Int type) {
    if (static_cast<std::size_t>(type) >= definitions.size()) return;
    auto& count = constructed.at(type);
    count = add(count, 1);
}

// Linux XP2 RVA 0x2b81d00
Int Stats::GetNumUnitsConstructed(Int type) const {
    return static_cast<std::size_t>(type) < constructed.size() ? constructed[type] : 0;
}

// Linux XP2 RVA 0x2b81af0
void Stats::UnitConstructed(const Unit& unit) {
    record_strength(*this, unit);
    IncrementNumUnitsConstructed(unit.type);
}

// Linux XP2 RVA 0x2b81c90
void Stats::UnitUpgraded(const Unit& unit) {
    record_strength(*this, unit);
}

// Linux XP2 RVA 0x2b7f910
void Stats::OnCityTransferred(Int city_owner, Int other_player, Hash transfer) {
    if (transfer != 0xd3fb88ac) return;
    if (city_owner == congress.id) history.revolted = add(history.revolted, 1);
    else if (other_player == congress.id) history.annexed = add(history.annexed, 1);
}

// Linux XP2 RVA 0x2849bf0
void Stats::ChangeBarbariansKilled(Int delta) {
    history.barbarians = add(history.barbarians, delta);
}

// Linux XP2 RVA 0x263d280
void Stats::ChangeBarbarianCampsCleared(Int delta) {
    history.camps = add(history.camps, delta);
}

// Linux XP2 RVA 0x28e0a50
void Stats::ChangeNumPillagedTiles(Int delta) {
    auto& tiles = required(score).tiles_pillaged;
    tiles = add(tiles, delta);
}

// Linux XP2 RVA 0x2b820a0
void Stats::ChangeWMDCityHits(Int delta) {
    history.city_hits = add(history.city_hits, delta);
    if (city_hits_changed) city_hits_changed(congress.id, history.city_hits);
}

// Linux XP2 RVA 0x2b83620
void Stats::ChangeGoldSpentLevying(Int delta) {
    history.levy_gold = add(history.levy_gold, delta);
}

// Linux XP2 RVA 0x2b83650
void Stats::ChangeEmergenciesJoined(Int delta) {
    history.emergencies = add(history.emergencies, delta);
}

// Linux XP2 RVA 0x2b84b80
void Stats::AddWonderLostPlot(Int index) {
    lost_plots.push_back(index);
}

// Linux XP2 RVA 0x2b84ba0
bool Stats::IsWonderLostPlot(Int index) const {
    return std::ranges::find(lost_plots, index) != lost_plots.end();
}

// Linux XP2 RVA 0x2b84830
void Stats::OnPlayerRemovedPlotFeature(Int owner, Int) {
    if (!met_other(*this, owner)) return;
    auto& count = history.observations.removed.at(owner);
    count = add(count, 1);
}

// Linux XP2 RVA 0x2b848c0
void Stats::OnNationalParkConstructed(Int owner, PlotCoord) {
    if (!met_other(*this, owner)) return;
    auto& count = history.observations.parks.at(owner);
    count = add(count, 1);
}

// Linux XP2 RVA 0x2b84940
void Stats::OnPlayerPlacedFeature(Int, Int) {}

// Linux XP2 RVA 0x2b84950
void Stats::OnPlayerPlacedForest(Int owner, Int feature, Int forest) {
    if (feature != forest || !met_other(*this, owner)) return;
    auto& count = history.observations.forests.at(owner);
    count = add(count, 1);
}

// Linux XP2 RVA 0x2b84a00
void Stats::OnPlayerBuiltWMD(Int owner, Int delta) {
    if (!met_other(*this, owner)) return;
    auto& count = history.observations.known_wmd.at(owner);
    count = add(count, delta);
}

// Linux XP2 RVA 0x2b84ab0
void Stats::OnPlayerClearedBanditCamp(Int improvement, const combat::MeleeUnit& unit, Int camp) {
    if (unit.owner == congress.id || camp == -1 || camp != improvement ||
        !congress.met.contains(unit.owner)) return;
    auto& count = history.observations.camps.at(unit.owner);
    count = add(count, 1);
}

// Linux XP2 RVA 0x2ab7730
void Stats::ChangeMetCityStateWarCounts(Int other, Int delta) {
    auto& count = history.observations.wars.at(other);
    count = add(count, delta);
}

// Linux XP2 RVA 0x2ab77d0
void Stats::ChangePlayerRevived(Int other, bool value) {
    history.observations.revived.at(other) = value;
}

// Linux XP2 RVA 0x27ea8d0
bool Stats::GetHasRevivedPlayer(Int other) const {
    return history.observations.revived.at(other) != 0;
}

// Linux XP2 RVA 0x2b7f9c0
void Stats::OnRandomEventDamage(std::optional<Hash> effect, std::span<const Damage> by_player) {
    if (!ever_alive || scratch || !effect) return;
    Damage* total;
    switch (*effect) {
    case 0x949223ba: total = &history.drought; break;
    case 0x4916dab4: total = &history.flood; break;
    case 0xf927ed0a: total = &history.storm; break;
    case 0x31fbdf53: total = &history.volcano; break;
    default: return;
    }
    if (static_cast<std::size_t>(congress.id) >= by_player.size()) {
        throw std::out_of_range("missing player random event damage");
    }
    const auto& change = by_player[congress.id];
    total->fertility = add(total->fertility, change.fertility);
    total->population = add(total->population, change.population);
    total->tiles = add(total->tiles, change.tiles);
    total->units = add(total->units, change.units);
}

// Linux XP2 RVA 0x24292f0
Int Stats::GetNumCitiesRevolted() const {
    return history.revolted;
}

// Linux XP2 RVA 0x24292e0
Int Stats::GetNumCitiesAnnexed() const {
    return history.annexed;
}

// Linux XP2 RVA 0x2b835d0
Int Stats::GetTotalCitiesLostToDisloyalty() const {
    return history.lost_disloyalty;
}

// Linux XP2 RVA 0x2b835e0
Int Stats::GetTotalCitiesGainedFromDisloyalty() const {
    return history.gained_disloyalty;
}

// Linux XP2 RVA 0x2b835f0
Int Stats::GetTotalNumberOfAlliancesFormed() const {
    return history.alliances;
}

// Linux XP2 RVA 0x2b83600
Int Stats::GetTotalNumberOfEmergencyAlliancesFormed() const {
    return history.emergency_alliances;
}

// Linux XP2 RVA 0x2b838c0
Int Stats::GetTotalGovernorsAppointed() const {
    return history.governors;
}

// Linux XP2 RVA 0x2b838d0
Int Stats::GetTotalGovernorAssignments() const {
    return history.assignments;
}

// Linux XP2 RVA 0x2425d20
Int Stats::GetBarbariansKilled() const {
    return history.barbarians;
}

// Linux XP2 RVA 0x2425d30
Int Stats::GetBarbarianCampsCleared() const {
    return history.camps;
}

// Linux XP2 RVA 0x2425f30
Int Stats::GetWMDCityHits() const {
    return history.city_hits;
}

// Linux XP2 RVA 0x2b83610
Int Stats::GetGoldSpentLevying() const {
    return history.levy_gold;
}

// Linux XP2 RVA 0x2b83640
Int Stats::GetEmergenciesJoined() const {
    return history.emergencies;
}

// Linux XP2 RVA 0x2b838e0
Int Stats::GetFertilityAddedByDroughts() const {
    return history.drought.fertility;
}

// Linux XP2 RVA 0x2b838f0
Int Stats::GetTilesDamagedByDroughts() const {
    return history.drought.tiles;
}

// Linux XP2 RVA 0x2b83900
Int Stats::GetPopulationLostByDroughts() const {
    return history.drought.population;
}

// Linux XP2 RVA 0x2b83910
Int Stats::GetUnitsKilledByDroughts() const {
    return history.drought.units;
}

// Linux XP2 RVA 0x2b83920
Int Stats::GetFertilityAddedByFloods() const {
    return history.flood.fertility;
}

// Linux XP2 RVA 0x2b83930
Int Stats::GetTilesDamagedByFloods() const {
    return history.flood.tiles;
}

// Linux XP2 RVA 0x2b83940
Int Stats::GetPopulationLostByFloods() const {
    return history.flood.population;
}

// Linux XP2 RVA 0x2b83950
Int Stats::GetUnitsKilledByFloods() const {
    return history.flood.units;
}

// Linux XP2 RVA 0x2b83960
Int Stats::GetFertilityAddedByStorms() const {
    return history.storm.fertility;
}

// Linux XP2 RVA 0x2b83970
Int Stats::GetTilesDamagedByStorms() const {
    return history.storm.tiles;
}

// Linux XP2 RVA 0x2b83980
Int Stats::GetPopulationLostByStorms() const {
    return history.storm.population;
}

// Linux XP2 RVA 0x2b83990
Int Stats::GetUnitsKilledByStorms() const {
    return history.storm.units;
}

// Linux XP2 RVA 0x2b839a0
Int Stats::GetFertilityAddedByVolcanos() const {
    return history.volcano.fertility;
}

// Linux XP2 RVA 0x2b839b0
Int Stats::GetTilesDamagedByVolcanos() const {
    return history.volcano.tiles;
}

// Linux XP2 RVA 0x2b839c0
Int Stats::GetPopulationLostByVolcanos() const {
    return history.volcano.population;
}

// Linux XP2 RVA 0x2b839d0
Int Stats::GetUnitsKilledByVolcanos() const {
    return history.volcano.units;
}

// Linux XP2 RVA 0x2b848a0
Int Stats::GetMetOtherPlayerPlotFeatureRemovedCount(Int other) const {
    return history.observations.removed.at(other);
}

// Linux XP2 RVA 0x2b84920
Int Stats::GetMetOtherPlayerParkConstructedCount(Int other) const {
    return history.observations.parks.at(other);
}

// Linux XP2 RVA 0x2b849e0
Int Stats::GetMetOtherPlayerPlacedForestCount(Int other) const {
    return history.observations.forests.at(other);
}

// Linux XP2 RVA 0x2b84a90
Int Stats::GetOtherPlayerKnownWMDCount(Int other) const {
    return history.observations.known_wmd.at(other);
}

// Linux XP2 RVA 0x2b84b60
Int Stats::GetMetOtherPlayerClearedBanditCampCount(Int other) const {
    return history.observations.camps.at(other);
}

// Linux XP2 RVA 0x2425420
Int Stats::GetMetCityStateWarCounts(Int other) const {
    return history.observations.wars.at(other);
}

// Linux XP2 RVA 0x2b82300
Int Stats::GetNumDistrictsPossible(const found_city::Player& owner, Int population_per) {
    Int total = 0;
    for (auto it = owner.Begin(); it != owner.End(); ++it) {
        const auto& city = it->second;
        const auto& districts = required(city.GetDistricts().production);
        total = add(total, districts.GetNumAllowedDistricts(city.city, population_per));
    }
    return total;
}

} // namespace c6::stats

#if 0 // XP2 scaffold
// GameCore::Player::Stats
// XP2 pending 0x2b7f0e0
c6::stats::Stats::~Stats() {
    throw "TODO: reconstruct 0x2b7f0e0";
}
// XP2 pending 0x2b80640
int c6::stats::Stats::GetNumCitiesOnLandmassOfSize(int iMinSize, int iMaxSize) const {
    throw "TODO: reconstruct 0x2b80640";
}
// XP2 pending 0x2b82050
int c6::stats::Stats::GetNumWMDsOfType(GameCore::WMDTypes eWMD) const {
    throw "TODO: reconstruct 0x2b82050";
}
// XP2 pending 0x2b828b0
int c6::stats::Stats::GetNumMyCitiesFollowingSpecificReligion(GameCore::ReligionTypes eReligion) const {
    throw "TODO: reconstruct 0x2b828b0";
}
// XP2 pending 0x2b839e0
void c6::stats::Stats::LogStats() {
    throw "TODO: reconstruct 0x2b839e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerScienceVPPerTurn
// XP2 pending 0x2437fe0
c6::stats::AdjustPlayerScienceVPPerTurn::~AdjustPlayerScienceVPPerTurn() {
    throw "TODO: reconstruct 0x2437fe0";
}
// XP2 pending 0x2604150
c6::stats::AdjustPlayerScienceVPPerTurn::AdjustPlayerScienceVPPerTurn() {
    throw "TODO: reconstruct 0x2604150";
}
// XP2 pending 0x23d4c60
const char * c6::stats::AdjustPlayerScienceVPPerTurn::GetTypeName() {
    throw "TODO: reconstruct 0x23d4c60";
}
// XP2 pending 0x23d4c70
void c6::stats::AdjustPlayerScienceVPPerTurn::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d4c70";
}
#endif // XP2 scaffold

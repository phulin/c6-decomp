#include "GameCore/Player/Stats.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Stats {
namespace {
using Wide = std::int64_t;
using Formation = Combat::MilitaryFormation;
constexpr Int sea = 0, air = 1, land = 2;

Int add(Int a, Int b) { return static_cast<Int>(Wide{a} + b); }
Int subtract(Int a, Int b) { return static_cast<Int>(Wide{a} - b); }
Int whole(Int value) { return static_cast<Int>(Wide{value} * 256); }

template<class T>
T& required(T* component) {
    if (!component) throw std::logic_error("unbound player statistics component");
    return *component;
}

Int countImprovements(const GameCore::Map::Improvement::Yields& map, Int player, Int type) {
    Int count = 0;
    for (const auto& plot : map.plots) {
        if (plot.GetOwner() == player && plot.GetImprovementType() == type && !plot.IsImprovementPillaged()) ++count;
    }
    return count;
}

Int sum_yields(const GameCore::Player::Stats& stats, auto query) {
    Int sum = 0;
    for (const auto* city : stats.cities) {
        for (std::size_t i = 0; i < stats.yield_count; ++i) {
            sum = add(sum, std::invoke(query, *city, static_cast<Int>(i)));
        }
    }
    return sum;
}

Int combat_count(const GameCore::Player::Stats& stats, Int domain, std::optional<Formation> formation = {}) {
    Int count = 0;
    for (const auto& unit : stats.units) {
        if (domain != -1 && unit.domain != domain) continue;
        if (unit.melee.GetCombat(false) <= 0 && unit.GetRangedCombat() <= 0 &&
            unit.GetBombardCombat() <= 0) continue;
        if (!unit.melee.delayed_death && (!formation || unit.melee.formation == *formation)) ++count;
    }
    return count;
}

void record_strength(GameCore::Player::Stats& stats, const Unit& unit) {
    if (!stats.IsUnitAffectMaxStrengthStats(unit.type)) return;
    auto& owner = required(stats.player);
    owner.UpdateMaxMeleeStrengthTrained(unit.melee.GetCombat(false));
    owner.UpdateMaxRangedStrengthTrained(unit.GetRangedCombat());
    stats.UpdateMaxBombardStrengthTrained(unit.GetBombardCombat());
}

Int best_unit(const GameCore::Player::Stats& stats, const Training& training, auto matches) {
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

bool met_other(const GameCore::Player::Stats& stats, Int other) {
    return other != stats.congress.id && stats.congress.met.contains(other);
}
} // namespace

}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a1bda0
void Stats::Initialize(Signals& signals, std::size_t units, std::size_t count) {
    archive_id = GameCore::Player::ComponentID{-1, 0xa, 0}.GetBits();
    if (unsubscribe) unsubscribe();
    unsubscribe = signals.building_constructed.Subscribe(
        [this](auto*, Int type, Int plot, bool built) { buildings.OnBuildingConstructed(type, plot, built); });
    unit_count = units;
    building_count = count;
    Reset();
}

// Linux XP2 RVA 0x2a1beb0
void Stats::Uninitialize() {
    archive_id = UINT32_MAX;
    if (unsubscribe) unsubscribe();
    unsubscribe = {};
}

// Linux XP2 RVA 0x2a1bee0
void Stats::Reset() {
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
void Stats::DoTurn() {}

// Linux XP2 RVA 0x2a1c020
void Stats::UnitConstructed(const GameCore::Unit::Instance* unit) {
    if (unit) IncrementNumUnitsConstructed(unit->GetType());
}

// Linux XP2 RVA 0x2a1c040
void Stats::IncrementNumUnitsConstructed(Int type) {
    if (static_cast<std::size_t>(type) >= unit_count) return;
    auto& count = constructed.at(type);
    count = Simulation::Stats::add(count, 1);
}

// Linux XP2 RVA 0x29c7510
Stats::Int Stats::GetNumUnitsConstructed(Int type) const {
    return constructed.at(type);
}

// Linux XP2 RVA 0x2a1c080
void Stats::OnCombatOccuredBeforeSignal(const GameCore::Combat::Results& result) {
    const auto delayed = [&](Simulation::RangedOperations::Slot slot) {
        const auto* unit = result.GetUnit(slot);
        return unit && unit->orders.operations.IsDelayedDeath();
    };
    if (delayed(Simulation::RangedOperations::Slot::attacker) || delayed(Simulation::RangedOperations::Slot::defender))
        killed = Simulation::Stats::add(killed, 1);
}

// Linux XP2 RVA 0x241f0f0
Stats::Int Stats::GetNumUnitsKilled() const { return killed; }

// Linux XP2 RVA 0x2c88de0
Stats::Int Stats::GetTotalAlliancesFormed() const { return alliances; }

// Linux XP2 RVA 0x2c88df0
Stats::Int Stats::GetTotalEmergencyAlliances() const { return emergency_alliances; }

// Linux XP2 RVA 0x2c88e00
Stats::Int Stats::GetTotalFreeCities() const { return free_cities; }

// Linux XP2 RVA 0x2c88e10
Stats::Int Stats::GetSmallestEmergencyAllianceSize() const { return smallest; }

// Linux XP2 RVA 0x2c88e20
Stats::Int Stats::GetLargestEmergencyAllianceSize() const { return largest; }

// Linux XP2 RVA 0x2c88e30
float Stats::GetAverageEmergencyAllianceSize() const { return average; }

} // namespace GameCore::Game

namespace Simulation::Stats {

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
Int GetDiplomaticFavor(const GameCore::Player::Congress& player) {
    return player.favor;
}

// Linux XP2 RVA 0x2897410
Int GetYieldFromDistricts(const CityYields& city, Int yield) {
    return city.CalculateYieldFromDistricts(yield).Value();
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b7dbc0
Stats Stats::Construct(Simulation::Initialization::GrantPlayer& owner, Congress& voter) {
    return {.treasury = owner.treasury, .congress = voter, .player = &owner, .yields_q8 = {}};
}

// Linux XP2 RVA 0x2b7f6a0
void Stats::Initialize(Simulation::Initialization::GrantPlayer& owner, bool is_scratch) {
    player = &owner;
    scratch = is_scratch;
    history.observations = {};
    if (subscription) {
        subscription(Simulation::Stats::Signal::transfer, true);
        if (!scratch) subscription(Simulation::Stats::Signal::damage, true);
    }
    Reset();
}

// Linux XP2 RVA 0x2b7f670
void Stats::Uninitialize() {
    if (subscription) {
        subscription(Simulation::Stats::Signal::transfer, false);
        subscription(Simulation::Stats::Signal::damage, false);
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
const Simulation::Initialization::GrantPlayer* Stats::GetPlayer() const {
    return player;
}

// Linux XP2 RVA 0x2b7fc20
void Stats::DoTurnActivate() {
    history.military = CalculateMilitaryStrength(-1);
    history.strength[Simulation::Stats::air] = CalculateMilitaryStrength(Simulation::Stats::air);
    history.strength[Simulation::Stats::land] = CalculateMilitaryStrength(Simulation::Stats::land);
    history.strength[Simulation::Stats::sea] = CalculateMilitaryStrength(Simulation::Stats::sea);
    history.gold_strength = (treasury.GetGoldBalance() / 12) >> 8;
    const auto count = yield_order.empty() ? yield_count : yield_order.size();
    for (std::size_t i = 0; i < count; ++i) {
        const auto index = yield_order.empty() ? static_cast<Simulation::Stats::Int>(i) : yield_order[i];
        yields_q8.at(index) = GetYield(index, false);
    }
    history.previous_favor = history.current_favor;
    history.current_favor = Simulation::Stats::GetDiplomaticFavor(congress);
    history.favor_gains = Simulation::Stats::add(history.favor_gains, std::max(0, GetNewFavor()));
    if (GetScienceVictoryPointsPerTurn() != 0) {
        ChangeScienceVictoryPoints(GetScienceVictoryPointsPerTurn());
    }
}

// Linux XP2 RVA 0x2b7fe40
Simulation::Stats::Int Stats::CalculateMilitaryStrength(Simulation::Stats::Int domain) const {
    Simulation::Stats::Int total = 0;
    for (const auto& unit : units) {
        if (domain != -1 && unit.domain != domain) continue;
        const auto melee = unit.melee.GetCombat(false);
        const auto strength = std::max(melee, unit.GetRangedCombat());
        const auto remaining = Simulation::Stats::subtract(unit.melee.max_damage, unit.GetDamage());
        const auto weighted = static_cast<Simulation::Stats::Int>((Simulation::Stats::Wide{Simulation::Stats::whole(strength)} * Simulation::Stats::whole(remaining)) >> 8);
        const auto maximum = Simulation::Stats::whole(unit.melee.max_damage);
        if (!maximum) throw std::domain_error("zero maximum unit damage");
        total = Simulation::Stats::add(total, static_cast<Simulation::Stats::Int>(Simulation::Stats::Wide{weighted} * 256 / maximum));
    }
    if (domain == -1) total = Simulation::Stats::add(total, treasury.GetGoldBalance() / 12);
    return total >> 8;
}

// Linux XP2 RVA 0x2b81ab0
Simulation::Stats::Int Stats::GetMilitaryStrength(Simulation::Stats::Int domain, bool include_gold) const {
    if (domain >= Simulation::Stats::sea && domain <= Simulation::Stats::land) return history.strength[domain];
    return Simulation::Stats::subtract(history.military, include_gold ? 0 : history.gold_strength);
}

// Linux XP2 RVA 0x2b80080
Simulation::Stats::Int Stats::GetYield(Simulation::Stats::Int yield, bool cached) const {
    if (cached) return yields_q8.at(yield);
    Simulation::Stats::Int total = 0;
    if (yield != -1) {
        for (const auto* city : cities) total = Simulation::Stats::add(total, city->GetYield(yield));
    }
    return total;
}

// Linux XP2 RVA 0x2b83f90
Simulation::Stats::Int Stats::GetBuildingYields() const {
    return Simulation::Stats::sum_yields(*this, &Simulation::CityYields::GetYieldFromBuildings);
}

// Linux XP2 RVA 0x2b840b0
Simulation::Stats::Int Stats::GetPopulationYields() const {
    return Simulation::Stats::sum_yields(*this, &Simulation::CityYields::GetYieldFromPopulation);
}

// Linux XP2 RVA 0x2b841d0
Simulation::Stats::Int Stats::GetOutgoingTradeRouteYields() const {
    return Simulation::Stats::sum_yields(*this, &Simulation::CityYields::GetYieldFromOutgoingTradeRoutes);
}

// Linux XP2 RVA 0x2b845f0
Simulation::Stats::Int Stats::GetTileYields() const {
    return Simulation::Stats::sum_yields(*this, &Simulation::CityYields::GetYieldFromTiles);
}

// Linux XP2 RVA 0x2b84710
Simulation::Stats::Int Stats::GetDistrictYields() const {
    return Simulation::Stats::sum_yields(*this, Simulation::Stats::GetYieldFromDistricts);
}

// Linux XP2 RVA 0x2b83670
Simulation::Stats::Int Stats::GetNewFavor() const {
    return Simulation::Stats::subtract(history.current_favor, history.previous_favor);
}

// Linux XP2 RVA 0x2b837f0
Simulation::Stats::Int Stats::GetScienceVictoryPoints() const {
    return history.science_q8;
}

// Linux XP2 RVA 0x2b801c0
Simulation::Stats::Int Stats::GetScienceVictoryPointsPerTurn() const {
    return history.science_per_turn_q8;
}

// Linux XP2 RVA 0x2b83850
Simulation::Stats::Int Stats::GetScienceVictoryPointsTotalNeeded(Simulation::Stats::Int required, const Simulation::Economic& economic) const {
    return economic.AdjustForGameSpeed(Simulation::Stats::whole(required));
}

// Linux XP2 RVA 0x2b801e0
void Stats::ChangeScienceVictoryPoints(Simulation::Stats::Int delta_q8) {
    history.science_q8 = Simulation::Stats::add(history.science_q8, delta_q8);
    if (delta_q8 && science_changed) science_changed(congress.id);
}

} // namespace GameCore::Player

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4c80
bool AdjustPlayerScienceVPPerTurn::Initialize(Simulation::Stats::Int value_q8) {
    amount_q8 = value_q8;
    return true;
}

// Linux XP2 RVA 0x23d4d10
bool AdjustPlayerScienceVPPerTurn::Apply(GameCore::Player::Stats& player) const {
    player.ChangeScienceVictoryPointsPerTurn(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23d4d50
bool AdjustPlayerScienceVPPerTurn::Remove(GameCore::Player::Stats& player) const {
    player.ChangeScienceVictoryPointsPerTurn(Simulation::Stats::subtract(0, amount_q8));
    return true;
}

} // namespace GameEffects::Effects

namespace GameCore::Player {

// Linux XP2 RVA 0x2b83810
void Stats::ChangeScienceVictoryPointsPerTurn(Simulation::Stats::Int delta_q8) {
    history.science_per_turn_q8 = Simulation::Stats::add(history.science_per_turn_q8, delta_q8);
}

// Linux XP2 RVA 0x2b83680
const Simulation::Stats::Int& Stats::GetDiplomaticVictoryPoints() const {
    return congress.victory_points_q8;
}

// Linux XP2 RVA 0x2b83690
Simulation::Stats::Int& Stats::ChangeDiplomaticVictoryPoints() {
    return congress.victory_points_q8;
}

void Stats::AddDiplomaticStep(Simulation::Stats::Hash source, Simulation::Stats::Int priority, Simulation::Stats::Int delta_q8) {
    Simulation::Stats::Int removed = 0;
    std::erase_if(history.diplomatic_steps, [&](const Simulation::Stats::DiplomaticStep& step) {
        if (step.source != source) return false;
        removed = Simulation::Stats::add(removed, step.points.Value());
        return true;
    });
    auto& points = ChangeDiplomaticVictoryPoints();
    points = Simulation::Stats::subtract(points, removed);
    const auto replacement = Simulation::Stats::add(removed, delta_q8);
    if (history.include_diplomatic_steps)
        history.diplomatic_steps.push_back({source, {replacement}, priority});
    points = Simulation::Stats::add(points, replacement);
}

// Linux XP2 RVA 0x2b836a0
void Stats::ChangeDiplomaticVictoryPointsBasedOnTooltip(const char* tooltip, Simulation::Stats::Int delta) {
    AddDiplomaticStep(GameCore::Utilities::MakeHash(tooltip), 0, Simulation::Stats::whole(delta));
    SendDiploVPSignal(delta, false);
}

// Linux XP2 RVA 0x2b837a0
void Stats::SendDiploVPSignal(Simulation::Stats::Int delta, bool flag) const {
    if (game_signals) game_signals->diplomatic_vp_changed.Emit(congress.id, delta, flag);
    if (diplomatic_changed) diplomatic_changed(congress.id, delta, flag);
}

// Linux XP2 RVA 0x2b83240
Simulation::Stats::Int Stats::GetNumGreatWorks() const {
    const auto& culture = Simulation::Stats::required(congress.visitor_stats);
    Simulation::Stats::Int total = 0;
    for (const auto& city : culture.cities) {
        std::vector<Simulation::Stats::Int> works;
        culture.GetGreatWorksInCity(city.record.key.id, works);
        total = Simulation::Stats::add(total, Simulation::Stats::Int(works.size()));
    }
    return total;
}

// Linux XP2 RVA 0x2b80a10
Simulation::Stats::Int Stats::GetNumCivicsCulturevated(const GameCore::Game::Culture& game) const {
    return player ? GetPlayer()->culture.GetNumCivicsCompleted(game, false) : 0;
}

// Linux XP2 RVA 0x2645850
Simulation::Stats::Int Stats::GetNumCivicsCompleted(const GameCore::Game::Culture& game) const {
    return GetNumCivicsCulturevated(game);
}

// Linux XP2 RVA 0x2b80a40
Simulation::Stats::Int Stats::GetNumCivicsCulturevatedPerEra(const GameCore::Game::Culture& game, Simulation::Stats::Int era) const {
    if (!player || static_cast<std::size_t>(era) >= game.eras.size()) return 0;
    Simulation::Stats::Int count = 0;
    for (const auto civic : game.eras[era].civics) count += player->culture.HasCivic(game, civic);
    return count;
}

// Linux XP2 RVA 0x2b80ad0
Simulation::Stats::Int Stats::GetNumTechsResearched() const {
    return player ? GetPlayer()->techs.GetNumTechsResearched(false) : 0;
}

// Linux XP2 RVA 0x2b80b00
Simulation::Stats::Int Stats::GetNumTechnologiesResearchedPerEra(const GameCore::Game::Techs& game, Simulation::Stats::Int era) const {
    if (!player || static_cast<std::size_t>(era) >= game.eras.size()) return 0;
    Simulation::Stats::Int count = 0;
    for (const auto tech : game.eras[era].technologies) count += player->techs.HasTech(game, tech);
    return count;
}

// Linux XP2 RVA 0x2b80b90
Simulation::Stats::Int Stats::GetNumBuildingsOfType(Simulation::Stats::Int type) const {
    return Simulation::Stats::required(score).GetNumBuildings(type);
}

// Linux XP2 RVA 0x2b80d70
Simulation::Stats::Int Stats::GetNumThemedBuildings() const {
    Simulation::Stats::Int total = 0;
    for (const auto& city : Simulation::Stats::required(congress.visitor_stats).cities) {
        const auto& works = Simulation::Stats::required(city.rules.great_works);
        for (std::size_t i = 0; i < works.rules.buildings.size(); ++i) {
            const auto type = static_cast<Simulation::Stats::Int>(i);
            if (!city.record.buildings.HasBuilding(type)) continue;
            total = Simulation::Stats::add(total, Simulation::Stats::required(city.buildings).IsBuildingThemedCorrectly(
                type, works, player ? &player->culture : nullptr));
        }
    }
    return total;
}

// Linux XP2 RVA 0x2b80880
Simulation::Stats::Int Stats::GetOverallHappiness() const {
    Simulation::Stats::Int total = 0;
    for (const auto* city : cities) total = Simulation::Stats::add(total, static_cast<Simulation::Stats::Int>(city->happiness));
    return total;
}

// Linux XP2 RVA 0x2b80770
Simulation::Stats::Int Stats::GetNumOwnedTiles(const GameCore::Map::Improvement::Yields& map) const {
    Simulation::Stats::Int count = 0;
    for (const auto& plot : map.plots) count += plot.owner == congress.id;
    return count;
}

// Linux XP2 RVA 0x2b807f0
Simulation::Stats::Int Stats::GetNumOwnedCoastalLandTiles(const GameCore::Map::Improvement::Yields& map,
    const std::function<bool(Simulation::Stats::Int, Simulation::Stats::Int)>& coastal_land) const {
    Simulation::Stats::Int count = 0;
    for (std::size_t i = 0; i < map.plots.size(); ++i) {
        if (map.plots[i].owner == congress.id && coastal_land(static_cast<Simulation::Stats::Int>(i), -1)) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b80370
Simulation::Stats::Int Stats::GetNumImprovedTiles(const GameCore::Map::Improvement::Yields& map, Simulation::Stats::Int camp) const {
    Simulation::Stats::Int count = 0;
    for (const auto& plot : map.plots) {
        if (plot.owner == congress.id && plot.GetDistrictType() == -1 &&
            plot.improvement != -1 && plot.improvement != camp && !plot.pillaged) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b82640
Simulation::Stats::Int Stats::GetNumImprovementsOfType(const GameCore::Map::Improvement::Yields& map, Simulation::Stats::Int type) const {
    return Simulation::Stats::countImprovements(map, congress.id, type);
}

} // namespace GameCore::Player

// Builder hosts without a player stats component use the same player-specific scan.
int GameCore::Map::Improvement::Builder::GetNumImprovementsOfType(int player, int type) const {
    return Simulation::Stats::countImprovements(yields, player, type);
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b80950
Simulation::Stats::Int Stats::GetNumUnpillagedImprovements(const GameCore::Map::Improvement::Yields& map,
    std::span<const Simulation::Stats::Int> improvement_plots) const {
    Simulation::Stats::Int count = 0;
    for (const auto index : improvement_plots) count += !map.plots.at(index).pillaged;
    return count;
}

} // namespace GameCore::Player

namespace Simulation::Stats {

// Linux XP2 RVA 0x20e3580
bool IsMountain(const PlotYield::Plot& plot) {
    return plot.terrain >= 2 && plot.terrain <= 14 && plot.terrain % 3 == 2;
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b842f0
Simulation::Stats::Int Stats::CalculateImprovedTilePercentage(const GameCore::Map::Improvement::Yields& map,
    std::span<const std::vector<Simulation::Stats::Int>> purchased_by_city) const {
    Simulation::Stats::Int eligible = 0, improved = 0;
    for (const auto& plots : purchased_by_city) {
        eligible = Simulation::Stats::add(eligible, Simulation::Stats::whole(static_cast<Simulation::Stats::Int>(plots.size())));
        for (const auto index : plots) {
            const auto& plot = map.plots.at(index);
            if (plot.district || plot.IsNaturalWonder(map.defs) || Simulation::Stats::IsMountain(plot)) {
                eligible = Simulation::Stats::subtract(eligible, 256);
            } else if (plot.improvement != -1) {
                improved = Simulation::Stats::add(improved, 256);
            }
        }
    }
    if (eligible <= 0) return 0;
    const auto ratio = static_cast<Simulation::Stats::Int>(Simulation::Stats::Wide{improved} * 256 / eligible);
    return static_cast<Simulation::Stats::Int>(Simulation::Stats::Wide{ratio} * 100) >> 8;
}

// Linux XP2 RVA 0x2b81d40
Simulation::Stats::Int Stats::GetBestUnitOfPromotionClass(Simulation::Stats::Int promotion, const Simulation::Stats::Training& training) const {
    return Simulation::Stats::best_unit(*this, training, [promotion](const Simulation::Stats::UnitDefinition& def) {
        return def.promotion_class != -1 && def.promotion_class == promotion;
    });
}

// Linux XP2 RVA 0x2b81ed0
Simulation::Stats::Int Stats::GetBestUnitOfDomain(Simulation::Stats::Int domain, const Simulation::Stats::Training& training) const {
    return Simulation::Stats::best_unit(*this, training, [domain](const Simulation::Stats::UnitDefinition& def) {
        return def.domain == domain;
    });
}

// Linux XP2 RVA 0x2b80eb0
Simulation::Stats::Int Stats::GetNumUnitsOfType(Simulation::Stats::Int type, Simulation::Stats::Int formation, bool levies, bool production) const {
    Simulation::Stats::Int count = 0;
    for (const auto& unit : units) {
        if (unit.type != type || unit.melee.delayed_death || (!levies && unit.levied)) continue;
        const Simulation::Stats::Int actual = unit.no_formation ? -1 : static_cast<Simulation::Stats::Int>(unit.melee.formation);
        if ((!formation && actual == -1) || actual == formation) ++count;
    }
    if (production) {
        for (const auto* city : cities) {
            if (city->queue.GetCurrentProduction(Simulation::ProductionKind::unit) == type) ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2b810c0
Simulation::Stats::Int Stats::GetNumUnitsOfPromotionClass(Simulation::Stats::Int promotion) const {
    Simulation::Stats::Int count = 0;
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
Simulation::Stats::Int Stats::GetNumCombatUnits() const {
    return Simulation::Stats::combat_count(*this, -1);
}

// Linux XP2 RVA 0x2b812c0
Simulation::Stats::Int Stats::GetNumLandUnits() const {
    return Simulation::Stats::combat_count(*this, Simulation::Stats::land);
}

// Linux XP2 RVA 0x2b81970
Simulation::Stats::Int Stats::GetNumNavalUnits() const {
    return Simulation::Stats::combat_count(*this, Simulation::Stats::sea);
}

// Linux XP2 RVA 0x2b813c0
Simulation::Stats::Int Stats::GetNumReligiousUnits(bool healers) const {
    Simulation::Stats::Int count = 0;
    for (const auto& unit : units) {
        if ((unit.spread_charges > 0 || (healers && unit.heal_charges > 0)) &&
            !unit.melee.delayed_death) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b814f0
Simulation::Stats::Int Stats::GetNumCorps() const {
    return Simulation::Stats::combat_count(*this, Simulation::Stats::land, Simulation::Stats::Formation::corps);
}

// Linux XP2 RVA 0x2b81610
Simulation::Stats::Int Stats::GetNumArmy() const {
    return Simulation::Stats::combat_count(*this, Simulation::Stats::land, Simulation::Stats::Formation::army);
}

// Linux XP2 RVA 0x2b81730
Simulation::Stats::Int Stats::GetNumFleet() const {
    return Simulation::Stats::combat_count(*this, Simulation::Stats::sea, Simulation::Stats::Formation::corps);
}

// Linux XP2 RVA 0x2b81850
Simulation::Stats::Int Stats::GetNumArmada() const {
    return Simulation::Stats::combat_count(*this, Simulation::Stats::sea, Simulation::Stats::Formation::army);
}

// Linux XP2 RVA 0x2b81a70
Simulation::Stats::Int Stats::GetMaxMeleeStrengthTrained() const {
    return Simulation::Stats::required(player).max_melee;
}

// Linux XP2 RVA 0x2b81a80
Simulation::Stats::Int Stats::GetMaxRangedStrengthTrained(Simulation::Stats::Int minimum_city_strike) const {
    return std::max(Simulation::Stats::required(player).max_ranged, minimum_city_strike);
}

// Linux XP2 RVA 0x2b81aa0
Simulation::Stats::Int Stats::GetMaxBombardStrengthTrained() const {
    return history.max_bombard;
}

// Linux XP2 RVA 0x2b81c30
void Stats::UpdateMaxBombardStrengthTrained(Simulation::Stats::Int strength) {
    if (strength > history.max_bombard) history.max_bombard = strength;
}

// Linux XP2 RVA 0x2b81b60
bool Stats::IsUnitAffectMaxStrengthStats(Simulation::Stats::Int type) const {
    if (static_cast<std::size_t>(type) >= definitions.size()) return false;
    const auto& row = definitions[type];
    return row.domain != Simulation::Stats::air && !row.exclude_from_strength && row.can_form.value_or(true);
}

// Linux XP2 RVA 0x2b81c50
void Stats::IncrementNumUnitsConstructed(Simulation::Stats::Int type) {
    if (static_cast<std::size_t>(type) >= definitions.size()) return;
    auto& count = constructed.at(type);
    count = Simulation::Stats::add(count, 1);
}

// Linux XP2 RVA 0x2b81d00
Simulation::Stats::Int Stats::GetNumUnitsConstructed(Simulation::Stats::Int type) const {
    return static_cast<std::size_t>(type) < constructed.size() ? constructed[type] : 0;
}

// Linux XP2 RVA 0x2b81af0
void Stats::UnitConstructed(const Simulation::Stats::Unit& unit) {
    Simulation::Stats::record_strength(*this, unit);
    IncrementNumUnitsConstructed(unit.type);
}

// Linux XP2 RVA 0x2b81c90
void Stats::UnitUpgraded(const Simulation::Stats::Unit& unit) {
    Simulation::Stats::record_strength(*this, unit);
}

// Linux XP2 RVA 0x2b7f910
void Stats::OnCityTransferred(Simulation::Stats::Int city_owner, Simulation::Stats::Int other_player, Simulation::Stats::Hash transfer) {
    if (transfer != 0xd3fb88ac) return;
    if (city_owner == congress.id) history.revolted = Simulation::Stats::add(history.revolted, 1);
    else if (other_player == congress.id) history.annexed = Simulation::Stats::add(history.annexed, 1);
}

// Linux XP2 RVA 0x2849bf0
void Stats::ChangeBarbariansKilled(Simulation::Stats::Int delta) {
    history.barbarians = Simulation::Stats::add(history.barbarians, delta);
}

// Linux XP2 RVA 0x263d280
void Stats::ChangeBarbarianCampsCleared(Simulation::Stats::Int delta) {
    history.camps = Simulation::Stats::add(history.camps, delta);
}

// Linux XP2 RVA 0x28e0a50
void Stats::ChangeNumPillagedTiles(Simulation::Stats::Int delta) {
    auto& tiles = Simulation::Stats::required(score).tiles_pillaged;
    tiles = Simulation::Stats::add(tiles, delta);
}

// Linux XP2 RVA 0x2b820a0
void Stats::ChangeWMDCityHits(Simulation::Stats::Int delta) {
    history.city_hits = Simulation::Stats::add(history.city_hits, delta);
    if (city_hits_changed) city_hits_changed(congress.id, history.city_hits);
}

// Linux XP2 RVA 0x2b83620
void Stats::ChangeGoldSpentLevying(Simulation::Stats::Int delta) {
    history.levy_gold = Simulation::Stats::add(history.levy_gold, delta);
}

// Linux XP2 RVA 0x2b83650
void Stats::ChangeEmergenciesJoined(Simulation::Stats::Int delta) {
    history.emergencies = Simulation::Stats::add(history.emergencies, delta);
}

// Linux XP2 RVA 0x2b84b80
void Stats::AddWonderLostPlot(Simulation::Stats::Int index) {
    lost_plots.push_back(index);
}

// Linux XP2 RVA 0x2b84ba0
bool Stats::IsWonderLostPlot(Simulation::Stats::Int index) const {
    return std::ranges::find(lost_plots, index) != lost_plots.end();
}

// Linux XP2 RVA 0x2b84830
void Stats::OnPlayerRemovedPlotFeature(Simulation::Stats::Int owner, Simulation::Stats::Int) {
    if (!Simulation::Stats::met_other(*this, owner)) return;
    auto& count = history.observations.removed.at(owner);
    count = Simulation::Stats::add(count, 1);
}

// Linux XP2 RVA 0x2b848c0
void Stats::OnNationalParkConstructed(Simulation::Stats::Int owner, Simulation::PlotCoord) {
    if (!Simulation::Stats::met_other(*this, owner)) return;
    auto& count = history.observations.parks.at(owner);
    count = Simulation::Stats::add(count, 1);
}

// Linux XP2 RVA 0x2b84940
void Stats::OnPlayerPlacedFeature(Simulation::Stats::Int, Simulation::Stats::Int) {}

// Linux XP2 RVA 0x2b84950
void Stats::OnPlayerPlacedForest(Simulation::Stats::Int owner, Simulation::Stats::Int feature, Simulation::Stats::Int forest) {
    if (feature != forest || !Simulation::Stats::met_other(*this, owner)) return;
    auto& count = history.observations.forests.at(owner);
    count = Simulation::Stats::add(count, 1);
}

// Linux XP2 RVA 0x2b84a00
void Stats::OnPlayerBuiltWMD(Simulation::Stats::Int owner, Simulation::Stats::Int delta) {
    if (!Simulation::Stats::met_other(*this, owner)) return;
    auto& count = history.observations.known_wmd.at(owner);
    count = Simulation::Stats::add(count, delta);
}

// Linux XP2 RVA 0x2b84ab0
void Stats::OnPlayerClearedBanditCamp(Simulation::Stats::Int improvement, const Simulation::Combat::MeleeUnit& unit, Simulation::Stats::Int camp) {
    if (unit.owner == congress.id || camp == -1 || camp != improvement ||
        !congress.met.contains(unit.owner)) return;
    auto& count = history.observations.camps.at(unit.owner);
    count = Simulation::Stats::add(count, 1);
}

// Linux XP2 RVA 0x2ab7730
void Stats::ChangeMetCityStateWarCounts(Simulation::Stats::Int other, Simulation::Stats::Int delta) {
    auto& count = history.observations.wars.at(other);
    count = Simulation::Stats::add(count, delta);
}

// Linux XP2 RVA 0x2ab77d0
void Stats::ChangePlayerRevived(Simulation::Stats::Int other, bool value) {
    history.observations.revived.at(other) = value;
}

// Linux XP2 RVA 0x27ea8d0
bool Stats::GetHasRevivedPlayer(Simulation::Stats::Int other) const {
    return history.observations.revived.at(other) != 0;
}

// Linux XP2 RVA 0x2b7f9c0
void Stats::OnRandomEventDamage(std::optional<Simulation::Stats::Hash> effect, std::span<const Simulation::Stats::Damage> by_player) {
    if (!ever_alive || scratch || !effect) return;
    Simulation::Stats::Damage* total;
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
    total->fertility = Simulation::Stats::add(total->fertility, change.fertility);
    total->population = Simulation::Stats::add(total->population, change.population);
    total->tiles = Simulation::Stats::add(total->tiles, change.tiles);
    total->units = Simulation::Stats::add(total->units, change.units);
}

// Linux XP2 RVA 0x24292f0
Simulation::Stats::Int Stats::GetNumCitiesRevolted() const {
    return history.revolted;
}

// Linux XP2 RVA 0x24292e0
Simulation::Stats::Int Stats::GetNumCitiesAnnexed() const {
    return history.annexed;
}

// Linux XP2 RVA 0x2b835d0
Simulation::Stats::Int Stats::GetTotalCitiesLostToDisloyalty() const {
    return history.lost_disloyalty;
}

// Linux XP2 RVA 0x2b835e0
Simulation::Stats::Int Stats::GetTotalCitiesGainedFromDisloyalty() const {
    return history.gained_disloyalty;
}

// Linux XP2 RVA 0x2b835f0
Simulation::Stats::Int Stats::GetTotalNumberOfAlliancesFormed() const {
    return history.alliances;
}

// Linux XP2 RVA 0x2b83600
Simulation::Stats::Int Stats::GetTotalNumberOfEmergencyAlliancesFormed() const {
    return history.emergency_alliances;
}

// Linux XP2 RVA 0x2b838c0
Simulation::Stats::Int Stats::GetTotalGovernorsAppointed() const {
    return history.governors;
}

// Linux XP2 RVA 0x2b838d0
Simulation::Stats::Int Stats::GetTotalGovernorAssignments() const {
    return history.assignments;
}

// Linux XP2 RVA 0x2425d20
Simulation::Stats::Int Stats::GetBarbariansKilled() const {
    return history.barbarians;
}

// Linux XP2 RVA 0x2425d30
Simulation::Stats::Int Stats::GetBarbarianCampsCleared() const {
    return history.camps;
}

// Linux XP2 RVA 0x2425f30
Simulation::Stats::Int Stats::GetWMDCityHits() const {
    return history.city_hits;
}

// Linux XP2 RVA 0x2b83610
Simulation::Stats::Int Stats::GetGoldSpentLevying() const {
    return history.levy_gold;
}

// Linux XP2 RVA 0x2b83640
Simulation::Stats::Int Stats::GetEmergenciesJoined() const {
    return history.emergencies;
}

// Linux XP2 RVA 0x2b838e0
Simulation::Stats::Int Stats::GetFertilityAddedByDroughts() const {
    return history.drought.fertility;
}

// Linux XP2 RVA 0x2b838f0
Simulation::Stats::Int Stats::GetTilesDamagedByDroughts() const {
    return history.drought.tiles;
}

// Linux XP2 RVA 0x2b83900
Simulation::Stats::Int Stats::GetPopulationLostByDroughts() const {
    return history.drought.population;
}

// Linux XP2 RVA 0x2b83910
Simulation::Stats::Int Stats::GetUnitsKilledByDroughts() const {
    return history.drought.units;
}

// Linux XP2 RVA 0x2b83920
Simulation::Stats::Int Stats::GetFertilityAddedByFloods() const {
    return history.flood.fertility;
}

// Linux XP2 RVA 0x2b83930
Simulation::Stats::Int Stats::GetTilesDamagedByFloods() const {
    return history.flood.tiles;
}

// Linux XP2 RVA 0x2b83940
Simulation::Stats::Int Stats::GetPopulationLostByFloods() const {
    return history.flood.population;
}

// Linux XP2 RVA 0x2b83950
Simulation::Stats::Int Stats::GetUnitsKilledByFloods() const {
    return history.flood.units;
}

// Linux XP2 RVA 0x2b83960
Simulation::Stats::Int Stats::GetFertilityAddedByStorms() const {
    return history.storm.fertility;
}

// Linux XP2 RVA 0x2b83970
Simulation::Stats::Int Stats::GetTilesDamagedByStorms() const {
    return history.storm.tiles;
}

// Linux XP2 RVA 0x2b83980
Simulation::Stats::Int Stats::GetPopulationLostByStorms() const {
    return history.storm.population;
}

// Linux XP2 RVA 0x2b83990
Simulation::Stats::Int Stats::GetUnitsKilledByStorms() const {
    return history.storm.units;
}

// Linux XP2 RVA 0x2b839a0
Simulation::Stats::Int Stats::GetFertilityAddedByVolcanos() const {
    return history.volcano.fertility;
}

// Linux XP2 RVA 0x2b839b0
Simulation::Stats::Int Stats::GetTilesDamagedByVolcanos() const {
    return history.volcano.tiles;
}

// Linux XP2 RVA 0x2b839c0
Simulation::Stats::Int Stats::GetPopulationLostByVolcanos() const {
    return history.volcano.population;
}

// Linux XP2 RVA 0x2b839d0
Simulation::Stats::Int Stats::GetUnitsKilledByVolcanos() const {
    return history.volcano.units;
}

// Linux XP2 RVA 0x2b848a0
Simulation::Stats::Int Stats::GetMetOtherPlayerPlotFeatureRemovedCount(Simulation::Stats::Int other) const {
    return history.observations.removed.at(other);
}

// Linux XP2 RVA 0x2b84920
Simulation::Stats::Int Stats::GetMetOtherPlayerParkConstructedCount(Simulation::Stats::Int other) const {
    return history.observations.parks.at(other);
}

// Linux XP2 RVA 0x2b849e0
Simulation::Stats::Int Stats::GetMetOtherPlayerPlacedForestCount(Simulation::Stats::Int other) const {
    return history.observations.forests.at(other);
}

// Linux XP2 RVA 0x2b84a90
Simulation::Stats::Int Stats::GetOtherPlayerKnownWMDCount(Simulation::Stats::Int other) const {
    return history.observations.known_wmd.at(other);
}

// Linux XP2 RVA 0x2b84b60
Simulation::Stats::Int Stats::GetMetOtherPlayerClearedBanditCampCount(Simulation::Stats::Int other) const {
    return history.observations.camps.at(other);
}

// Linux XP2 RVA 0x2425420
Simulation::Stats::Int Stats::GetMetCityStateWarCounts(Simulation::Stats::Int other) const {
    return history.observations.wars.at(other);
}

// Linux XP2 RVA 0x2b82300
Simulation::Stats::Int Stats::GetNumDistrictsPossible(const Simulation::FoundCity::Player& owner, Simulation::Stats::Int population_per) {
    Simulation::Stats::Int total = 0;
    for (auto it = owner.Begin(); it != owner.End(); ++it) {
        const auto& city = it->second;
        const auto& districts = Simulation::Stats::required(city.GetDistricts().production);
        total = Simulation::Stats::add(total, districts.GetNumAllowedDistricts(city.city, population_per));
    }
    return total;
}

// XP2 pending 0x2b7f0e0
void Stats::Destruct() {
    /* XP2 assembly
    0x2b7f0e0: push   r14
    0x2b7f0e2: push   rbx
    0x2b7f0e3: push   rax
    0x2b7f0e4: mov    rbx,rdi
    0x2b7f0e7: call   1e6dbd0 <GameCore::Player::Stats::Uninitialize()@plt>
    0x2b7f0ec: lea    rdi,[rbx+0xe38]
    0x2b7f0f3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2b7f0f8: lea    rdi,[rbx+0xe28]
    0x2b7f0ff: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2b7f104: lea    rdi,[rbx+0xe08]
    0x2b7f10b: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f110: lea    rdi,[rbx+0xdf0]
    0x2b7f117: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f11c: lea    rdi,[rbx+0xdd8]
    0x2b7f123: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f128: lea    rdi,[rbx+0xdc0]
    0x2b7f12f: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f134: lea    rdi,[rbx+0xda8]
    0x2b7f13b: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f140: lea    rdi,[rbx+0xd90]
    0x2b7f147: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f14c: lea    rdi,[rbx+0xd78]
    0x2b7f153: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f158: lea    rdi,[rbx+0xd60]
    0x2b7f15f: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f164: lea    rdi,[rbx+0xd48]
    0x2b7f16b: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f170: lea    rdi,[rbx+0xd30]
    0x2b7f177: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f17c: lea    rdi,[rbx+0xd18]
    0x2b7f183: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f188: lea    rdi,[rbx+0xd00]
    0x2b7f18f: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f194: lea    rdi,[rbx+0xce8]
    0x2b7f19b: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f1a0: lea    rdi,[rbx+0xcd0]
    0x2b7f1a7: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f1ac: lea    rdi,[rbx+0xcb8]
    0x2b7f1b3: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f1b8: lea    rdi,[rbx+0xca0]
    0x2b7f1bf: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f1c4: lea    rdi,[rbx+0xb68]
    0x2b7f1cb: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f1d0: lea    rdi,[rbx+0xa30]
    0x2b7f1d7: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f1dc: lea    rdi,[rbx+0x8f8]
    0x2b7f1e3: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f1e8: lea    rdi,[rbx+0x7c0]
    0x2b7f1ef: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f1f4: lea    rdi,[rbx+0x688]
    0x2b7f1fb: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f200: lea    rdi,[rbx+0x550]
    0x2b7f207: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f20c: lea    rdi,[rbx+0x418]
    0x2b7f213: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f218: lea    rdi,[rbx+0x3f0]
    0x2b7f21f: call   1e4ac10 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f224: lea    rdi,[rbx+0x3c0]
    0x2b7f22b: call   1e24f10 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f230: lea    rdi,[rbx+0x390]
    0x2b7f237: call   1e24f10 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f23c: lea    rdi,[rbx+0x360]
    0x2b7f243: call   1e24f10 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f248: lea    rdi,[rbx+0x348]
    0x2b7f24f: call   1eff4f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f254: lea    rdi,[rbx+0x330]
    0x2b7f25b: call   1eff4f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f260: lea    rdi,[rbx+0x318]
    0x2b7f267: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f26c: lea    rdi,[rbx+0x300]
    0x2b7f273: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f278: lea    rdi,[rbx+0x2e8]
    0x2b7f27f: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f284: lea    rdi,[rbx+0x2d0]
    0x2b7f28b: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f290: lea    rdi,[rbx+0x2b8]
    0x2b7f297: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f29c: lea    rdi,[rbx+0x278]
    0x2b7f2a3: call   1e62cf0 <FAutoVariable<TrackedValue, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f2a8: lea    rdi,[rbx+0x260]
    0x2b7f2af: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f2b4: lea    rdi,[rbx+0x248]
    0x2b7f2bb: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f2c0: lea    rdi,[rbx+0x230]
    0x2b7f2c7: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f2cc: lea    rdi,[rbx+0x218]
    0x2b7f2d3: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f2d8: lea    rdi,[rbx+0x200]
    0x2b7f2df: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f2e4: lea    rdi,[rbx+0x1e8]
    0x2b7f2eb: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f2f0: lea    rdi,[rbx+0x1d0]
    0x2b7f2f7: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f2fc: lea    rdi,[rbx+0x1b8]
    0x2b7f303: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f308: lea    rdi,[rbx+0x1a0]
    0x2b7f30f: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f314: lea    rdi,[rbx+0x188]
    0x2b7f31b: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f320: lea    rdi,[rbx+0x170]
    0x2b7f327: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f32c: lea    rdi,[rbx+0x158]
    0x2b7f333: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f338: lea    rdi,[rbx+0x140]
    0x2b7f33f: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f344: lea    rdi,[rbx+0x128]
    0x2b7f34b: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f350: lea    rdi,[rbx+0x110]
    0x2b7f357: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f35c: lea    rdi,[rbx+0xf8]
    0x2b7f363: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f368: lea    rdi,[rbx+0xe0]
    0x2b7f36f: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f374: lea    rdi,[rbx+0xc8]
    0x2b7f37b: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f380: lea    rdi,[rbx+0xb0]
    0x2b7f387: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f38c: lea    rdi,[rbx+0x98]
    0x2b7f393: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f398: mov    rdi,rbx
    0x2b7f39b: add    rsp,0x8
    0x2b7f39f: pop    rbx
    0x2b7f3a0: pop    r14
    0x2b7f3a2: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2b7f3a7: mov    r14,rax
    0x2b7f3aa: lea    rdi,[rbx+0xe38]
    0x2b7f3b1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2b7f3b6: lea    rdi,[rbx+0xe28]
    0x2b7f3bd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2b7f3c2: lea    rdi,[rbx+0xe08]
    0x2b7f3c9: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f3ce: lea    rdi,[rbx+0xdf0]
    0x2b7f3d5: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f3da: lea    rdi,[rbx+0xdd8]
    0x2b7f3e1: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f3e6: lea    rdi,[rbx+0xdc0]
    0x2b7f3ed: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f3f2: lea    rdi,[rbx+0xda8]
    0x2b7f3f9: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f3fe: lea    rdi,[rbx+0xd90]
    0x2b7f405: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f40a: lea    rdi,[rbx+0xd78]
    0x2b7f411: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f416: lea    rdi,[rbx+0xd60]
    0x2b7f41d: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f422: lea    rdi,[rbx+0xd48]
    0x2b7f429: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f42e: lea    rdi,[rbx+0xd30]
    0x2b7f435: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f43a: lea    rdi,[rbx+0xd18]
    0x2b7f441: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f446: lea    rdi,[rbx+0xd00]
    0x2b7f44d: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f452: lea    rdi,[rbx+0xce8]
    0x2b7f459: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f45e: lea    rdi,[rbx+0xcd0]
    0x2b7f465: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f46a: lea    rdi,[rbx+0xcb8]
    0x2b7f471: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f476: lea    rdi,[rbx+0xca0]
    0x2b7f47d: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f482: lea    rdi,[rbx+0xb68]
    0x2b7f489: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f48e: lea    rdi,[rbx+0xa30]
    0x2b7f495: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f49a: lea    rdi,[rbx+0x8f8]
    0x2b7f4a1: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f4a6: lea    rdi,[rbx+0x7c0]
    0x2b7f4ad: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f4b2: lea    rdi,[rbx+0x688]
    0x2b7f4b9: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f4be: lea    rdi,[rbx+0x550]
    0x2b7f4c5: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f4ca: lea    rdi,[rbx+0x418]
    0x2b7f4d1: call   1fb4a60 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64u, 1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f4d6: lea    rdi,[rbx+0x3f0]
    0x2b7f4dd: call   1e4ac10 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f4e2: lea    rdi,[rbx+0x3c0]
    0x2b7f4e9: call   1e24f10 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f4ee: lea    rdi,[rbx+0x390]
    0x2b7f4f5: call   1e24f10 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f4fa: lea    rdi,[rbx+0x360]
    0x2b7f501: call   1e24f10 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f506: lea    rdi,[rbx+0x348]
    0x2b7f50d: call   1eff4f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f512: lea    rdi,[rbx+0x330]
    0x2b7f519: call   1eff4f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f51e: lea    rdi,[rbx+0x318]
    0x2b7f525: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f52a: lea    rdi,[rbx+0x300]
    0x2b7f531: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f536: lea    rdi,[rbx+0x2e8]
    0x2b7f53d: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f542: lea    rdi,[rbx+0x2d0]
    0x2b7f549: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f54e: lea    rdi,[rbx+0x2b8]
    0x2b7f555: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f55a: lea    rdi,[rbx+0x278]
    0x2b7f561: call   1e62cf0 <FAutoVariable<TrackedValue, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f566: lea    rdi,[rbx+0x260]
    0x2b7f56d: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f572: lea    rdi,[rbx+0x248]
    0x2b7f579: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f57e: lea    rdi,[rbx+0x230]
    0x2b7f585: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f58a: lea    rdi,[rbx+0x218]
    0x2b7f591: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f596: lea    rdi,[rbx+0x200]
    0x2b7f59d: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f5a2: lea    rdi,[rbx+0x1e8]
    0x2b7f5a9: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f5ae: lea    rdi,[rbx+0x1d0]
    0x2b7f5b5: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f5ba: lea    rdi,[rbx+0x1b8]
    0x2b7f5c1: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f5c6: lea    rdi,[rbx+0x1a0]
    0x2b7f5cd: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f5d2: lea    rdi,[rbx+0x188]
    0x2b7f5d9: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f5de: lea    rdi,[rbx+0x170]
    0x2b7f5e5: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f5ea: lea    rdi,[rbx+0x158]
    0x2b7f5f1: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f5f6: lea    rdi,[rbx+0x140]
    0x2b7f5fd: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f602: lea    rdi,[rbx+0x128]
    0x2b7f609: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f60e: lea    rdi,[rbx+0x110]
    0x2b7f615: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f61a: lea    rdi,[rbx+0xf8]
    0x2b7f621: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f626: lea    rdi,[rbx+0xe0]
    0x2b7f62d: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f632: lea    rdi,[rbx+0xc8]
    0x2b7f639: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f63e: lea    rdi,[rbx+0xb0]
    0x2b7f645: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f64a: lea    rdi,[rbx+0x98]
    0x2b7f651: call   1e26bb0 <FAutoVariable<int, GameCore::Player::Stats>::~FAutoVariable()@plt>
    0x2b7f656: mov    rdi,rbx
    0x2b7f659: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2b7f65e: mov    rdi,r14
    0x2b7f661: call   1fcd1f0 <__clang_call_terminate>
    */
    ::xp2::unimplemented(0x2b7f0e0);
}

} // namespace GameCore::Player

namespace Simulation::Stats {

namespace {
auto city_roster(const Initialization::GrantPlayer& owner, const Initialization::Initializer& game) {
    const auto& instance = required(game.GetPlayer(owner.religion.id));
    const auto* roster = instance.GetCities();
    // Before turn activation Lua can create cities in the map's shared store.
    if (!roster && game.GetMap()) {
        const auto& players = game.GetMap()->GetCities().players;
        if (const auto it = players.find(instance.GetID()); it != players.end()) roster = &it->second;
    }
    return roster;
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b80640
int Stats::GetNumCitiesOnLandmassOfSize(int minimum, int maximum) const {
    const auto& owner = Simulation::Stats::required(GetPlayer());
    const auto& game = Simulation::Stats::required(owner.grants).game;
    const auto* roster = Simulation::Stats::city_roster(owner, game);
    if (!roster) return 0;
    int count = 0;
    for (auto it = roster->Begin(); it != roster->End(); ++it) {
        const auto location = it->second.GetLocation();
        const auto& map = Simulation::Stats::required(game.GetMap());
        const auto& plot = Simulation::Stats::required(map.grid.GetPlot(location));
        const auto& mass = Simulation::Stats::required(map.View(plot.index).GetLandmass());
        if (mass.GetPlotCount() >= minimum && mass.GetPlotCount() <= maximum) ++count;
    }
    return count;
}

// XP2 pending 0x2b82050
int Stats::GetNumWMDsOfType(GameCore::WMDTypes eWMD) const {
    /* XP2 assembly
    0x2b82050: push   rbp
    0x2b82051: push   rbx
    0x2b82052: sub    rsp,0x18
    0x2b82056: mov    ebp,esi
    0x2b82058: mov    rbx,rdi
    0x2b8205b: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x2b82060: mov    rdi,rbx
    0x2b82063: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b82068: mov    rdi,rax
    0x2b8206b: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x2b82070: mov    rbx,rsp
    0x2b82073: mov    rdi,rbx
    0x2b82076: mov    rsi,rax
    0x2b82079: call   1f7bf60 <GameCore::Player::WMDs::GetWMDs() const@plt>
    0x2b8207e: movsxd rsi,ebp
    0x2b82081: mov    rdi,rbx
    0x2b82084: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2b82089: mov    ebp,DWORD PTR [rax]
    0x2b8208b: mov    rdi,rbx
    0x2b8208e: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2b82093: mov    eax,ebp
    0x2b82095: add    rsp,0x18
    0x2b82099: pop    rbx
    0x2b8209a: pop    rbp
    0x2b8209b: ret
    */
    ::xp2::unimplemented(0x2b82050);
}

// Linux XP2 RVA 0x2b828b0
int Stats::GetNumMyCitiesFollowingSpecificReligion(GameCore::ReligionTypes eReligion) const {
    if (Simulation::Stats::Int(eReligion) == -1) return 0;
    const auto& owner = Simulation::Stats::required(GetPlayer());
    const auto* roster = Simulation::Stats::city_roster(owner, Simulation::Stats::required(owner.grants).game);
    if (!roster) return 0;
    int count = 0;
    for (auto it = roster->Begin(); it != roster->End(); ++it)
        if (it->second.GetReligion().GetMajorityReligion() == Simulation::Stats::Int(eReligion)) ++count;
    return count;
}

// XP2 pending 0x2b839e0
void Stats::LogStats() {
    /* XP2 assembly
    0x2b839e0: push   rbp
    0x2b839e1: push   r15
    0x2b839e3: push   r14
    0x2b839e5: push   r13
    0x2b839e7: push   r12
    0x2b839e9: push   rbx
    0x2b839ea: sub    rsp,0x158
    0x2b839f1: mov    r14,rdi
    0x2b839f4: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b839f9: mov    rbp,QWORD PTR [rax]
    0x2b839fc: lea    rdx,[rip+0x3e45b9]        # 2f67fbc <Serialization::CurrentVersion+0x6f0>
    0x2b83a03: lea    r8,[rip+0x3e43c7]        # 2f67dd1 <Serialization::CurrentVersion+0x505>
    0x2b83a0a: mov    esi,0x766d2969
    0x2b83a0f: xor    ecx,ecx
    0x2b83a11: mov    rdi,rax
    0x2b83a14: call   QWORD PTR [rbp+0x40]
    0x2b83a17: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b83a1c: mov    rcx,QWORD PTR [rax]
    0x2b83a1f: mov    esi,0x766d2969
    0x2b83a24: mov    edx,0x1
    0x2b83a29: mov    rdi,rax
    0x2b83a2c: call   QWORD PTR [rcx+0x28]
    0x2b83a2f: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b83a34: mov    rbp,QWORD PTR [rax]
    0x2b83a37: lea    rdx,[rip+0x3e45c2]        # 2f68000 <Serialization::CurrentVersion+0x734>
    0x2b83a3e: lea    r8,[rip+0x3e4454]        # 2f67e99 <Serialization::CurrentVersion+0x5cd>
    0x2b83a45: mov    esi,0x3792ef4
    0x2b83a4a: xor    ecx,ecx
    0x2b83a4c: mov    rdi,rax
    0x2b83a4f: call   QWORD PTR [rbp+0x40]
    0x2b83a52: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b83a57: mov    rcx,QWORD PTR [rax]
    0x2b83a5a: mov    esi,0x3792ef4
    0x2b83a5f: mov    edx,0x1
    0x2b83a64: mov    rdi,rax
    0x2b83a67: call   QWORD PTR [rcx+0x28]
    0x2b83a6a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b83a6f: mov    rcx,QWORD PTR [rax]
    0x2b83a72: mov    esi,0x766d2969
    0x2b83a77: mov    rdi,rax
    0x2b83a7a: call   QWORD PTR [rcx+0x48]
    0x2b83a7d: mov    r12,rax
    0x2b83a80: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b83a85: mov    rcx,QWORD PTR [rax]
    0x2b83a88: mov    esi,0x3792ef4
    0x2b83a8d: mov    rdi,rax
    0x2b83a90: call   QWORD PTR [rcx+0x48]
    0x2b83a93: mov    r15,rax
    0x2b83a96: test   r12,r12
    0x2b83a99: je     2b83f40
    0x2b83a9f: test   r15,r15
    0x2b83aa2: je     2b83f40
    0x2b83aa8: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2b83aad: mov    rdi,rax
    0x2b83ab0: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2b83ab5: mov    rbp,rax
    0x2b83ab8: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x2b83abd: mov    rbx,rax
    0x2b83ac0: mov    rdi,r14
    0x2b83ac3: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83ac8: mov    rdi,rax
    0x2b83acb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2b83ad0: mov    rdi,rbp
    0x2b83ad3: mov    esi,eax
    0x2b83ad5: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2b83ada: mov    rdi,rax
    0x2b83add: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2b83ae2: mov    rdi,rbx
    0x2b83ae5: mov    esi,eax
    0x2b83ae7: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x2b83aec: mov    rbp,rax
    0x2b83aef: test   rbp,rbp
    0x2b83af2: je     2b83f40
    0x2b83af8: mov    rax,QWORD PTR [r12]
    0x2b83afc: mov    r13,QWORD PTR [rax+0x10]
    0x2b83b00: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2b83b05: mov    rdi,rax
    0x2b83b08: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2b83b0d: mov    DWORD PTR [rsp+0x38],eax
    0x2b83b11: mov    rdi,rbp
    0x2b83b14: call   1f1ca90 <GameCore::Definition::Civilization::GetTypeName() const@plt>
    0x2b83b19: lea    rbx,[rsp+0xd8]
    0x2b83b21: mov    rdi,rbx
    0x2b83b24: mov    rsi,rax
    0x2b83b27: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2b83b2c: mov    rdi,rbx
    0x2b83b2f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2b83b34: mov    QWORD PTR [rsp+0x30],rax
    0x2b83b39: mov    rdi,r14
    0x2b83b3c: call   1e34c60 <GameCore::Player::Stats::GetNumCities() const@plt>
    0x2b83b41: mov    DWORD PTR [rsp+0x28],eax
    0x2b83b45: mov    rdi,r14
    0x2b83b48: call   1f5d650 <GameCore::Player::Stats::GetPopulation() const@plt>
    0x2b83b4d: mov    DWORD PTR [rsp+0x1c],eax
    0x2b83b51: mov    rdi,r14
    0x2b83b54: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83b59: mov    rdi,rax
    0x2b83b5c: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2b83b61: xor    esi,esi
    0x2b83b63: mov    rdi,rax
    0x2b83b66: call   1e843a0 <GameCore::Player::Techs::GetNumTechsResearched(bool) const@plt>
    0x2b83b6b: mov    ebx,eax
    0x2b83b6d: mov    rdi,r14
    0x2b83b70: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83b75: mov    rdi,rax
    0x2b83b78: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2b83b7d: xor    esi,esi
    0x2b83b7f: mov    rdi,rax
    0x2b83b82: call   1f81e00 <GameCore::Player::Culture::GetNumCivicsCompleted(bool) const@plt>
    0x2b83b87: mov    QWORD PTR [rsp+0x20],rax
    0x2b83b8c: mov    rdi,r14
    0x2b83b8f: call   1e22aa0 <GameCore::Player::Stats::GetNumLandUnits() const@plt>
    0x2b83b94: mov    QWORD PTR [rsp+0xd0],rax
    0x2b83b9c: mov    rdi,r14
    0x2b83b9f: call   1f96450 <GameCore::Player::Stats::GetNumCorps() const@plt>
    0x2b83ba4: mov    QWORD PTR [rsp+0xc8],rax
    0x2b83bac: mov    rdi,r14
    0x2b83baf: call   1ec09c0 <GameCore::Player::Stats::GetNumArmy() const@plt>
    0x2b83bb4: mov    QWORD PTR [rsp+0xc0],rax
    0x2b83bbc: mov    rdi,r14
    0x2b83bbf: call   1ed2160 <GameCore::Player::Stats::GetNumNavalUnits() const@plt>
    0x2b83bc4: mov    QWORD PTR [rsp+0xb8],rax
    0x2b83bcc: mov    rdi,r14
    0x2b83bcf: call   1e70b70 <GameCore::Player::Stats::GetNumOwnedTiles() const@plt>
    0x2b83bd4: mov    QWORD PTR [rsp+0xb0],rax
    0x2b83bdc: mov    rdi,r14
    0x2b83bdf: call   1e371f0 <GameCore::Player::Stats::GetNumImprovedTiles() const@plt>
    0x2b83be4: mov    QWORD PTR [rsp+0xa8],rax
    0x2b83bec: mov    rdi,r14
    0x2b83bef: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83bf4: mov    rdi,rax
    0x2b83bf7: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2b83bfc: lea    rdi,[rsp+0x18]
    0x2b83c01: mov    rsi,rax
    0x2b83c04: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x2b83c09: lea    rdi,[rsp+0x18]
    0x2b83c0e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83c13: mov    QWORD PTR [rsp+0xa0],rax
    0x2b83c1b: mov    rdi,r14
    0x2b83c1e: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83c23: mov    rdi,rax
    0x2b83c26: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2b83c2b: lea    rdi,[rsp+0x10]
    0x2b83c30: mov    rsi,rax
    0x2b83c33: call   1fb9728 <GameCore::Player::Religion::GetFaithBalance() const@plt>
    0x2b83c38: lea    rdi,[rsp+0x10]
    0x2b83c3d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83c42: mov    QWORD PTR [rsp+0x98],rax
    0x2b83c4a: mov    rdi,r14
    0x2b83c4d: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83c52: mov    rdi,rax
    0x2b83c55: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x2b83c5a: lea    rdi,[rsp+0x8]
    0x2b83c5f: mov    rsi,rax
    0x2b83c62: call   1fb9070 <GameCore::Player::Techs::GetScienceYield() const@plt>
    0x2b83c67: mov    QWORD PTR [rsp+0x88],rbx
    0x2b83c6f: lea    rdi,[rsp+0x8]
    0x2b83c74: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83c79: mov    QWORD PTR [rsp+0x90],rax
    0x2b83c81: mov    rdi,r14
    0x2b83c84: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83c89: mov    rdi,rax
    0x2b83c8c: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2b83c91: lea    rdi,[rsp+0x60]
    0x2b83c96: mov    rsi,rax
    0x2b83c99: call   1fb9620 <GameCore::Player::Culture::GetCultureYield() const@plt>
    0x2b83c9e: mov    QWORD PTR [rsp+0x80],r13
    0x2b83ca6: lea    rdi,[rsp+0x60]
    0x2b83cab: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83cb0: mov    r13d,eax
    0x2b83cb3: mov    rdi,r14
    0x2b83cb6: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83cbb: mov    rdi,rax
    0x2b83cbe: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2b83cc3: lea    rdi,[rsp+0x58]
    0x2b83cc8: mov    rsi,rax
    0x2b83ccb: call   1fb95d0 <GameCore::Player::Treasury::GetGoldYield() const@plt>
    0x2b83cd0: mov    QWORD PTR [rsp+0x70],rbp
    0x2b83cd5: lea    rdi,[rsp+0x58]
    0x2b83cda: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83cdf: mov    QWORD PTR [rsp+0x78],rax
    0x2b83ce4: mov    rdi,r14
    0x2b83ce7: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83cec: mov    rdi,rax
    0x2b83cef: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2b83cf4: lea    rdi,[rsp+0x50]
    0x2b83cf9: mov    rsi,rax
    0x2b83cfc: call   1fb9630 <GameCore::Player::Religion::GetFaithYield() const@plt>
    0x2b83d01: mov    QWORD PTR [rsp+0x68],r15
    0x2b83d06: lea    rdi,[rsp+0x50]
    0x2b83d0b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83d10: mov    ebp,eax
    0x2b83d12: mov    rax,QWORD PTR [rip+0xf88b3f]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x2b83d19: mov    edx,DWORD PTR [rax]
    0x2b83d1b: lea    rdi,[rsp+0x48]
    0x2b83d20: xor    ecx,ecx
    0x2b83d22: mov    rsi,r14
    0x2b83d25: call   1eba5f0 <GameCore::Player::Stats::GetYield(GameCore::YieldTypes, bool) const@plt>
    0x2b83d2a: lea    rdi,[rsp+0x48]
    0x2b83d2f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83d34: mov    r15d,eax
    0x2b83d37: mov    rax,QWORD PTR [rip+0xf92a72]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x2b83d3e: mov    edx,DWORD PTR [rax]
    0x2b83d40: lea    rdi,[rsp+0x40]
    0x2b83d45: xor    ecx,ecx
    0x2b83d47: mov    rsi,r14
    0x2b83d4a: call   1eba5f0 <GameCore::Player::Stats::GetYield(GameCore::YieldTypes, bool) const@plt>
    0x2b83d4f: lea    rdi,[rsp+0x40]
    0x2b83d54: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83d59: mov    ebx,eax
    0x2b83d5b: lea    rsi,[rip+0x3e41d9]        # 2f67f3b <Serialization::CurrentVersion+0x66f>
    0x2b83d62: mov    eax,0x0
    0x2b83d67: mov    rdi,r12
    0x2b83d6a: mov    edx,DWORD PTR [rsp+0x38]
    0x2b83d6e: mov    rcx,QWORD PTR [rsp+0x30]
    0x2b83d73: mov    r8d,DWORD PTR [rsp+0x28]
    0x2b83d78: mov    r9d,DWORD PTR [rsp+0x1c]
    0x2b83d7d: push   rbx
    0x2b83d7e: push   r15
    0x2b83d80: push   rbp
    0x2b83d81: push   QWORD PTR [rsp+0x90]
    0x2b83d88: push   r13
    0x2b83d8a: push   QWORD PTR [rsp+0xb8]
    0x2b83d91: push   QWORD PTR [rsp+0xc8]
    0x2b83d98: push   QWORD PTR [rsp+0xd8]
    0x2b83d9f: push   QWORD PTR [rsp+0xe8]
    0x2b83da6: push   QWORD PTR [rsp+0xf8]
    0x2b83dad: push   QWORD PTR [rsp+0x108]
    0x2b83db4: push   QWORD PTR [rsp+0x118]
    0x2b83dbb: push   QWORD PTR [rsp+0x128]
    0x2b83dc2: push   QWORD PTR [rsp+0x138]
    0x2b83dc9: push   QWORD PTR [rsp+0x90]
    0x2b83dd0: push   QWORD PTR [rsp+0x100]
    0x2b83dd7: call   QWORD PTR [rsp+0x100]
    0x2b83dde: add    rsp,0x80
    0x2b83de5: lea    rdi,[rsp+0xd8]
    0x2b83ded: call   1e2f960 <Localization::String::~String()@plt>
    0x2b83df2: mov    rax,QWORD PTR [rsp+0x68]
    0x2b83df7: mov    rax,QWORD PTR [rax]
    0x2b83dfa: mov    r12,QWORD PTR [rax+0x10]
    0x2b83dfe: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2b83e03: mov    rdi,rax
    0x2b83e06: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2b83e0b: mov    r15d,eax
    0x2b83e0e: mov    rdi,QWORD PTR [rsp+0x70]
    0x2b83e13: call   1f1ca90 <GameCore::Definition::Civilization::GetTypeName() const@plt>
    0x2b83e18: lea    rbx,[rsp+0xd8]
    0x2b83e20: mov    rdi,rbx
    0x2b83e23: mov    rsi,rax
    0x2b83e26: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2b83e2b: mov    rdi,rbx
    0x2b83e2e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2b83e33: mov    r13,rax
    0x2b83e36: mov    rdi,r14
    0x2b83e39: call   1e70b70 <GameCore::Player::Stats::GetNumOwnedTiles() const@plt>
    0x2b83e3e: mov    ebp,eax
    0x2b83e40: lea    rdi,[rsp+0x18]
    0x2b83e45: mov    rsi,r14
    0x2b83e48: call   1e94810 <GameCore::Player::Stats::GetBuildingYields() const@plt>
    0x2b83e4d: lea    rdi,[rsp+0x18]
    0x2b83e52: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83e57: mov    ebx,eax
    0x2b83e59: mov    esi,0x1
    0x2b83e5e: mov    edx,0x1
    0x2b83e63: mov    rdi,r14
    0x2b83e66: call   1e8f050 <GameCore::Player::Stats::GetNumDistrictsCompleted(bool, bool) const@plt>
    0x2b83e6b: mov    QWORD PTR [rsp+0x38],rax
    0x2b83e70: mov    DWORD PTR [rsp+0x20],ebx
    0x2b83e74: mov    DWORD PTR [rsp+0x1c],ebp
    0x2b83e78: mov    QWORD PTR [rsp+0x28],r13
    0x2b83e7d: mov    DWORD PTR [rsp+0x30],r15d
    0x2b83e82: lea    rdi,[rsp+0x10]
    0x2b83e87: mov    rsi,r14
    0x2b83e8a: call   1e35090 <GameCore::Player::Stats::GetPopulationYields() const@plt>
    0x2b83e8f: lea    rdi,[rsp+0x10]
    0x2b83e94: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83e99: mov    r15d,eax
    0x2b83e9c: lea    rdi,[rsp+0x8]
    0x2b83ea1: mov    rsi,r14
    0x2b83ea4: call   1ead810 <GameCore::Player::Stats::GetOutgoingTradeRouteYields() const@plt>
    0x2b83ea9: lea    rdi,[rsp+0x8]
    0x2b83eae: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2b83eb3: mov    ebx,eax
    0x2b83eb5: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2b83eba: mov    rbp,rax
    0x2b83ebd: mov    rdi,r14
    0x2b83ec0: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83ec5: mov    rdi,rax
    0x2b83ec8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2b83ecd: mov    rdi,rbp
    0x2b83ed0: mov    esi,eax
    0x2b83ed2: call   1e04100 <GameCore::Game::Climate::Manager::GetPlayerThisTurnCO2(GameCore::PlayerTypes) const@plt>
    0x2b83ed7: mov    r13d,eax
    0x2b83eda: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x2b83edf: mov    rbp,rax
    0x2b83ee2: mov    rdi,r14
    0x2b83ee5: call   1eeb950 <GameCore::Player::Stats::GetPlayer() const@plt>
    0x2b83eea: mov    rdi,rax
    0x2b83eed: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2b83ef2: mov    rdi,rbp
    0x2b83ef5: mov    esi,eax
    0x2b83ef7: call   1e5bdf0 <GameCore::Game::Climate::Manager::GetPlayerLastTurnCO2(GameCore::PlayerTypes) const@plt>
    0x2b83efc: sub    r13d,eax
    0x2b83eff: lea    rsi,[rip+0x3e4084]        # 2f67f8a <Serialization::CurrentVersion+0x6be>
    0x2b83f06: mov    eax,0x0
    0x2b83f0b: mov    rdi,QWORD PTR [rsp+0x68]
    0x2b83f10: mov    edx,DWORD PTR [rsp+0x30]
    0x2b83f14: mov    rcx,QWORD PTR [rsp+0x28]
    0x2b83f19: mov    r8d,DWORD PTR [rsp+0x1c]
    0x2b83f1e: mov    r9d,DWORD PTR [rsp+0x20]
    0x2b83f23: push   r13
    0x2b83f25: push   rbx
    0x2b83f26: push   r15
    0x2b83f28: push   QWORD PTR [rsp+0x50]
    0x2b83f2c: call   r12
    0x2b83f2f: add    rsp,0x20
    0x2b83f33: lea    rdi,[rsp+0xd8]
    0x2b83f3b: call   1e2f960 <Localization::String::~String()@plt>
    0x2b83f40: add    rsp,0x158
    0x2b83f47: pop    rbx
    0x2b83f48: pop    r12
    0x2b83f4a: pop    r13
    0x2b83f4c: pop    r14
    0x2b83f4e: pop    r15
    0x2b83f50: pop    rbp
    0x2b83f51: ret
    0x2b83f52: jmp    2b83f68
    0x2b83f54: jmp    2b83f6d
    0x2b83f56: jmp    2b83f6d
    0x2b83f58: jmp    2b83f6d
    0x2b83f5a: jmp    2b83f6d
    0x2b83f5c: jmp    2b83f6d
    0x2b83f5e: jmp    2b83f6d
    0x2b83f60: jmp    2b83f6d
    0x2b83f62: jmp    2b83f68
    0x2b83f64: jmp    2b83f68
    0x2b83f66: jmp    2b83f6d
    0x2b83f68: mov    rbx,rax
    0x2b83f6b: jmp    2b83f70
    0x2b83f6d: mov    rbx,rax
    0x2b83f70: lea    rdi,[rsp+0xd8]
    0x2b83f78: call   1e2f960 <Localization::String::~String()@plt>
    0x2b83f7d: mov    rdi,rbx
    0x2b83f80: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2b839e0);
}

} // namespace GameCore::Player

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4c60
const char* AdjustPlayerScienceVPPerTurn::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SCIENCE_VICTORY_POINTS_PER_TURN"; }

// Linux XP2 RVA 0x23d4c70
void AdjustPlayerScienceVPPerTurn::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2604150
void AdjustPlayerScienceVPPerTurn::Construct() {
    /* XP2 assembly
    0x2604150: push   rbx
    0x2604151: mov    rbx,rdi
    0x2604154: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2604159: mov    rax,QWORD PTR [rip+0x151c580]        # 3b206e0 <vtable for GameEffects::Effects::AdjustPlayerScienceVPPerTurn+0xc4cd8>
    0x2604160: add    rax,0x10
    0x2604164: mov    QWORD PTR [rbx],rax
    0x2604167: add    rbx,0x8
    0x260416b: mov    rdi,rbx
    0x260416e: pop    rbx
    0x260416f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x2604150);
}

} // namespace GameEffects::Effects

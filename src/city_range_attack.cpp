#include "c6/city_range_attack.hpp"

#include "c6/diplomacy.hpp"
#include "c6/espionage.hpp"
#include "c6/fortify.hpp"
#include "c6/found_city.hpp"
#include "c6/visibility.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6 {
namespace {
using namespace city_range_attack;

Int Add(Int a, Int b) { return Int(Hash(a) + Hash(b)); }
Int Multiply(Int a, Int b) { return Int(Hash(a) * Hash(b)); }
Int Q8(Int value) { return Int(Hash(value) << 8); }

District* Source(const CityCommandContext* ctx) {
    if (!ctx || !ctx->range_attack || !ctx->range_attack->district) return nullptr;
    const auto key = ctx->district.value_or(ctx->center_district);
    auto* district = ctx->range_attack->district(key);
    return district && district->key == key && &district->city == &ctx->city ? district : nullptr;
}

bool CombatUnit(const Unit& unit, const movement::Unit& moves) {
    movement::Unit strengths{};
    strengths.combat = unit.health.GetCombat();
    strengths.ranged_combat = moves.ranged_combat;
    strengths.bombard_combat = moves.bombard_combat;
    return fortify::IsCombat(strengths);
}

} // namespace

// Linux XP2 RVA 0x281e4f0
void RangeAttack::SetParameters(PlotCoord plot, city_command_requests::RangeAttack& parameters) {
    parameters.location = plot;
}

// Linux XP2 RVA 0x281e510
bool RangeAttack::MakeRequest(const CityCommandRegistry& registry, PlotCoord plot,
                              city_command_requests::Request& request) {
    const auto* handler = registry.GetHandlerFromHash(CityCommand::range_attack);
    if (!handler) return false;
    request.type = handler->GetType();
    request.parameters = handler->make_parameters();
    request.flags = 0;
    auto* parameters = dynamic_cast<city_command_requests::RangeAttack*>(request.parameters.get());
    if (!parameters) return false;
    SetParameters(plot, *parameters);
    return true;
}

// Linux XP2 RVA 0x281df30
bool RangeAttack::CanStart(const CityCommandManager& manager, const CityCommand& request, bool,
                           CityCommandResults* results) {
    const auto* target = std::get_if<PlotCoord>(&request.parameters);
    if (!target) return false;
    const auto* district = Source(manager.context);
    if (!district) return false;
    const bool remaining = district->HasRemainingAttacks();
    if (district->Strength() <= 0 || !remaining || district->pillaged || !district->complete) return false;

    const auto& attacks = *manager.context->range_attack;
    const auto& map = attacks.placement.map;
    const auto origin = district->location;
    const auto owner = district->key.owner;
    const auto range = district->GetAttackRange();
    const auto in_range = [&](PlotCoord plot) {
        return Map::GetPlotDistance(origin, plot, map.GetGridWidth(), map.GetGridHeight(),
                                    map.IsWrapX(), map.IsWrapY()) <= range;
    };
    if (target->IsValid()) {
        return in_range(*target) && attacks.sight.CanSeePlot(nullptr, owner, range, origin, *target)
            && attacks.TestRangedAttackInto(*district, *target);
    }

    std::vector<unit_sight::PlotEntry> sight;
    attacks.sight.GetSightPlots(owner, range, origin.x, origin.y, false, false, sight);
    bool any = false;
    std::vector<std::uint32_t> plots, types;
    for (const auto& entry : sight) {
        const auto* plot = map.GetPlot(entry.plot);
        if (!plot || !in_range(plot->location)) continue;
        const bool valid = attacks.TestRangedAttackInto(*district, plot->location);
        if (valid && !results) return true;
        any |= valid;
        if (results) {
            plots.push_back(plot->index);
            types.push_back(valid ? 0x34fec04d : 0);
        }
    }
    if (results && !plots.empty()) {
        results->plots = std::move(plots);
        results->attack_types = std::move(types);
    }
    return any;
}

// Linux XP2 RVA 0x281e3d0
bool RangeAttack::Start(const CityCommandManager& manager, const CityCommand& request) {
    const auto* target = std::get_if<PlotCoord>(&request.parameters);
    if (!target) return false;
    auto* district = Source(manager.context);
    if (!district) return false;
    const auto& ctx = *manager.context;
    const bool fired = target->IsValid() && ctx.range_attack->RangedAttackInto(*district, *target);
    ctx.BaseStart(CityCommand::range_attack);
    return fired;
}

// Linux XP2 RVA 0x281e800
bool RangeAttack::UpdatesEndTurnBlockingState() {
    return true;
}

namespace city_range_attack {

Int District::OuterHP() const {
    return city.turn.combat.GetOuterDefenseHitPoints(defenses, city.buildings);
}

Int District::Strength() const {
    return combat.GetAttackStrength(false, OuterHP(), defenses.max_ranged_strength_trained, city.turn.combat);
}

// Linux XP2 RVA 0x29205b0
Int District::GetAttackRange() const {
    return Strength() > 0 && definition_range ? Add(*definition_range, range_modifier) : 0;
}

// Linux XP2 RVA 0x281e5c0
bool District::HasRemainingAttacks() const {
    return combat.attacks_remaining > 0;
}

// Linux XP2 RVA 0x29201f0
void District::ChangeRemainingAttackCount(Int delta) {
    combat.attacks_remaining = std::max(0, Add(combat.attacks_remaining, delta));
}

// Linux XP2 RVA 0x28cedd0
bool Manager::IsEnemy(Int owner, Int opponent) const {
    return placement.IsAtWarWith(owner, opponent);
}

// Linux XP2 RVA 0x28c9da0
const movement::PlacementDistrict* Manager::GetEnemyDefensibleDistrict(PlotCoord plot, Int owner) const {
    const auto* target = placement.GetEnemyDistrict(plot, owner);
    return target && target->defensible ? target : nullptr;
}

// Linux XP2 RVA 0x2bdfdf0
bool Manager::IsBetterDefenderThan(const Unit* candidate, const Unit* current) {
    return !current || (candidate && candidate->health.GetCombat() > current->health.GetCombat());
}

// Linux XP2 RVA 0x28cc7e0
Unit* Manager::GetBestDefender(PlotCoord plot, Int owner, const District* attacker, Hash flags) const {
    auto& grants = sight.units;
    const Int player = attacker ? attacker->key.owner : -1;
    const auto* visibility = player == -1 ? nullptr : &sight.visibility.GetVisibility(player);
    Unit* best = nullptr;
    for (auto id : grants.occupants.GetUnits(plot, 0)) {
        auto it = grants.players.find(id.owner);
        if (it == grants.players.end()) continue;
        auto* unit = it->second.FindByID(id.id);
        if (!unit || unit->health.delayed_death || (owner != -1 && owner != unit->owner)
            || unit->owner == player) continue;
        if ((flags & 1) && player != -1 && !IsEnemy(unit->owner, player)) continue;
        auto& moves = it->second.movement.units.at(unit->id);
        if (!(flags & 8) && !CombatUnit(*unit, moves)) continue;
        if (visibility) {
            TurnUnit view{moves, unit->health, unit->operations};
            view.location = unit->operations.location;
            view.type = unit->type;
            if (!visibility->IsVisible(&view)) continue;
        }
        if ((flags & 4) && (!moves.CanMove() || moves.IsCargo())) continue;
        if (IsBetterDefenderThan(unit, best)) best = unit;
    }
    return best;
}

// Linux XP2 RVA 0x28cd010
bool Manager::TestRangedAttackInto(const District& attacker, PlotCoord target) const {
    const auto* enemy = placement.GetEnemyDistrict(target, attacker.key.owner);
    if (enemy && enemy->defensible) return false;
    return GetBestDefender(target, -1, &attacker, 1) != nullptr;
}

// Linux XP2 RVA 0x2bdd140
Int Manager::GetDistrictStrengthReductionForDamage(Int damage_percent, Int reduction_percent) {
    return combat::GetStrengthReductionForDamage(damage_percent, reduction_percent, 10);
}

// Linux XP2 RVA 0x2bdefe0
Int Manager::GetAttackStrengthModifier(const District& source, const Modifiers& mods) {
    const auto& state = source.combat;
    const auto outer = source.OuterHP();
    const auto defense = state.GetMaxDamage(Defense::outer, outer) > 0 ? Defense::outer : Defense::garrison;
    const auto maximum = state.GetMaxDamage(defense, outer);
    if (!maximum) throw std::invalid_argument("attacking district without hit points");
    const auto percent = Int(Hash(state.GetDamage(defense)) * 100) / maximum;
    const auto reduction = source.garrison ? source.garrison->health.reduction_percent : 0;
    const auto penalty = GetDistrictStrengthReductionForDamage(percent, reduction);
    // XP2 adds this modifier again after computing the district's base strength.
    const auto bonus = state.has_city ? source.city.turn.combat.GetRangedStrikeStrengthModifier() : 0;
    return Int(Hash(Q8(Add(bonus, mods.proposed_attack))) - Hash(penalty));
}

// Other defense bonuses are supplied in terrain.other_defense_q8.
// Linux XP2 RVA 0x2bdc950
Int Manager::GetDefenseStrengthModifier(const Unit& target, const Modifiers& mods) {
    auto defender = target.health;
    auto total = Hash(0) - Hash(GetDistrictStrengthReductionForDamage(defender.damage, defender.reduction_percent));
    if (defender.major && defender.fuel_reduction > 0) total -= Q8(defender.fuel_reduction);
    if (defender.embarked && !defender.can_fight_embarked) return Int(total);

    defender.fortify_turns = fortify::GetFortifyTurns(target.operations);
    auto terrain = mods.terrain;
    terrain.river_crossing = false;
    total += combat::GetBonusesVsOpponent(defender, mods.attacker_barbarian);
    total += combat::GetTerrainBonus({}, terrain);
    total += combat::GetFortificationBonus(defender);
    total += combat::GetUnusedMovementCombatBonus(defender);
    total += terrain.other_defense_q8;
    total += Q8(mods.proposed_defense);
    return Int(total);
}

// Linux XP2 RVA 0x2bd9300
Int Manager::CalculateDamage(Int attack_q8, Int defense_q8, Random* random) {
    return c6::CalculateDamage({attack_q8, defense_q8, 100, 0, 0, UINT32_MAX, 10, 1, 24, 5, 12, false}, random);
}

// Partial. This branch has no attacking unit and versus type 0x068286ea.
// Linux XP2 RVA 0x2bd93b0
Int Manager::CalculateExperienceEarned(Unit* defender) const {
    if (!defender || !experience(*defender).CanEarnExperience()) return 0;
    const auto& moves = sight.units.players.at(defender->owner).movement.units.at(defender->id);
    return CombatUnit(*defender, moves) ? 2 : 0;
}

// Linux XP2 RVA 0x28d1340
bool Manager::GenerateRangedDistrictVsUnitCombatResults(Results& result, bool average) const {
    const auto& source = *result.district;
    auto& unit = *result.unit;
    auto& a = result.attacker;
    auto& d = result.defender;
    a.strength.base_q8 = source.Strength();
    d.strength.base_q8 = Q8(unit.health.GetCombat());
    const auto modifiers = propose ? propose(result) : Modifiers{};
    a.strength.modifier_q8 = GetAttackStrengthModifier(source, modifiers);
    d.strength.modifier_q8 = GetDefenseStrengthModifier(unit, modifiers);
    if (forget) forget();

    result.type = ranged;
    d.damage_to = CalculateDamage(Add(a.strength.base_q8, a.strength.modifier_q8),
        Add(d.strength.base_q8, d.strength.modifier_q8), average ? nullptr : &sight.units.game.gameplay);
    d.final_damage_to = Add(unit.health.damage, d.damage_to);
    a.damage_to = a.final_damage_to = 0;
    result.garrison_hp = source.combat.GetMaxDamage(Defense::garrison, source.OuterHP());
    result.outer_hp = source.combat.GetMaxDamage(Defense::outer, source.OuterHP());
    result.unit_hp = unit.health.max_damage;
    result.experience = CalculateExperienceEarned(&unit);
    result.advances = result.retaliates = false;
    result.attacker_era = sight.units.game.players.at(source.key.owner).era;
    result.defender_era = sight.units.game.players.at(unit.owner).era;
    return true;
}

// Partial. Unit attackers dispatch separately.
// Linux XP2 RVA 0x28cf220
bool Manager::GenerateRangedCombatResults(Results* result, bool average) const {
    if (!result || result->versus != district_vs_unit) return false;
    GenerateRangedDistrictVsUnitCombatResults(*result, average);
    return true;
}

// Partial. The only unit member in district strikes is the defender.
// Linux XP2 RVA 0x28cdef0
bool Manager::GenerateCombatResults(Results* result, bool average) const {
    if (!result || result->type != ranged || !GenerateRangedCombatResults(result, average)) return false;
    auto& d = result->defender;
    if (d.final_damage_to >= result->unit_hp && retreat) {
        const auto plot = retreat(*result->unit);
        result->retreat_when_killed = plot.has_value();
        if (plot && plot->IsValid()) {
            d.final_damage_to = Add(result->unit_hp, -1);
            d.damage_to = Int(Hash(d.final_damage_to) - Hash(result->unit->health.damage));
        }
    }
    return true;
}

// Partial. Support members are empty for ranged attacks. Other combat types omitted.
// Linux XP2 RVA 0x28cc990
bool Manager::GenerateCombatResults(Hash type, District* source, Unit* unit, Results& result) const {
    if (!source || !unit) return false;
    result = {.district = source, .unit = unit, .location = unit->operations.location,
              .type = type, .versus = district_vs_unit};
    return GenerateCombatResults(&result, false);
}

void Manager::Emit(Step step, const Results& result) const {
    if (effect) effect(step, result);
}

// Linux XP2 RVA 0x2aad0d0
std::vector<Int> Manager::GetJointWarPartners(Int enemy, Int& plunder, Int& range) const {
    const auto& game = sight.units.game;
    if (Hash(enemy) >= game.processor.players.size() || !game.processor.players[enemy].valid ||
        game.IsBarbarian(enemy) || !joint_war) return {};
    Int provider = -1;
    for (Int id : game.lists.majors) {
        if (!placement.IsAtWarWith(id, enemy)) continue;
        const auto values = joint_war(id);
        if (values.range > 0 || values.plunder > 0) {
            provider = id;
            plunder = values.plunder;
            range = values.range;
        }
    }
    std::vector<Int> partners;
    if (provider != -1) {
        for (Int id : game.lists.majors) {
            if (id == provider || (placement.relations.IsAllied(id, provider) && placement.IsAtWarWith(id, enemy)))
                partners.push_back(id);
        }
    }
    return partners;
}

// Linux XP2 RVA 0x2aad070
std::vector<Int> Manager::GetJointWarExperiencePartners(Int enemy, Int& range) const {
    Int plunder = 0;
    return GetJointWarPartners(enemy, plunder, range);
}

// Linux XP2 RVA 0x28d8050
void Manager::AwardJointWarExperience(Int player, Int enemy, PlotCoord plot, Int amount) const {
    const auto& map = placement.map;
    Int range = 0;
    const auto partners = GetJointWarExperiencePartners(enemy, range);
    Int best_distance = Add(range, 1);
    Unit* best = nullptr;
    for (Int id : partners) {
        if (id == player) continue;
        auto& owner = sight.units.players.at(id);
        for (auto& [key, unit] : owner.units) {
            if (!CombatUnit(unit, owner.movement.units.at(key)) || experience(unit).state.can_promote) continue;
            const auto distance = Map::GetPlotDistance(unit.operations.location, plot,
                map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY());
            if (distance < best_distance) {
                best = &unit;
                best_distance = distance;
            }
        }
    }
    if (best) experience(*best).state.ChangeExperience(amount);
}

// Linux XP2 RVA 0x28d96d0
void Manager::ResolveRangedDistrictVsUnitCombat(const Results& result) const {
    auto* source = result.district;
    auto* unit = result.unit;
    const auto& map = placement.map;
    if (!source || !unit || (!map.GetPlot(result.location) && !map.GetPlot(unit->operations.location))) return;
    source->ChangeRemainingAttackCount(-1);
    combat::ChangeDamage(unit->health, result.defender.damage_to, source->key.owner, health);
    experience(*unit).state.ChangeExperience(result.experience);
    AwardJointWarExperience(unit->owner, source->key.owner, result.location, result.experience);
    if (unit->health.IsDead()) {
        if (creates_relic && creates_relic(*unit)) Emit(Step::relic, result);
        Emit(Step::killed, result);
        Emit(Step::death_notification, result);
    } else if (sight.units.game.config.IsAnyMultiplayer()) {
        Emit(Step::multiplayer_notification, result);
    }
    operations(*unit).Clear();
    Emit(Step::district_event, result);
}

// Partial. Only district versus unit.
// Linux XP2 RVA 0x28d5590
void Manager::ResolveRangedCombat(const Results& result) const {
    if (result.versus == district_vs_unit) ResolveRangedDistrictVsUnitCombat(result);
}

// Linux XP2 RVA 0x28dff70
bool Manager::IsInAlliedLand(PlotCoord plot, const Unit* unit) const {
    if (!unit) return false;
    const auto owner = placement.plot(plot).owner;
    return owner == unit->owner || (owner != -1 && placement.relations.IsAllied(unit->owner, owner));
}

// Partial. District versus unit only. Without an attacking unit XP2 always
// charges the district owner for combat in foreign land.
// Linux XP2 RVA 0x28d5eb0
void Manager::ApplyWarWeariness(const Results& result) const {
    if (result.type != ranged || result.versus != district_vs_unit || !result.district || !result.unit) return;
    const auto attacker = result.district->key.owner;
    const auto defender = result.unit->owner;
    const auto& game = sight.units.game;
    if (!game.IsMajor(attacker) || !game.IsMajor(defender) || !weariness) return;

    const auto apply = [](Weariness side, Int other, Int base, Int points, Int modifier) {
        if (modifier <= -100) return;
        const Int amount = Multiply(Multiply(base, points), Add(modifier, 100));
        if (amount >= 100) side.diplomacy.ChangeWarWearinessFrom(other, amount / 100);
    };
    const auto a = weariness(attacker, defender);
    const auto d = weariness(defender, attacker);
    const auto base = Add(16, Multiply(era_warmonger_points, a.declaration_points) / 100);
    apply(a, defender, base, 2, Add(a.overall_percent, d.enemy_percent));

    const bool domestic = IsInAlliedLand(result.location, result.unit);
    const Int points = (domestic ? 1 : 2) + (result.unit->health.IsDead() ? 3 : 0);
    const auto modifier = Add(Add(d.overall_percent, a.enemy_percent), domestic ? d.domestic_percent : 0);
    apply(d, attacker, Int(16u - Hash(d.declaration_points)), points, modifier);
}

// Partial. Only district ranged combat, excluding visualization and logging.
// Linux XP2 RVA 0x28cbbe0
void Manager::ResolveCombat(const Results& result) const {
    if (result.type != ranged || result.versus != district_vs_unit || !result.unit) return;
    Emit(Step::defender_visibility, result);
    Emit(Step::combat_report, result);
    ResolveRangedCombat(result);
    // AwardPostCombatEffects returns immediately for a district attacker.
    ApplyWarWeariness(result);
    auto& manager = operations(*result.unit);
    if (manager.unit.activity == fortify::sentry) {
        manager.Clear();
        manager.SetActivityType(skip_turn::awake);
    }
    Emit(Step::statistics, result);
    Emit(Step::combat_signal, result);
}

// Linux XP2 RVA 0x28cc710
bool Manager::RangedAttackInto(District& source, PlotCoord target) const {
    if (GetEnemyDefensibleDistrict(target, source.key.owner)) return false;
    auto* defender = GetBestDefender(target, -1, &source, 9);
    Results result;
    if (!defender || !GenerateCombatResults(ranged, &source, defender, result)) return false;
    operations(*defender).SetAutomateType(-1);
    ResolveCombat(result);
    return true;
}

} // namespace city_range_attack
} // namespace c6

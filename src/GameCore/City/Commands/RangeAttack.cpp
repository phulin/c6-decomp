#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/Movement/Plot.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/Combat/CityAttack.hpp"

#include "GameCore/City/Combat.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation {
namespace {
using namespace CityRangeAttack;

Int Add(Int a, Int b) { return Int(Hash(a) + Hash(b)); }
Int Multiply(Int a, Int b) { return Int(Hash(a) * Hash(b)); }
Int Q8(Int value) { return Int(Hash(value) << 8); }

District* Source(const CityCommandContext* ctx) {
    if (!ctx || !ctx->range_attack || !ctx->range_attack->district) return nullptr;
    const auto key = ctx->district.value_or(ctx->center_district);
    auto* district = ctx->range_attack->district(key);
    return district && district->key == key && &district->city == &ctx->city ? district : nullptr;
}

Simulation::Movement::Unit CombatStrengths(const Unit& unit, const Simulation::Movement::Unit& moves) {
    Simulation::Movement::Unit strengths{};
    strengths.combat = unit.health.GetCombat();
    strengths.ranged_combat = moves.ranged_combat;
    strengths.bombard_combat = moves.bombard_combat;
    return strengths;
}

bool CombatUnit(const Unit& unit, const Simulation::Movement::Unit& moves) {
    return Fortify::IsCombat(CombatStrengths(unit, moves));
}

} // namespace

}

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281ddd0
std::unique_ptr<RangeAttack> RangeAttack::Create() {
    return std::make_unique<RangeAttack>();
}

// Linux XP2 RVA 0x281de10
RangeAttack::RangeAttack() { hash = Simulation::CityCommand::range_attack; }

// Linux XP2 RVA 0x281e7e0
RangeAttack::~RangeAttack() = default;

std::shared_ptr<RangeAttack::Payload> RangeAttack::NewParameters() const {
    return ClassParameters::MakeParameters();
}

// Linux XP2 RVA 0x281e4f0
void RangeAttack::SetParameters(Simulation::PlotCoord plot, Simulation::CityCommandRequests::RangeAttack& parameters) {
    parameters.location = plot;
}

// Linux XP2 RVA 0x281e510
bool RangeAttack::MakeRequest(const Manager& registry, Simulation::PlotCoord plot,
                              Simulation::CityCommandRequests::Request& request) {
    const auto* handler = registry.GetHandlerFromHash(Simulation::CityCommand::range_attack);
    if (!handler) return false;
    request.type = handler->GetType();
    request.parameters = handler->NewParameters();
    request.flags = 0;
    auto* parameters = dynamic_cast<Simulation::CityCommandRequests::RangeAttack*>(request.parameters.get());
    if (!parameters) return false;
    SetParameters(plot, *parameters);
    return true;
}

// Linux XP2 RVA 0x281df30
bool RangeAttack::CanStart(const Simulation::CityCommandManager& manager, const Simulation::CityCommand& request, bool,
                           Simulation::CityCommandResults* results) const {
    const auto* target = std::get_if<Simulation::PlotCoord>(&request.parameters);
    if (!target) return false;
    const auto* district = Simulation::Source(manager.context);
    if (!district) return false;
    const bool remaining = district->HasRemainingAttacks();
    if (district->Strength() <= 0 || !remaining || district->pillaged || !district->complete) return false;

    const auto& attacks = *manager.context->range_attack;
    const auto& map = attacks.placement.map();
    const auto origin = district->location;
    const auto owner = district->key.owner;
    const auto range = district->GetAttackRange();
    const auto in_range = [&](Simulation::PlotCoord plot) {
        return GameCore::Map::IInstance::GetPlotDistance(origin, plot, map.GetGridWidth(), map.GetGridHeight(),
                                    map.IsWrapX(), map.IsWrapY()) <= range;
    };
    if (target->IsValid()) {
        return in_range(*target) && attacks.sight.CanSeePlot(nullptr, owner, range, origin, *target)
            && attacks.TestRangedAttackInto(*district, *target);
    }

    std::vector<GameCore::Unit::Sight::PlotEntry> sight;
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
bool RangeAttack::Start(const Simulation::CityCommandManager& manager, const Simulation::CityCommand& request) const {
    const auto* target = std::get_if<Simulation::PlotCoord>(&request.parameters);
    if (!target) return false;
    auto* district = Simulation::Source(manager.context);
    if (!district) return false;
    const auto& ctx = *manager.context;
    const bool fired = target->IsValid() && ctx.range_attack->RangedAttackInto(*district, *target);
    ctx.BaseStart(Simulation::CityCommand::range_attack);
    return fired;
}

// Linux XP2 RVA 0x281e800
bool RangeAttack::UpdatesEndTurnBlockingState() {
    return true;
}

} // namespace GameCore::City::Commands

namespace Simulation {

namespace CityRangeAttack {

namespace {
const Unit* roster_unit(const DistrictStrength& strength, const Simulation::Movement::Unit& mover) {
    const auto player = strength.units.players.find(mover.owner);
    if (player == strength.units.players.end()) return nullptr;
    const auto& roster = player->second;
    for (const auto& [id, movement] : roster.movement.units) {
        if (&movement != &mover) continue;
        const auto unit = roster.units.find(id);
        return unit == roster.units.end() ? nullptr : &unit->second;
    }
    return nullptr;
}
} // namespace

// Linux XP2 RVA 0x2920550
const Unit* District::GetGarrisonedUnit() const {
    if (!complete || internal_only) return nullptr;
    if (!strength) return garrison;
    const auto* best = strength->placement.GetBestDefender(location, -1, -1, nullptr, 0);
    if (!best || !Fortify::IsCombat(*best)) return nullptr;
    return roster_unit(*strength, *best);
}

// Linux XP2 RVA 0x29204f0
bool District::HasGarrisonedUnit() const {
    return GetGarrisonedUnit() != nullptr;
}

// Linux XP2 RVA 0x291f950
Int District::GetBaseDefenseStrength() const {
    if (combat.hit_points.value_or(0) <= 0) return 0;
    if (!strength) throw std::logic_error("district defense requires a strength binding");
    const auto owner = defenses.free_cities ? city.identity.original_owner : key.owner;
    const auto& player = strength->units.players.at(owner);
    const auto trained = player.statistics ? player.statistics->GetMaxMeleeStrengthTrained() : player.max_melee;
    return Q8(Add(trained, -10));
}

// Linux XP2 RVA 0x291fa60
Int District::GetBaseDefenseStrengthModifiers(bool ignore_garrison) const {
    const auto base = GetBaseDefenseStrength();
    if (combat.hit_points.value_or(0) <= 0) return 0;
    Int total = 0;
    // This lookup always runs and excludes air. It has no completion or internal-only test.
    const auto* best = strength->placement.GetBestDefender(location, -1, -1, nullptr, 0x10);
    if (best && !ignore_garrison) {
        const auto* unit = roster_unit(*strength, *best);
        if (!unit) throw std::logic_error("district defender missing from unit roster");
        const auto& health = unit->health;
        const auto wound = Combat::GetStrengthReductionForDamage(Multiply(health.damage, 100) / 100,
            health.GetStrengthReductionForDamageModifier());
        const Int adjusted = Int(Hash(Q8(health.GetCombat())) - Hash(wound));
        if (adjusted > base) total = Int(Hash(adjusted) - Hash(base));
    }
    if (combat.HasWalls(OuterHP())) {
        Int walls = 0;
        for (std::size_t i = 0; i < strength->outer_strength.size(); ++i)
            if (city.GetBuildings().HasBuilding(Int(i))) walls = Add(walls, strength->outer_strength[i]);
        if (walls > 0) total = Add(total, Q8(Add(walls, city.GetCombat().GetOuterDefenseStrengthModifier())));
    }
    Int districts = 0;
    const auto& roster = city.GetDistricts();
    for (auto id : roster) {
        const auto* work = roster.Find(id);
        if (!work || !work->state.complete || work->state.pillaged) continue;
        const auto type = static_cast<std::size_t>(work->state.type);
        if (type >= strength->city_strength.size()) throw std::out_of_range("district strength definition");
        districts = Add(districts, strength->city_strength[type]);
    }
    if (districts > 0) total = Add(total, Q8(districts));
    if (strength->most_tokens) {
        const auto envoys = strength->most_tokens(key.owner);
        if (envoys && *envoys > 0) total = Add(total, Q8(*envoys));
    }
    return Add(total, Q8(city.GetCombat().GetInnerDefenseStrengthModifier()));
}

// Linux XP2 RVA 0x29200f0
Int District::GetDefenseStrength(bool ignore_garrison) const {
    const auto base = GetBaseDefenseStrength();
    return Add(base, GetBaseDefenseStrengthModifiers(ignore_garrison));
}

Int District::OuterHP() const {
    return city.turn.combat.GetOuterDefenseHitPoints(defenses, city.buildings);
}

Int District::Strength() const {
    return combat.GetAttackStrength(false, OuterHP(), defenses.max_ranged_strength_trained, city.turn.combat);
}

// Linux XP2 RVA 0x29205b0
Int District::GetAttackRange() const {
    if (Strength() <= 0 || !definition_range) return 0;
    return Add(*definition_range, city.GetCombat().GetAttackRangeModifier());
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
const Simulation::Movement::PlacementDistrict* Manager::GetEnemyDefensibleDistrict(PlotCoord plot, Int owner) const {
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
    for (auto id : grants.occupants.GetUnits(plot)) {
        auto it = grants.players.find(int(id.GetOwner()));
        if (it == grants.players.end()) continue;
        auto* unit = it->second.FindByID(id.GetID());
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

// Linux XP2 RVA 0x28cd0e0
bool Manager::TestRangedAttackInto(const District& district, int x, int y) const {
    return TestRangedAttackInto(district, PlotCoord{x, y});
}

// Linux XP2 RVA 0x28cd110
bool Manager::TestRangedAttackInto(const District& district, const GameCore::Map::IInstance::Plot* plot) const {
    return plot && TestRangedAttackInto(district, plot->location.x, plot->location.y);
}

// Linux XP2 RVA 0x28cca90
bool Manager::RangedAttackInto(District& district, int x, int y) const {
    return RangedAttackInto(district, PlotCoord{x, y});
}

// Linux XP2 RVA 0x28ccac0
bool Manager::RangedAttackInto(District& district, const GameCore::Map::IInstance::Plot* plot) const {
    return plot && RangedAttackInto(district, plot->location);
}

// Linux XP2 RVA 0x28cd010
bool Manager::TestRangedAttackInto(const District& attacker, PlotCoord target) const {
    const auto* enemy = placement.GetEnemyDistrict(target, attacker.key.owner);
    if (enemy && enemy->defensible) return false;
    return GetBestDefender(target, -1, &attacker, 1) != nullptr;
}

// Linux XP2 RVA 0x2bdd140
Int Manager::GetDistrictStrengthReductionForDamage(Int damage_percent, Int reduction_percent) {
    return Combat::GetStrengthReductionForDamage(damage_percent, reduction_percent, 10);
}

// Linux XP2 RVA 0x2bdefe0
Int Manager::GetAttackStrengthModifier(const District& source, const Modifiers& mods) {
    const auto& state = source.combat;
    const auto outer = source.OuterHP();
    const auto defense = state.GetMaxDamage(Defense::outer, outer) > 0 ? Defense::outer : Defense::garrison;
    const auto maximum = state.GetMaxDamage(defense, outer);
    if (!maximum) throw std::invalid_argument("attacking district without hit points");
    const auto percent = Int(Hash(state.GetDamage(defense)) * 100) / maximum;
    const auto* garrison = source.GetGarrisonedUnit();
    const auto reduction = garrison ? garrison->health.GetStrengthReductionForDamageModifier() : 0;
    const auto penalty = GetDistrictStrengthReductionForDamage(percent, reduction);
    // XP2 adds this modifier again after computing the district's base strength.
    const auto bonus = state.has_city ? source.city.turn.combat.GetRangedStrikeStrengthModifier() : 0;
    auto total = Add(bonus, mods.proposed_attack);
    if (const auto* manager = mods.terrain.proposals)
        if (const auto* info = manager->GetCombatInfo(mods.terrain.proposal_id)) total = Add(total, info->attack);
    return Int(Hash(Q8(total)) - Hash(penalty));
}

// Linux XP2 RVA 0x2bdc950
Int Manager::GetDefenseStrengthModifier(const Unit& target, const Modifiers& mods) {
    auto defender = target.health;
    defender.fortify_turns = Fortify::GetFortifyTurns(target.operations);
    auto terrain = mods.terrain;
    terrain.type = Combat::CombatType::ranged;
    terrain.other_defense_q8 = Add(terrain.other_defense_q8, Q8(mods.proposed_defense));
    return Combat::GetDefenseStrengthModifier(defender, mods.attacker_owner, mods.attacker_barbarian, terrain);
}

// Linux XP2 RVA 0x2bd9300
Int Manager::CalculateDamage(Int attack_q8, Int defense_q8, GameCore::Random* random) {
    return Simulation::CalculateDamage({attack_q8, defense_q8, 100, 0, 0, UINT32_MAX, 10, 1, 24, 5, 12, false}, random);
}

// Linux XP2 RVA 0x2bd93b0
Int Manager::CalculateExperienceEarned(Unit* defender) const {
    if (!defender) return 0;
    const auto xp = experience(*defender);
    if (!xp.CanEarnExperience()) return 0;
    const auto& moves = sight.units.players.at(defender->owner).movement.units.at(defender->id);
    const auto strengths = CombatStrengths(*defender, moves);
    const CityCombat::ExperienceMember d{xp, strengths, false, false};
    return CityCombat::CalculateExperienceEarned(false, nullptr, &d, RangedOperations::Type::ranged,
                                                  district_vs_unit, false, false);
}

// Linux XP2 RVA 0x28d1340
bool Manager::GenerateRangedDistrictVsUnitCombatResults(Results& result, bool average) const {
    return GenerateRangedDistrictVsUnitCombatResults(result, average ? nullptr : &sight.units.game.gameplay);
}

// Linux XP2 RVA 0x28d1340
bool Manager::GenerateRangedDistrictVsUnitCombatResults(Results& result, GameCore::Random* random) const {
    const auto& source = *result.district;
    auto& unit = *result.unit;
    auto& a = result.attacker;
    auto& d = result.defender;
    a.strength.base_q8 = source.Strength();
    d.strength.base_q8 = Q8(unit.health.GetCombat());
    auto modifiers = propose ? propose(result) : Modifiers{};
    modifiers.attacker_owner = source.key.owner;
    modifiers.attacker_barbarian |= source.barbarian;
    a.strength.modifier_q8 = GetAttackStrengthModifier(source, modifiers);
    d.strength.modifier_q8 = GetDefenseStrengthModifier(unit, modifiers);
    if (forget) forget();

    result.type = ranged;
    d.damage_to = CalculateDamage(Add(a.strength.base_q8, a.strength.modifier_q8),
        Add(d.strength.base_q8, d.strength.modifier_q8), random);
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

// Linux XP2 RVA 0x28cf160
Hash Manager::GetCombatType(const District* d, const Unit*) {
    if (!d || !d->combat.CanAttack(d->OuterHP(), d->defenses.max_ranged_strength_trained, d->city.turn.combat))
        return UINT32_MAX;
    return d->GetAttackRange() > 0 ? ranged : UINT32_MAX;
}

// Linux XP2 RVA 0x28cd390
Hash Manager::GetCombatTypeFromMembers(const Results& r) {
    if (!r.district) return UINT32_MAX;
    if (r.wmd != UINT32_MAX) return Hash(RangedOperations::Type::icbm);
    return GetCombatType(r.district, r.unit);
}

// Linux XP2 RVA 0x28cf1a0
void Manager::SetCombatTypeFromMembers(Results* r) {
    if (r) r->type = GetCombatTypeFromMembers(*r);
}

// Linux XP2 RVA 0x28e31b0
void Results::ClearSupportMembers() {
    anti_air.unit = nullptr;
    interceptor.unit = nullptr;
}

// Linux XP2 RVA 0x28cf220
bool Manager::GenerateRangedCombatResults(Results* r, bool average, bool execution) const {
    if (!r || !r->district || !r->unit || (r->versus != UINT32_MAX && r->versus != district_vs_unit))
        return false;
    r->versus = district_vs_unit;
    r->execution = execution;
    return GenerateRangedDistrictVsUnitCombatResults(*r, average);
}

// Linux XP2 RVA 0x28cdef0
bool Manager::GenerateCombatResults(Results* r, bool average, bool execution) const {
    if (!r) return false;
    if (r->district && r->versus == UINT32_MAX) r->versus = r->unit ? district_vs_unit : 0xad159255;
    if (r->type == UINT32_MAX) SetCombatTypeFromMembers(r);
    bool generated = false;
    if (r->type == ranged) generated = GenerateRangedCombatResults(r, average, execution);
    else if (r->type == Hash(RangedOperations::Type::icbm) && generate_icbm)
        generated = generate_icbm(*r, average ? nullptr : &sight.units.game.gameplay, execution);
    CityCombat::AdjustRetreats(*this, *r);
    return generated;
}

// Linux XP2 RVA 0x28cc990
bool Manager::GenerateCombatResults(Hash type, District* source, Unit* unit, Results& result, Hash flags) const {
    if (!source || !unit) return false;
    result.district = source;
    result.unit = unit;
    result.location = unit->operations.location;
    result.type = type;
    result.versus = district_vs_unit;
    // AddSupportMembers clears both support IDs. A unit target and no
    // attacking unit then return before either support search.
    if (!(flags & 0x80)) result.ClearSupportMembers();
    return GenerateCombatResults(&result, false, true);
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
    const auto& map = placement.map();
    Int range = 0;
    const auto partners = GetJointWarExperiencePartners(enemy, range);
    Int best_distance = Add(range, 1);
    Unit* best = nullptr;
    for (Int id : partners) {
        if (id == player) continue;
        auto& owner = sight.units.players.at(id);
        for (auto&& [key, unit] : owner.units) {
            if (!CombatUnit(unit, owner.movement.units.at(key)) || experience(unit).state.can_promote) continue;
            const auto distance = GameCore::Map::IInstance::GetPlotDistance(unit.operations.location, plot,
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
    const auto& map = placement.map();
    if (!source || !unit || (!map.GetPlot(result.location) && !map.GetPlot(unit->operations.location))) return;
    source->ChangeRemainingAttackCount(-1);
    Combat::ChangeDamage(unit->health, result.defender.damage_to, source->key.owner, health);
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

// Linux XP2 RVA 0x28d5590
void Manager::ResolveRangedCombat(const Results& result) const {
    if (result.district && result.unit && (result.versus == district_vs_unit || result.versus == UINT32_MAX))
        ResolveRangedDistrictVsUnitCombat(result);
}

// Linux XP2 RVA 0x28dff70
bool Manager::IsInAlliedLand(PlotCoord plot, const Unit* unit) const {
    if (!unit) return false;
    const auto owner = placement.plot(plot).owner;
    return owner == unit->owner || (owner != -1 && placement.relations.IsAllied(unit->owner, owner));
}

// Linux XP2 RVA 0x28d5eb0
void Manager::ApplyWarWeariness(const Results& result) const {
    if (!result.district) return;
    const auto& game = sight.units.game;
    const auto attacker = result.district->key.owner;
    const auto defender = result.unit ? result.unit->owner : -1;
    const Hash versus = result.unit ? district_vs_unit : 0xad159255;
    if (result.versus != UINT32_MAX && result.versus != versus) return;
    CityCombat::ApplyWarWeariness(weariness, era_warmonger_points, placement,
        result.location, RangedOperations::Type(result.type), versus,
        result.wmd != UINT32_MAX,
        {attacker, game.IsMajor(attacker)}, {defender, game.IsMajor(defender),
        result.unit ? &result.unit->health : nullptr}, [&](Int owner) { return game.IsMajor(owner); });
}

// Linux XP2 RVA 0x28cbbe0
void Manager::ResolveCombat(Results& result) const {
    using RangedOperations::Type;
    const auto& local = sight.visibility.GetVisibility(sight.units.game.local_observer);
    if (result.unit) Emit(Step::defender_visibility, result);
    if (result.interceptor.unit) Emit(Step::interceptor_visibility, result);
    result.individual_placement = local.IsVisible(result.location) ||
        (result.unit && local.IsVisible(result.unit->operations.location)) ||
        (result.type == Hash(Type::icbm) && result.district && local.IsVisible(result.district->location));
    Emit(Step::combat_report, result);
    if (result.type == ranged || result.type == Hash(Type::bombard)) ResolveRangedCombat(result);
    else if (result.type == Hash(Type::icbm) && resolve_icbm) resolve_icbm(result);
    // AwardPostCombatEffects returns immediately for a district attacker.
    ApplyWarWeariness(result);
    if (result.unit) {
        auto& manager = operations(*result.unit);
        if (manager.unit.activity == Fortify::sentry) {
            manager.Clear();
            manager.SetActivityType(SkipTurn::awake);
        }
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

} // namespace CityRangeAttack
} // namespace Simulation

namespace Simulation::CityCombat {

// Linux XP2 RVA 0x28d5eb0
void ApplyWarWeariness(const WearinessLookup& lookup, Id era_points, const GameCore::Rules::Players::Shared::Instance& placement,
                       PlotCoord location, Type type, Hash versus, bool special, Side a, Side d,
                       const std::function<bool(Id)>& is_major) {
    if (!lookup) return;
    if (type != Type::melee && type != Type::ranged && type != Type::air &&
        type != Type::bombard && type != Type::icbm) return;
    switch (versus) {
    case 0x58e7998b: // Unit versus unit.
        if (!a.unit || !d.unit) return;
        break;
    case 0xc2f3d823: // Unit versus district. Melee retains the pre-transfer owner.
        if (!a.unit) return;
        d.unit = nullptr;
        break;
    case CityRangeAttack::district_vs_unit:
        if (!d.unit) return;
        a.unit = nullptr;
        break;
    case 0xad159255: // District versus location.
    case 0xadac056f: // Unit versus location.
        if (type == Type::melee) return;
        d = {placement.plot(location).owner};
        d.major = d.owner != -1 && is_major(d.owner);
        break;
    default: return;
    }
    if (a.owner == -1 || d.owner == -1 || !a.major || !d.major) return;

    const auto apply = [&](Side side, Id other, const auto& modifiers, Id enemy, Id base, bool launched) {
        const Id owner = side.unit ? placement.plot(location).owner : -1;
        const bool domestic = side.unit && (side.owner == owner ||
            (owner != -1 && placement.relations.IsAllied(side.owner, owner)));
        const Id points = (domestic ? 1 : 2) + (side.unit && side.unit->IsDead() ? 3 : 0) +
                          (launched ? 10 : 0);
        auto percent = Add(modifiers.overall_percent, enemy);
        if (domestic) percent = Add(percent, modifiers.domestic_percent);
        if (percent <= -100) return;
        const Id amount = Multiply(Multiply(base, points), Add(100, percent));
        if (amount >= 100) modifiers.diplomacy.ChangeWarWearinessFrom(other, amount / 100);
    };
    const auto attacker = lookup(a.owner, d.owner);
    const auto defender = lookup(d.owner, a.owner);
    const auto base = Add(16, Multiply(era_points, attacker.declaration_points) / 100);
    apply(a, d.owner, attacker, defender.enemy_percent, base, special);
    apply(d, a.owner, defender, attacker.enemy_percent, Id(16u - Hash(defender.declaration_points)), false);
}

namespace {

struct RetreatMember {
    bool valid;
    const Combat::MeleeUnit* unit;
    Combat::MemberDamage& hit;
    Id maximum;
};

// Post-generation loop at 0x28cdfd2. Both successful and rejected dispatches
// visit slots 0..3, including support members carried over by the caller.
template<class Find, class Credit>
void adjust(std::array<RetreatMember, 4> members, Find find, Credit credit) {
    for (std::size_t index = 0; index < members.size(); ++index) {
        auto& m = members[index];
        if (!m.unit) continue;
        m.hit.damage_to = std::int16_t(m.hit.damage_to);
        m.hit.final_damage_to = std::int16_t(m.hit.final_damage_to);
        const Id maximum = std::int16_t(m.maximum);
        if (m.hit.final_damage_to < maximum || !find(index)) continue;
        const auto adjustment = Id(Hash(maximum) - Hash(m.unit->damage) - Hash(m.hit.damage_to) - 1);
        m.hit.damage_to = std::int16_t(Hash(m.hit.damage_to) + Hash(adjustment));
        m.hit.final_damage_to = std::int16_t(maximum - 1);
        for (std::size_t other = 0; other < members.size(); ++other) {
            if (!members[other].valid || other == index) continue;
            // The native loop reads the newly written damage and applies
            // the same correction a second time when crediting the hit.
            credit(other, std::int16_t(Hash(m.hit.damage_to) + Hash(adjustment)));
            break;
        }
    }
}

} // namespace

void AdjustRetreats(const CityRangeAttack::Manager& world, CityRangeAttack::Results& r) {
    const auto support = [](CityRangeAttack::Support& s) -> RetreatMember {
        return {s.unit != nullptr, s.unit ? &s.unit->health : nullptr, s.hit, s.maximum};
    };
    adjust({{{r.district != nullptr, nullptr, r.attacker, r.garrison_hp},
             {r.unit != nullptr, r.unit ? &r.unit->health : nullptr, r.defender, r.unit_hp},
             support(r.interceptor), support(r.anti_air)}},
        [&](auto index) {
            if (!world.retreat) return false;
            const auto* unit = index == 1 ? r.unit : index == 2 ? r.interceptor.unit : r.anti_air.unit;
            const auto plot = world.retreat(*unit);
            if (!plot) return false;
            (index == 1 ? r.retreat_when_killed : index == 2 ? r.interceptor.retreat : r.anti_air.retreat) = true;
            return plot->IsValid();
        }, [&](auto index, Id damage) {
            *std::array{&r.attacker_damage_from, &r.defender_damage_from,
                        &r.interceptor.damage_from, &r.anti_air.damage_from}[index] = damage;
        });
}

void AdjustRetreats(const GameCore::Combat::Manager& world, GameCore::Combat::Results& r) {
    using RangedOperations::Slot;
    const auto side = [&](Slot slot) -> RetreatMember {
        auto& member = *r.EditCombatMember(slot);
        const auto* unit = member.IsUnit() ? r.GetUnit(slot) : nullptr;
        return {member.IsValid(), unit ? &unit->maintenance.unit.health : nullptr, member, member.GetMaxHitPoints()};
    };
    adjust({side(Slot::attacker), side(Slot::defender), side(Slot::interceptor), side(Slot::anti_air)},
        [&](auto index) {
            auto* actor = r.GetUnit(Slot(index));
            if (!actor->retreat_when_killed) {
                const auto* def = actor->xp.state.unit.GetDefinition(world.sight.units);
                if (!def || std::ranges::none_of(world.retreat_rules,
                    [&](const auto& row) { return row.unit == def->hash; })) return false;
            }
            r.EditCombatMember(Slot(index))->SetFlag(0, true);
            return (world.find_retreat ? world.find_retreat(*actor, true)
                                       : world.FindRetreatWhenKilledPlot(actor, true)).IsValid();
        }, [&](auto index, Id damage) { r.SetDamageFrom(Slot(index), damage); });
}

} // namespace Simulation::CityCombat

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281e810
Simulation::CityCommandRequests::RangeAttack* RangeAttack::EditParameters(Simulation::CityCommandRequests::Parameters* parameters) {
    return static_cast<Simulation::CityCommandRequests::RangeAttack*>(parameters);
}

// Linux XP2 RVA 0x281e820
const Simulation::CityCommandRequests::RangeAttack* RangeAttack::GetParameters(const Simulation::CityCommandRequests::Parameters* parameters) {
    return static_cast<const Simulation::CityCommandRequests::RangeAttack*>(parameters);
}

bool RangeAttack::Supported() const { return true; }

bool RangeAttack::UpdatesBlocking(const Simulation::CityCommandManager&) const { return UpdatesEndTurnBlockingState(); }

} // namespace GameCore::City::Commands

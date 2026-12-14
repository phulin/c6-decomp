#include "c6/coastal_raid/coastal_raid.hpp"
#include "GameEffects/Effects/GrantFreeUnitByDomain.hpp"
#include "c6/combat/combat_effects.hpp"
#include "c6/initialization/promotions.hpp"
#include "c6/modifiers/instance.hpp"
#include "c6/modifiers/attachment_effects.hpp"
#include "c6/modifiers/events/effect_owners.hpp"
#include "construction_fixture.hpp"
#include "unit_owner_fixture.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "c6/quests/upkeep.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::modifiers;
namespace init = c6::initialization;
namespace ev = c6::modifiers::events;

struct UnitSubject final : ModifierObject, ev::UnitInterface {
    explicit UnitSubject(init::StartingUnit& value) : unit(value) {}
    init::StartingUnit* EditUnit() override { return &unit; }
    const init::StartingUnit* GetUnit() const override { return &unit; }
    ev::Component GetUnitComponentId() const override { return c6::unit_lifetime::GetComponentID(unit); }
    init::StartingUnit& unit;
};

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture {
    c6::test::ConstructionFixture map;
    init::MinorCivBonuses bonuses;
    init::StartingUnit unit{0, 0, 7};
    Object target = std::make_shared<UnitSubject>(unit);
    Object slots[3];
    std::shared_ptr<SimpleModifierDefinition> child = std::make_shared<SimpleModifierDefinition>();
    std::shared_ptr<SimpleModifierDefinition> parent = std::make_shared<SimpleModifierDefinition>();
    ModifierSystem system;
    AttachmentBindings bindings{&system, map.grants, bonuses,
        [this](const init::Player& p) { return slots[p.GetID()]; },
        [this](const init::StartingUnit& u) { return &u == &unit ? target : Object{}; }};

    Fixture() {
        for (int i = 0; i < 3; ++i) {
            slots[i] = std::make_shared<ModifierObject>(20 + i);
            map.processor.players[i].valid = true;
            map.game.players[i].id = i;
            map.config.slots[i].leader = 0x1111;
        }
        map.config.leaders[0x1111] = 0;
        bonuses.leader_bonus[0x1111] = "bonus";
        bonuses.indices["bonus"] = 5;
        map.grants.types.resize(1);
        map.grants.types[0].promotion_class = "SCOUT";
        bindings.promotion_class = [](const Definition&) { return init::MakeHash("SCOUT"); };
        child->type = 1;
        child->id = "child";
        child->arguments = {{"A", "0"}, {"B", "1"}};
        parent->type = 2;
        parent->id = "parent";
        parent->arguments = {{"ModifierId", "child"}, {"A", "2"}, {"ModifierId", "bogus"}, {"A", "3"}};
        Register(1, "EFFECT_DO_NOTHING");
        Register(2, "EFFECT_ATTACH_MODIFIER");
        system.AddModifierDefinition(child);
        system.AddModifierDefinition(parent);
    }

    void Register(unsigned type, const char* name) {
        auto factory = bindings.Factory(type, name);
        check(factory && factory->type == type, "effect registration");
        system.GetLibrary().factories[type] = std::make_shared<DynamicModifierFactory>(
            Resolve{}, nullptr, std::make_shared<EffectFactory>(std::move(*factory)));
    }
};

void defaults() {
    Fixture f;
    check(DoNothing::GetTypeName() == "EFFECT_DO_NOTHING" && !f.bindings.Factory(3, "invalid"),
          "no-op name, unknown factory");
    auto effect = std::make_shared<DoNothing>();
    check(effect->BaseEffect::Initialize(f.child) && effect->Initialize(f.child) &&
          effect->BaseEffect::SupportsRemove() && !effect->SupportsRemove(), "no-op defaults");
    auto hooks = BindEffect(effect);
    hooks.activate(8);
    hooks.before_update(8);
    check(hooks.apply({}, 8) && !hooks.remove({}, 8), "no-op apply and default remove");
    hooks.after_update(8);
    hooks.deactivate(8);
    check(f.system.GetAllModifiers().empty(), "base hooks leave state alone");
}

void overrides() {
    Fixture f;
    ModifierArguments args{{"A", "new"}};
    auto& s = f.system;
    check(s.AttachModifier({}, "child", args, true).code == 2 &&
          s.AttachModifier(f.target, "", args, true).code == 2 &&
          s.AttachModifier(f.target, "missing", args, false).code == 1 &&
          s.AttachModifier(f.target, Definition{}, args, true).code == 3 &&
          s.AttachModifier({}, f.child, args, true).code == 3, "overload failures");
    auto plain = s.AttachModifier(f.target, f.child, {}, false);
    auto changed = s.AttachModifier(f.target, "child", args, true);
    check(plain.code == 0 && plain.modifier->GetDefinition() == f.child && !plain.modifier->IsActivated(),
          "empty overrides preserve shared definition");
    check(changed.code == 0 && changed.modifier->IsActivated() &&
          changed.modifier->GetDefinition() != f.child &&
          changed.modifier->GetDefinition()->GetArguments() == ModifierArguments{{"B", "1"}, {"A", "new"}} &&
          f.child->arguments[0].value == "0" && args.front().value == "new", "override copy isolation");
    f.child->owner_limit = 2;
    check(s.AttachModifier(f.target, f.child, args, true).code == 4, "same name shares stack limit");
}

void nested() {
    Fixture f;
    AttachModifierEffect effect(f.bindings);
    check(effect.GetTypeName() == "EFFECT_ATTACH_MODIFIER" && effect.SupportsRemove() &&
          !effect.Initialize(f.child) && !effect.Apply(f.target), "empty child name");
    f.bindings.system = nullptr;
    check(!effect.Initialize(f.parent) && !effect.Apply(f.target) && !effect.Remove(f.target), "no manager");
    f.bindings.system = &f.system;
    check(effect.Initialize(f.parent) && !effect.Apply({}) && effect.Apply(f.target),
          "activate with forwarded arguments");
    const auto first = f.system.GetModifiersOwnedBy(f.target).at(0)->GetInstanceId();
    const ModifierArguments expected{{"B", "1"}, {"A", "2"}, {"A", "3"}};
    check(f.system.GetModifier(first)->GetDefinition()->arguments == expected &&
          f.parent->arguments.size() == 4, "strip all exact ModifierId rows only");
    check(effect.Apply(f.target) && effect.Remove(f.target) && !f.system.GetModifier(first) &&
          f.system.GetModifiersOwnedBy(f.target).size() == 1, "remove first match only");
    check(effect.Remove(f.target) && !effect.Remove(f.target), "no matches left");
    auto attached = f.system.AttachModifier(f.target, "parent", true);
    check(attached.code == 0 && f.system.GetModifierOwnedByCount("child", f.target) == 1,
          "activate nested effect from factory");
    attached.modifier->Deactivate();
    check(!f.system.GetModifierOwnedByCount("child", f.target) &&
          f.system.GetModifierOwnedByCount("parent", f.target) == 1, "deactivate removes child only");
}

void promotion() {
    Fixture f;
    AttachModifierIfPromotionClassMatches effect(f.bindings);
    f.Register(3, "EFFECT_ATTACH_MODIFIER_IF_PROMOTION_CLASS_MATCHES");
    check(effect.Initialize(f.parent) && !effect.Apply(f.slots[0]) && !effect.Remove(f.slots[1]),
          "no unit interface");
    f.unit.type = -1;
    check(!effect.Apply(f.target), "missing unit definition");
    f.unit.type = 0;
    check(effect.Apply(f.target) && !effect.UnitEffect::Remove(f.unit), "base unit removal no-op");
    check(f.system.GetModifiersOwnedBy(f.target).at(0)->GetDefinition() == f.child,
          "conditional attach does not forward overrides");
    f.map.grants.types[0].promotion_class = "OTHER";
    check(!effect.Remove(f.target) && !effect.Apply(f.unit), "recheck class on removal");
    f.map.grants.types[0].promotion_class = "SCOUT";
    check(effect.Remove(f.target) && !effect.Remove(f.unit), "matching removal then no child");
}

void minors() {
    Fixture f;
    AttachModifierToMinorCivBonusType effect(f.bindings);
    f.Register(4, "EFFECT_ATTACH_MODIFIER_TO_MINORCIVBONUSTYPE");
    f.parent->arguments.emplace_back("MinorCivBonusType", "bonus");
    check(effect.Initialize(f.parent) && effect.Apply({}) && effect.Remove({}), "empty minor roster");
    f.map.game.lists.ever_minors = {1, 2, 0};
    f.map.processor.players[0].alive = false;
    f.map.config.slots[2].leader = init::none;
    auto first = std::exchange(f.slots[1], {});
    check(!effect.Apply({}) && f.system.GetModifierOwnedByCount("child", f.slots[0]) == 1 &&
          !f.system.GetModifierOwnedByCount("child", f.slots[2]), "continue after missing object, include dead");
    f.slots[1] = first;
    check(!effect.Remove({}) && f.system.GetAllModifiers().empty(), "missing child does not stop removal");
    f.child->owner_limit = 1;
    check(effect.Apply({}) && !effect.Apply({}) && f.system.GetAllModifiers().size() == 2,
          "all matches attempted and stack failures reported");
    check(effect.Remove({}) && f.system.GetAllModifiers().empty(), "remove matching minor bonuses");
}

void players() {
    Fixture f;
    AttachModifierToPlayerType effect(f.bindings);
    f.Register(5, "EFFECT_ATTACH_MODIFIER_TO_PLAYERTYPE");
    check(effect.Initialize(f.parent) && !effect.Apply({}) && !effect.Remove({}), "default invalid player");
    f.parent->arguments.emplace_back("PlayerType", "1.99");
    check(effect.Initialize(f.parent) && effect.Apply(f.target) &&
          f.system.GetModifierOwnedByCount("child", f.slots[1]) == 1, "use numeric player, ignore subject");
    f.map.processor.players[1].valid = false;
    check(!effect.Apply({}) && !effect.Remove({}), "no valid player");
    f.map.processor.players[1].valid = true;
    check(effect.Remove({}) && !effect.Remove({}), "remove first player child");
}

struct UnitFixture : owner_tests::Fixture {
    c6::city_transfer::World world{cities};
    c6::city_transfer::Player player{world, 0};
    c6::city_transfer::Roster roster{player};
    init::StartingUnit& unit = *grants.InitUnit(0, owner_tests::warrior, owner_tests::center);
    init::MinorCivBonuses bonuses;
    Object target = std::make_shared<UnitSubject>(unit);
    AttachmentBindings bindings{nullptr, grants, bonuses, {}, {}};
    std::shared_ptr<SimpleModifierDefinition> def = std::make_shared<SimpleModifierDefinition>();
    UnitFixture() {
        bindings.health = this;
        trace.clear();
    }
    void Send(c6::movement::Event e) override {
        if (e.type == c6::movement::EventType::unit_restored) trace += "restored ";
    }
    void Kill(c6::combat::MeleeUnit& u, bool delay, Id player) override {
        check(&u == &unit.health && delay && player == -1, "delayed death without attacker");
        lifetime.Kill(u, delay, player);
    }
    Effect create(std::string_view name) {
        auto factory = bindings.Factory(4, name);
        check(factory && factory->type == 4 && !factory->validate(def), "unit effect registration");
        auto effect = factory->create(def, target);
        check(effect && !effect->apply({}, 4) && !effect->remove({}, 4), "reject nonunit subject");
        return *effect;
    }
};

void scenario_heal() {
    UnitFixture f;
    f.bindings.unit_reports = &f;
    f.events.clear();
    auto zero = f.create("EFFECT_ADJUST_HEAL_CHARGES");
    check(zero.apply(f.target, 4) && zero.remove(f.target, 4) && f.events.empty(),
          "missing amount does not report charges");
    f.def->arguments = {{"Amount", "1"}};
    auto pagoda = f.create("EFFECT_ADJUST_HEAL_CHARGES");
    auto& religion = f.unit.religion;
    check(pagoda.apply(f.target, 4) && religion.GetReligiousHealCharges() == 1 &&
          pagoda.remove(f.target, 4) && !religion.GetReligiousHealCharges() && f.events.size() == 2 &&
          unsigned(f.events[0].type) == 0xb2176dc4 && f.events[0].first == 1 && f.events[0].second == 0 &&
          f.events[1].first == 0 && f.events[1].second == 1, "Pagoda charges report new then old");
    f.def->arguments = {{"Amount", "-1.25"}};
    auto negative = f.create("EFFECT_ADJUST_HEAL_CHARGES");
    check(negative.apply(f.target, 4) && religion.GetReligiousHealCharges() == -2 &&
          negative.remove(f.target, 4) && !religion.GetReligiousHealCharges(), "signed Q8 and exact inverse");
}

void domain_and_yield() {
    UnitFixture f;
    auto& player = f.grants.State(0);
    f.stats.player = &player;
    std::array<c6::TrainingDefinition, 2> rows{};
    c6::PlayerUnitProduction production;
    c6::UnitTraining training{rows, production, nullptr};
    training.creation = &f.live;
    init::UnitManager manager{player, training, f.pool};
    player.unit_manager = &manager;
    f.stats_defs[0].must_purchase = true;
    f.stats_defs[0].combat = 80;
    f.stats_defs[1].combat = 20;
    player.build_units[1] = -1;
    f.def->arguments = {{"UnitDomain", "DOMAIN_LAND"}};
    auto free = f.create("EFFECT_GRANT_UNIT_BY_DOMAIN");
    check(free.apply(f.target, 4) && player.units.size() == 1, "no eligible domain unit");
    player.build_units[1] = 1;
    init::StartingUnit* granted = nullptr;
    f.live.created = [&](auto& unit, auto city) {
        check(city == init::none && unit.type == 1 && unit.owner == 0 &&
              f.stats.GetNumUnitsConstructed(1) == 0, "no city and signal before stats");
        granted = &unit;
    };
    check(free.apply(f.target, 4) && granted && f.stats.GetNumUnitsConstructed(1) == 1 &&
          !free.remove(f.target, 4) && player.units.size() == 2 &&
          !GameEffects::Effects::GrantFreeUnitByDomain(f.bindings).SupportsRemove(),
          "domain grant uses production eligibility and ignores purchase-only candidate");
    init::StartingUnit unplaced{0, 1, 42};
    unplaced.operations.location = init::invalid;
    check(free.apply(std::make_shared<UnitSubject>(unplaced), 4) && player.units.size() == 2,
          "invalid location succeeds without creation");

    c6::plot_yield::Definitions defs{{0, 1, 2, 3, 4, 5}};
    defs.yields = {{c6::plot_yield::food}, {c6::plot_yield::production}, {c6::plot_yield::gold}};
    f.bindings.yields = &defs;
    rows[1].cost = 31;
    f.grants.economic = c6::Economic{67};
    f.def->arguments = {{"YieldType", "YIELD_GOLD"}, {"UnitCostPercent", "50"}};
    auto reward = f.create("EFFECT_GRANT_PLAYER_YIELD_PERCENT_UNIT_COST");
    const auto balance = [&] { return player.treasury.GetGoldBalance(); };
    check(reward.apply(f.target, 4) && balance() == 41 * 256 &&
          reward.remove(f.target, 4) && balance() == 41 * 256, "whole award after speed scaling");
    rows[1].cost = -1;
    check(!reward.apply(f.target, 4), "negative cost");
    rows[1].cost = 1;
    f.def->arguments[1].value = "1";
    check(f.create("EFFECT_GRANT_PLAYER_YIELD_PERCENT_UNIT_COST").apply(f.target, 4) &&
          balance() == 41 * 256, "positive fractional award truncated after check");
    f.def->arguments[1].value = "-0.25";
    check(!f.create("EFFECT_GRANT_PLAYER_YIELD_PERCENT_UNIT_COST").apply(f.target, 4) &&
          balance() == 41 * 256, "nonpositive grant rejected");
    f.unchanged_rng();
}

void adjacent_strength() {
    UnitFixture f;
    f.game.players[0].id = 0;
    f.grants.types[1].hash = init::MakeHash("UNIT_COLOMBIAN_LLANERO");
    c6::plot_yield::Definitions defs{{0, 1, 2, 3, 4, 5}};
    c6::plot_yield::Rules yields{f.map, defs};
    ev::Objects objects{f.cities, yields, {}};
    c6::modifiers::Instance effects(objects.pool);
    c6::combat::ProposalBindings bindings{f.game};
    bindings.effects = &effects;
    auto factory = bindings.Factory(9, "EFFECT_GRANT_STRENGTH_PER_ADJACENT_UNIT_TYPE");
    f.def->id = "LLANERO_ADJACENCY_STRENGTH";
    f.def->arguments = {{"Amount", "2"}, {"UnitType", "UNIT_COLOMBIAN_LLANERO"}};
    const auto owner = objects.MakeObject(&f.unit);
    check(factory && factory->validate(f.def) == 0, "registered combat effect");
    const auto references = owner.use_count();
    auto effect = factory->create(f.def, owner);
    check(effect && owner.use_count() == references + 1 && f.def.use_count() == 1,
          "concrete product keeps one owner and releases the definition after initialization");
    auto& enemy = *f.grants.InitUnit(1, 1, {1, 4});
    auto& friend1 = *f.grants.InitUnit(0, 1, {11, 4});
    f.grants.types[1].layer = 7;
    auto& friend2 = *f.grants.InitUnit(0, 1, {0, 5});
    f.grants.InitUnit(0, 0, {0, 3});
    check(friend1.GetLocation() != friend2.GetLocation(), "two neighboring units");
    using namespace c6::combat;
    auto attack = std::make_shared<ProposalObject>(
        StrengthProposal{f.unit.health, enemy.health, nullptr, CombatType::melee}, &objects);
    check(effect && !effect->apply(owner, 8) && effect->apply(attack, 8) &&
          effect->remove(attack, 8) && attack->GetCombat().attack == 4 &&
          attack->GetCombat().defense == 0, "two friendly matches across layers, no undo");
    f.def->arguments[0].value = "-1.25";
    auto defense = std::make_shared<ProposalObject>(
        StrengthProposal{enemy.health, f.unit.health, nullptr, CombatType::melee}, &objects);
    auto penalty = factory->create(f.def, owner);
    check(penalty && penalty->apply(defense, 8) && defense->GetCombat().defense == -4 &&
          defense->GetCombat().attack == 0, "defender centered signed Q8 bonus");
    auto apply = effect->apply;
    effect.reset();
    check(owner.use_count() == references + 2 && apply(attack, 8) && attack->GetCombat().attack == 8,
          "last dispatch reference keeps the original amount and owner alive");
    apply = {};
    check(owner.use_count() == references + 1, "final dispatch release destroys one product");
    f.def->arguments[1].value = "UNIT_UNKNOWN";
    {
        auto missing = factory->create(f.def, owner);
        check(missing && missing->apply(attack, 8) && attack->GetCombat().attack == 8,
              "unknown unit type matches no neighbors");
        auto wrong = factory->create(f.def, f.target);
        check(wrong && !wrong->apply(attack, 8), "owner without player interface");
    }
    f.unit.operations.location = init::invalid;
    check(!penalty->apply(defense, 8) && defense->GetCombat().defense == -4, "invalid center");
    penalty.reset();
    check(owner.use_count() == references, "all product owners released");
    f.unchanged_rng();
}

void combat_adjustments() {
    UnitFixture f;
    auto& health = f.unit.health;
    health.combat = 20;
    health.era = c6::combat::Era{2, 0};
    f.def->arguments = {{"Amount", "-1.25"}};
    auto era = f.create("EFFECT_ADJUST_UNIT_ERA_STRENGTH_MODIFIER");
    check(era.apply(f.target, 0) && health.GetCombat(false) == 16, "signed Q8 strength per era");
    health.combat = 0;
    check(era.remove(f.target, 0) && era.apply(f.target, 0) && health.strength_per_era == -2,
          "both directions skip zero combat");
    health.combat = 20;
    check(era.remove(f.target, 0) && health.GetCombat(false) == 20, "recheck combat on removal");
    f.unit.ChangeEraStrengthModifier(INT32_MAX);
    f.unit.ChangeEraStrengthModifier(1);
    check(health.strength_per_era == INT32_MIN, "strength delta wraps");

    c6::coastal_raid::Capture capture{f.lifetime, f, f};
    f.bindings.capture = &capture;
    f.grants.types[0].hash = init::MakeHash("UNIT_CAPTURE");
    f.grants.State(0).build_units = {1, -1};
    f.def->arguments = {{"CanCapture", "true"}, {"UnitType", "UNIT_CAPTURE"}};
    auto take = f.create("EFFECT_ADJUST_UNIT_COMBAT_CAPTURE");
    check(take.apply(f.target, 0) && capture.Effects(f.unit).CanCaptureCombatUnits() &&
          health.captured_combat_unit_type == 1, "map captured type through owner");
    health.SetCapturedCombatUnitType(7);
    check(take.apply(f.target, 0) && health.captured_combat_unit_type == 7,
          "remap previous replacement and skip invalid write");
    check(take.remove(f.target, 0) && !capture.Effects(f.unit).CanCaptureCombatUnits() &&
          health.captured_combat_unit_type == -1, "clear replacement and invert flag");
    f.def->arguments.clear();
    auto disable = f.create("EFFECT_ADJUST_UNIT_COMBAT_CAPTURE");
    check(disable.apply(f.target, 0) && !capture.Effects(f.unit).CanCaptureCombatUnits() &&
          disable.remove(f.target, 0) && capture.Effects(f.unit).CanCaptureCombatUnits(),
          "default false removes to true");
    f.unchanged_rng();
}

void unit_damage() {
    UnitFixture f;
    AdjustUnitDamage effect(f.bindings);
    auto& health = f.unit.health;
    health.damage = 12;
    check(effect.GetTypeName() == "EFFECT_ADJUST_UNIT_DAMAGE" && effect.Initialize(f.def) &&
          effect.Apply(f.unit) && health.damage == 12 && f.trace.empty(), "zero damage default");
    f.def->arguments = {{"Amount", "-14.5"}};
    check(effect.Initialize(f.def) && effect.Apply(f.unit) && !health.damage &&
          effect.Remove(f.unit) && health.damage == 15, "floor signed Q8 and reverse delta after clamp");
    f.def->arguments = {{"Amount", "85.9"}};
    auto bound = f.create(effect.GetTypeName());
    check(bound.apply(f.target, 4) && health.damage == 100 && health.delayed_death &&
          f.trace == "damage damage damage death sight ", "manager requests death after reporting damage");
    f.unchanged_rng();
}

void unit_movement() {
    UnitFixture f;
    RestoreUnitMovement effect(f.bindings);
    auto& move = f.moving(f.unit);
    move.remaining_q8 = 11;
    move.attacks_remaining = 0;
    move.bonus_attacks = 1;
    f.roster.attacks = [&](unsigned id, int value) {
        check(id == f.unit.id && value == 2, "restore bonus attacks on target");
        f.trace += "attacks ";
    };
    check(effect.GetTypeName() == "EFFECT_RESTORE_UNIT_MOVEMENT" && effect.Initialize(f.def) &&
          effect.Apply(f.unit) && move.remaining_q8 == 512 && move.attacks_remaining == 2 &&
          f.trace == "restored attacks ", "restore movement before attacks by default");
    move.remaining_q8 = 100;
    move.attacks_remaining = 0;
    check(!effect.Remove(f.unit) && move.remaining_q8 == 100 && !move.attacks_remaining,
          "removal does nothing");
    f.def->arguments = {{"MovementOnly", "true"}};
    auto bound = f.create(effect.GetTypeName());
    check(bound.apply(f.target, 4) && !bound.remove(f.target, 4) && move.remaining_q8 == 512 &&
          !move.attacks_remaining && f.trace == "restored attacks restored ", "movement only");
    f.unchanged_rng();
}

void unit_maintenance() {
    UnitFixture f;
    AdjustUnitIgnoreResourceMaintenance effect(f.bindings);
    c6::ResourceClimate climate;
    c6::UnitActivation activation{0, climate};
    auto& move = f.moving(f.unit);
    c6::TurnUnit unit{move, f.unit.health, f.unit.operations};
    auto& record = activation.units.try_emplace(f.unit.id, unit).first->second;
    activation.definitions[move.type] = {0, 2};
    c6::PlayerResources stock{c6::Economic{100}, {c6::ResourceConsumption{true, 0, 0, 100}}};
    c6::influence::PlayerInfluence influence;
    auto& state = f.roster.grants;
    c6::PlayerUpkeep upkeep{f.techs, state.techs, state.treasury, f.culture, state.culture, influence, stock};
    upkeep.unit_activation = &activation;
    f.roster.manager.upkeep = &upkeep;
    check(effect.GetTypeName() == "EFFECT_ADJUST_UNIT_IGNORE_RESOURCE_MAINTENANCE" &&
          effect.Initialize(f.def) && effect.Apply(f.unit) && !record.GetIgnoreResourceMaintenance() &&
          effect.Remove(f.unit) && record.GetIgnoreResourceMaintenance(), "default false removes to true");
    f.def->arguments = {{"Ignore", "1"}};
    auto bound = f.create(effect.GetTypeName());
    check(bound.apply(f.target, 4) && f.unit.ignore_resource_maintenance, "ignore flag on roster");
    activation.DoTurnActivate(f.roster.manager, stock, {});
    check(activation.GetResourceDemandPerTurn(0) == 0, "exemption reaches upkeep");
    check(bound.remove(f.target, 4) && !f.unit.ignore_resource_maintenance, "remove writes inverse");
    activation.DoTurnActivate(f.roster.manager, stock, {});
    check(activation.GetResourceDemandPerTurn(0) == 2, "demand restored");
    f.unchanged_rng();
}
} // namespace

int main() {
    try {
        scenario_heal();
        domain_and_yield();
        adjacent_strength();
        combat_adjustments();
        unit_damage();
        unit_movement();
        unit_maintenance();
        defaults();
        overrides();
        nested();
        promotion();
        minors();
        players();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2432d90 AdjustUnitDamage::~AdjustUnitDamage

// XP2 test 0x24331a0 AdjustUnitIgnoreResourceMaintenance::~AdjustUnitIgnoreResourceMaintenance

// XP2 test 0x24366a0 AllianceEffect::~AllianceEffect
// XP2 test 0x2597930 AllianceEffect::AllianceEffect

// XP2 test 0x2433af0 AttachModifierEffect::~AttachModifierEffect
// XP2 test 0x2433b20 AttachModifierEffect::~AttachModifierEffect
// XP2 test 0x24d0d00 AttachModifierEffect::AttachModifierEffect

// XP2 test 0x2438740 AttachModifierIfPromotionClassMatches::~AttachModifierIfPromotionClassMatches
// XP2 test 0x2438770 AttachModifierIfPromotionClassMatches::~AttachModifierIfPromotionClassMatches
// XP2 test 0x2616e80 AttachModifierIfPromotionClassMatches::AttachModifierIfPromotionClassMatches

// XP2 test 0x2438790 AttachModifierToMinorCivBonusType::~AttachModifierToMinorCivBonusType
// XP2 test 0x24387c0 AttachModifierToMinorCivBonusType::~AttachModifierToMinorCivBonusType
// XP2 test 0x2617400 AttachModifierToMinorCivBonusType::AttachModifierToMinorCivBonusType

// XP2 test 0x24387e0 AttachModifierToPlayerType::~AttachModifierToPlayerType
// XP2 test 0x2438810 AttachModifierToPlayerType::~AttachModifierToPlayerType
// XP2 test 0x2617980 AttachModifierToPlayerType::AttachModifierToPlayerType

// XP2 test 0x2327d40 BaseEffect::PushTextArguments
// XP2 test 0x2327d50 BaseEffect::GetMetaDataValue
// XP2 test 0x2327d60 BaseEffect::GetMetaDataValue
// XP2 test 0x2430a30 BaseEffect::~BaseEffect
// XP2 test 0x2431c70 BaseEffect::~BaseEffect
// XP2 test 0x243bc60 BaseEffect::BaseEffect

// XP2 test 0x2433b60 BeliefEffect::~BeliefEffect
// XP2 test 0x246b030 BeliefEffect::BeliefEffect

// XP2 test 0x2433b90 CityEffect::~CityEffect
// XP2 test 0x2468510 CityEffect::CityEffect

// XP2 test 0x2434260 DistrictEffect::~DistrictEffect
// XP2 test 0x2480e50 DistrictEffect::DistrictEffect

// XP2 test 0x2430a40 DoNothing::~DoNothing
// XP2 test 0x243fdf0 DoNothing::DoNothing

// XP2 test 0x2436d00 GovernorEffect::~GovernorEffect
// XP2 test 0x25834f0 GovernorEffect::GovernorEffect

// XP2 test 0x2434d50 RestoreUnitMovement::~RestoreUnitMovement

// XP2 test 0x2436f10 TradeRouteEffect::~TradeRouteEffect
// XP2 test 0x2592790 TradeRouteEffect::TradeRouteEffect

// XP2 test 0x2424860 UnitEffect::UnitEffect
// XP2 test 0x2434e30 UnitEffect::~UnitEffect

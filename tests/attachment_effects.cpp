#include "c6/attachment_effects.hpp"
#include "construction_fixture.hpp"
#include "unit_owner_fixture.hpp"
#include "c6/city_transfer.hpp"
#include "c6/upkeep.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::modifiers;
namespace init = c6::initialization;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture {
    c6::test::ConstructionFixture map;
    init::MinorCivBonuses bonuses;
    init::StartingUnit unit{0, 0, 7};
    Object target = std::make_shared<ModifierObject>(7);
    Object slots[3];
    std::shared_ptr<SimpleModifierDefinition> child = std::make_shared<SimpleModifierDefinition>();
    std::shared_ptr<SimpleModifierDefinition> parent = std::make_shared<SimpleModifierDefinition>();
    ModifierSystem system;
    AttachmentBindings bindings{&system, map.grants, bonuses,
        [this](const init::Player& p) { return slots[p.GetID()]; },
        [this](const init::StartingUnit& u) { return &u == &unit ? target : Object{}; },
        [this](const Object& o) { return o && o == target ? &unit : nullptr; }};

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
    Object target = std::make_shared<ModifierObject>(7);
    AttachmentBindings bindings{nullptr, grants, bonuses, {}, {},
        [this](const Object& o) { return o == target ? &unit : nullptr; }};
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

#if 0 // XP2 scaffold
// GameEffects::Effects::AttachModifierEffect
// XP2 test 0x24d0d00
void test_0x24d0d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24d0d00";
}
// XP2 test 0x2433af0
void test_0x2433af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433af0";
}
// XP2 test 0x2433b20
void test_0x2433b20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433b20";
}
// XP2 test 0x235e380
void test_0x235e380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235e380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AttachModifierIfPromotionClassMatches
// XP2 test 0x2438740
void test_0x2438740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438740";
}
// XP2 test 0x2438770
void test_0x2438770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438770";
}
// XP2 test 0x2616e80
void test_0x2616e80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2616e80";
}
// XP2 test 0x23d8c10
void test_0x23d8c10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d8c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AttachModifierToMinorCivBonusType
// XP2 test 0x2617400
void test_0x2617400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2617400";
}
// XP2 test 0x2438790
void test_0x2438790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438790";
}
// XP2 test 0x24387c0
void test_0x24387c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24387c0";
}
// XP2 test 0x23d8fe0
void test_0x23d8fe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d8fe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AttachModifierToPlayerType
// XP2 test 0x2617980
void test_0x2617980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2617980";
}
// XP2 test 0x24387e0
void test_0x24387e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24387e0";
}
// XP2 test 0x2438810
void test_0x2438810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438810";
}
// XP2 test 0x23d9450
void test_0x23d9450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d9450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::BaseEffect
// XP2 test 0x243bc60
void test_0x243bc60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x243bc60";
}
// XP2 test 0x2430a30
void test_0x2430a30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430a30";
}
// XP2 test 0x2431c70
void test_0x2431c70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431c70";
}
// XP2 test 0x2327d40
void test_0x2327d40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2327d40";
}
// XP2 test 0x2327d50
void test_0x2327d50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2327d50";
}
// XP2 test 0x2327d60
void test_0x2327d60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2327d60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::CityEffect
// XP2 test 0x2468510
void test_0x2468510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2468510";
}
// XP2 test 0x2433b90
void test_0x2433b90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433b90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DoNothing
// XP2 test 0x2430a40
void test_0x2430a40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430a40";
}
// XP2 test 0x243fdf0
void test_0x243fdf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x243fdf0";
}
// XP2 test 0x2327d80
void test_0x2327d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2327d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::UnitEffect
// XP2 test 0x2424860
void test_0x2424860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2424860";
}
// XP2 test 0x2434e30
void test_0x2434e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitDamage
// XP2 test 0x2432d90
void test_0x2432d90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432d90";
}
// XP2 test 0x23569b0
void test_0x23569b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23569b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::RestoreUnitMovement
// XP2 test 0x2434d50
void test_0x2434d50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434d50";
}
// XP2 test 0x23710a0
void test_0x23710a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23710a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance
// XP2 test 0x24331a0
void test_0x24331a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24331a0";
}
// XP2 test 0x2358930
void test_0x2358930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2358930";
}
#endif // XP2 scaffold

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "Simulation/Modifiers/EffectFactory.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/Effects/GrantFreeUnitByDomain.hpp"
#include "GameEffects/Effects/Combat.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameEffects/Instance.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "Localization/String.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "ConstructionFixture.hpp"
#include "UnitOwnerFixture.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Quests/Upkeep.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Modifiers;
namespace init = Simulation::Initialization;
namespace ev = Simulation::Modifiers::Events;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture {
    Simulation::Test::ConstructionFixture map;
    Simulation::Test::DefinitionContext catalog{map.game};
    init::MinorCivBonuses bonuses;
    GameCore::Unit::Instance& unit = map.grants.State(0).units.try_emplace(7, 0, 0, 7).first->second;
    ev::Objects objects{map.cities, map.yields, {}};
    GameEffects::Instance effects{objects.pool, {.objects = &objects}};
    Object target = objects.MakeObject(&unit);
    Object slots[3];
    std::shared_ptr<GameEffects::SimpleModifierDefinition> child = std::make_shared<GameEffects::SimpleModifierDefinition>();
    std::shared_ptr<GameEffects::SimpleModifierDefinition> parent = std::make_shared<GameEffects::SimpleModifierDefinition>();
    GameEffects::ModifierSystem& system = effects.GetModifierSystem();
    AttachmentBindings bindings{&system, map.grants, bonuses,
        [this](const GameCore::Player::Instance& p) { return slots[p.GetID()]; },
        [this](const GameCore::Unit::Instance& u) { return &u == &unit ? target : Object{}; }};

    Fixture() {
        for (int i = 0; i < 3; ++i) {
            map.game.player_to_index[i] = map.game.player_to_id[i] = i;
            map.processor.players[i].valid = true;
            map.game.players[i].id = i;
            slots[i] = objects.MakeObject(&map.game.players[i]);
            map.config.slots[i].leader = 0x1111;
        }
        map.config.leaders[0x1111] = 0;
        bonuses.leader_bonus[0x1111] = "bonus";
        bonuses.indices["bonus"] = 5;
        map.grants.types.resize(1);
        map.grants.types[0].promotion_class = "SCOUT";
        map.game.player_to_index[0] = map.game.player_to_id[0] = 0;
        child->type = 1;
        child->id = "child";
        child->arguments = {{"A", "0"}, {"B", "1"}};
        parent->type = 2;
        parent->id = "parent";
        parent->arguments = {{"ModifierId", "child"}, {"A", "2"}, {"ModifierId", "bogus"}, {"A", "3"}};
        catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
        effects.units()->minor_bonuses = &bonuses;
        auto noop = std::make_shared<GameEffects::Factories::EffectFactory<GameEffects::Effects::DoNothing>>();
        system.GetLibrary().factories[1] = std::make_shared<GameEffects::Factories::DynamicModifierFactory>(
            Resolve{}, nullptr, std::make_shared<EffectFactory>(BindEffectFactory(effects, noop)));
        auto factory = std::make_shared<GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierEffect>>();
        system.GetLibrary().factories[2] = std::make_shared<GameEffects::Factories::DynamicModifierFactory>(
            Resolve{}, nullptr, std::make_shared<EffectFactory>(BindEffectFactory(effects, factory)));
        system.AddModifierDefinition(child);
        system.AddModifierDefinition(parent);
    }

    template<class Product>
    GameEffects::ModifierEffectReference create() {
        GameEffects::Factories::EffectFactory<Product> factory;
        return factory.Create({effects, std::make_shared<DefinitionRef>(parent), target});
    }
};

void defaults() {
    Fixture f;
    check(std::string_view(GameEffects::Effects::DoNothing::GetTypeName()) == "EFFECT_DO_NOTHING" && !f.bindings.Factory(3, "invalid"),
          "no-op name, unknown factory");
    auto effect = std::static_pointer_cast<GameEffects::Effects::DoNothing>(f.create<GameEffects::Effects::DoNothing>());
    GameEffects::ObjectPool pool;
    GameEffects::Instance game(pool);
    GameEffects::EffectParameters params(game, std::make_shared<DefinitionRef>(f.child), f.target);
    GameEffects::IModifierEffect& native = *effect;
    check(effect->GameEffects::Effects::BaseEffect::Initialize(params) && native.Initialize(params) &&
          effect->GameEffects::Effects::BaseEffect::SupportsRemove() && !effect->SupportsRemove(), "no-op defaults");
    GameEffects::LocalizedString text;
    text.arguments.resize(1);
    native.PushTextArguments(text, 5, f.target);
    GameCore::FixedPoint number(7);
    std::string value = "unchanged";
    check(text.arguments.size() == 1 && !native.GetMetaDataValue("missing", f.target, 5, number) &&
          number.AsInt() == 7 && !native.GetMetaDataValue("missing", f.target, 5, value) &&
          value == "unchanged", "default text and metadata leave outputs alone");
    auto hooks = BindEffect(effect);
    hooks.activate(8);
    hooks.before_update(8);
    check(hooks.apply({}, 8) && !hooks.remove({}, 8), "no-op apply and default remove");
    hooks.after_update(8);
    hooks.deactivate(8);
    check(f.system.GetAllModifiers().empty(), "base hooks leave state alone");
    std::weak_ptr<GameEffects::IModifierEffect> product = effect;
    effect.reset();
    check(!product.expired(), "bound hooks retain the product");
    hooks = {};
    check(product.expired(), "last hook releases the product");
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
    GameEffects::Effects::AttachModifierEffect effect;
    GameEffects::EffectParameters child(f.effects, std::make_shared<DefinitionRef>(f.child), f.target);
    GameEffects::EffectParameters parent(f.effects, std::make_shared<DefinitionRef>(f.parent), f.target);
    check(std::string_view(effect.GetTypeName()) == "EFFECT_ATTACH_MODIFIER" && effect.SupportsRemove() &&
          !effect.Apply(f.target, 0) && !effect.Remove(f.target, 0), "uninitialized effect");
    check(!effect.Initialize(child) && !effect.Apply(f.target, 0), "empty child name");
    check(effect.Initialize(parent) && !effect.Apply({}, 0) && effect.Apply(f.target, 7),
          "activate with forwarded arguments");
    const auto first = f.system.GetModifiersOwnedBy(f.target).at(0)->GetInstanceId();
    const ModifierArguments expected{{"B", "1"}, {"A", "2"}, {"A", "3"}};
    check(f.system.GetModifier(first)->GetDefinition()->arguments == expected &&
          f.parent->arguments.size() == 4, "strip all exact ModifierId rows only");
    check(effect.Apply(f.target, 8) && effect.Remove(f.target, 8) && !f.system.GetModifier(first) &&
          f.system.GetModifiersOwnedBy(f.target).size() == 1, "remove first match only");
    check(effect.Remove(f.target, 7) && !effect.Remove(f.target, 7), "no matches left");
    auto attached = f.system.AttachModifier(f.target, "parent", true);
    check(attached.code == 0 && f.system.GetModifierOwnedByCount("child", f.target) == 1,
          "activate nested effect from factory");
    attached.modifier->Deactivate();
    check(!f.system.GetModifierOwnedByCount("child", f.target) &&
          f.system.GetModifierOwnedByCount("parent", f.target) == 1, "deactivate removes child only");
}

void promotion() {
    Fixture f;
    static_assert(sizeof(GameEffects::Effects::UnitEffect) == 8);
    f.parent->arguments.emplace_back("UnitPromotionClassType", "SCOUT");
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachModifierIfPromotionClassMatches> factory;
    auto product = factory.Create({f.effects, std::make_shared<DefinitionRef>(f.parent), f.target});
    auto& effect = dynamic_cast<GameEffects::Effects::AttachModifierIfPromotionClassMatches&>(*product);
    check(!effect.Apply(f.slots[0], 1) && !effect.Remove(f.slots[1], 1),
          "no unit interface");
    f.unit.type = -1;
    check(!effect.Apply(f.target, 1), "missing unit definition");
    f.unit.type = 0;
    check(effect.Apply(f.target, 1) && !effect.UnitEffect::Remove(&f.unit), "base unit removal no-op");
    check(f.system.GetModifiersOwnedBy(f.target).at(0)->GetDefinition() == f.child,
          "conditional attach does not forward overrides");
    f.map.grants.types[0].promotion_class = "OTHER";
    check(!effect.Remove(f.target, 1) && !effect.Apply(&f.unit), "recheck class on removal");
    f.map.grants.types[0].promotion_class = "SCOUT";
    check(effect.Remove(f.target, 1) && !effect.Remove(&f.unit), "matching removal then no child");
    f.map.processor.players[0].valid = false;
    check(!effect.Apply(f.target, 1) && !effect.Remove(f.target, 1), "missing unit owner");
}

void minors() {
    Fixture f;
    auto row = std::make_unique<GameCore::Definition::MinorCivBonus>();
    row->SetMinorCivBonusType("bonus");
    row->SetCollectionIndex(5);
    const_cast<GameCore::Definition::MinorCivBonusCollection&>(
        GameCore::Definitions::GetMinorCivBonusDefinitions()).push_back(std::move(row));
    f.parent->arguments.emplace_back("MinorCivBonusType", "bonus");
    auto effect = f.create<GameEffects::Effects::AttachModifierToMinorCivBonusType>();
    check(effect && effect->Apply({}, 0) && effect->Remove({}, 0), "empty minor roster");
    f.map.game.lists.ever_minors = {1, 2, 0};
    f.map.processor.players[0].alive = false;
    f.map.config.slots[2].leader = init::none;
    f.child->owner_limit = 1;
    check(f.system.AttachModifier(f.slots[1], "child", true).code == 0 &&
          !effect->Apply({}, 0) && f.system.GetModifierOwnedByCount("child", f.slots[0]) == 1 &&
          !f.system.GetModifierOwnedByCount("child", f.slots[2]), "continue after stack rejection, include dead");
    check(effect->Remove({}, 0) && f.system.GetAllModifiers().empty(), "remove matching minor bonuses");
    check(f.system.AttachModifier(f.slots[0], "child", true).code == 0 &&
          !effect->Remove({}, 0) && f.system.GetAllModifiers().empty(), "missing child does not stop removal");
}

void players() {
    Fixture f;
    auto effect = f.create<GameEffects::Effects::AttachModifierToPlayerType>();
    check(effect && !effect->Apply({}, 0) && !effect->Remove({}, 0), "default invalid player");
    f.parent->arguments.emplace_back("PlayerType", "1.99");
    effect = f.create<GameEffects::Effects::AttachModifierToPlayerType>();
    check(effect && effect->Apply(f.target, 0) && f.system.GetModifierOwnedByCount("child", f.slots[1]) == 1,
          "use numeric player, ignore subject");
    f.map.processor.players[1].valid = false;
    check(!effect->Apply({}, 0) && !effect->Remove({}, 0), "no valid player");
    f.map.processor.players[1].valid = true;
    check(effect->Remove({}, 0) && !effect->Remove({}, 0), "remove first player child");
}

struct UnitFixture : owner_tests::Fixture {
    Simulation::CityTransfer::World world{cities};
    Simulation::CityTransfer::Player player{world, 0};
    Simulation::CityTransfer::Roster roster{player};
    GameCore::Unit::Instance& unit = *grants.InitUnit(0, owner_tests::warrior, owner_tests::center);
    GameCore::AI::ValueManager values{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields plots{map, values};
    ev::Objects objects{cities, plots, {}};
    GameEffects::Instance effects{objects.pool, {.unit_grants = &grants}};
    UnitServices& services = *effects.units();
    Object target = objects.MakeObject(&unit);
    std::shared_ptr<GameEffects::SimpleModifierDefinition> def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    UnitFixture() {
        game.player_to_index[0] = game.player_to_id[0] = game.players[0].id = 0;
        services.health = this;
        trace.clear();
    }
    void Send(Simulation::Movement::Event e) override {
        if (e.type == Simulation::Movement::EventType::unit_restored) trace += "restored ";
    }
    void Kill(Simulation::Combat::MeleeUnit& u, bool delay, Id player) override {
        check(&u == &unit.health && delay && player == -1, "delayed death without attacker");
        lifetime.Kill(u, delay, player);
    }
    GameEffects::EffectParameters parameters() { return {effects, std::make_shared<DefinitionRef>(def), target}; }
    Effect create(const char* name) {
        ModifierRegistry registry;
        auto hash = GameCore::Utilities::MakeHash(name);
        registry.rows.push_back({0, hash, 4});
        RegisterEffects(registry, effects);
        auto factory = registry.effects.at(0);
        check(factory && factory->type == hash && !factory->validate(def), "unit effect registration");
        auto effect = factory->create(def, target);
        check(effect && !effect->apply({}, 4) && !effect->remove({}, 4), "reject nonunit subject");
        return *effect;
    }
};

void unit_teardown() {
    Simulation::Test::ConstructionFixture map;
    Simulation::Test::DefinitionContext catalog{map.game};
    auto& unit = map.grants.State(0).units.try_emplace(9, 0, 0, 9).first->second;
    GameEffects::ObjectPool pool;
    GameEffects::ModifierEffectReference effect;
    {
        GameEffects::Instance game{pool, {.unit_grants = &map.grants}};
        GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDamage> factory;
        auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
        effect = factory.Create({game, std::make_shared<DefinitionRef>(def), {}});
        check(effect && !unit.unit_services.expired(), "unit bound while game exists");
    }
    auto& product = dynamic_cast<GameEffects::Effects::AdjustUnitDamage&>(*effect);
    check(unit.unit_services.expired() && !product.Apply(&unit) && !product.Remove(&unit),
          "retained effect cannot use services after teardown");
}

void scenario_heal() {
    UnitFixture f;
    f.services.unit_reports = &f;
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
    std::array<Simulation::TrainingDefinition, 2> rows{};
    Simulation::PlayerUnitProduction production;
    Simulation::UnitTraining training{rows, production, nullptr};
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
    GameCore::Unit::Instance* granted = nullptr;
    f.live.created = [&](auto& unit, auto city) {
        check(city == init::none && unit.type == 1 && unit.owner == 0 &&
              f.stats.GetNumUnitsConstructed(1) == 0, "no city and signal before stats");
        granted = &unit;
    };
    check(free.apply(f.target, 4) && granted && f.stats.GetNumUnitsConstructed(1) == 1 &&
          !free.remove(f.target, 4) && player.units.size() == 2 &&
          !GameEffects::Effects::GrantFreeUnitByDomain().SupportsRemove(),
          "domain grant uses production eligibility and ignores purchase-only candidate");
    auto location = std::exchange(f.unit.operations.location, init::invalid);
    check(free.apply(f.target, 4) && player.units.size() == 2,
          "invalid location succeeds without creation");
    f.unit.operations.location = location;

    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    defs.yields = {{Simulation::PlotYield::food}, {Simulation::PlotYield::production}, {Simulation::PlotYield::gold}};
    f.services.yields = &defs;
    rows[1].cost = 31;
    f.grants.economic = Simulation::Economic{67};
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
    f.grants.types[1].hash = GameCore::Utilities::MakeHash("UNIT_COLOMBIAN_LLANERO");
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields yields{f.map, defs};
    ev::Objects objects{f.cities, yields, {}};
    GameEffects::Instance effects(objects.pool);
    Simulation::Combat::ProposalBindings bindings{f.game};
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
    using namespace Simulation::Combat;
    auto attack = std::make_shared<GameEffects::Objects::ProposedCombat>(
        GameEffects::ProposedCombat{f.unit.health, enemy.health, nullptr, CombatType::melee}, &objects);
    check(effect && !effect->apply(owner, 8) && effect->apply(attack, 8) &&
          effect->remove(attack, 8) && attack->GetCombat()->attack == 4 &&
          attack->GetCombat()->defense == 0, "two friendly matches across layers, no undo");
    f.def->arguments[0].value = "-1.25";
    auto defense = std::make_shared<GameEffects::Objects::ProposedCombat>(
        GameEffects::ProposedCombat{enemy.health, f.unit.health, nullptr, CombatType::melee}, &objects);
    auto penalty = factory->create(f.def, owner);
    check(penalty && penalty->apply(defense, 8) && defense->GetCombat()->defense == -4 &&
          defense->GetCombat()->attack == 0, "defender centered signed Q8 bonus");
    auto apply = effect->apply;
    effect.reset();
    check(owner.use_count() == references + 2 && apply(attack, 8) && attack->GetCombat()->attack == 8,
          "last dispatch reference keeps the original amount and owner alive");
    apply = {};
    check(owner.use_count() == references + 1, "final dispatch release destroys one product");
    f.def->arguments[1].value = "UNIT_UNKNOWN";
    {
        auto missing = factory->create(f.def, owner);
        check(missing && missing->apply(attack, 8) && attack->GetCombat()->attack == 8,
              "unknown unit type matches no neighbors");
        auto wrong = factory->create(f.def, std::make_shared<GameEffects::Objects::ModifierObject>(0));
        check(wrong && !wrong->apply(attack, 8), "owner without player interface");
    }
    f.unit.operations.location = init::invalid;
    check(!penalty->apply(defense, 8) && defense->GetCombat()->defense == -4, "invalid center");
    penalty.reset();
    check(owner.use_count() == references, "all product owners released");
    f.unchanged_rng();
}

void combat_adjustments() {
    UnitFixture f;
    auto& health = f.unit.health;
    health.combat = 20;
    health.era = Simulation::Combat::Era{2, 0};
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

    Simulation::CoastalRaid::Capture capture{f.lifetime, f, f};
    f.grants.types[0].hash = GameCore::Utilities::MakeHash("UNIT_CAPTURE");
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
    GameEffects::Effects::AdjustUnitDamage effect;
    auto& health = f.unit.health;
    health.damage = 12;
    check(std::string_view(effect.GetTypeName()) == "EFFECT_ADJUST_UNIT_DAMAGE" && effect.Initialize(f.parameters()) &&
          effect.Apply(&f.unit) && health.damage == 12 && f.trace.empty(), "zero damage default");
    f.def->arguments = {{"Amount", "-14.5"}};
    check(effect.Initialize(f.parameters()) && effect.Apply(&f.unit) && !health.damage &&
          effect.Remove(&f.unit) && health.damage == 15, "floor signed Q8 and reverse delta after clamp");
    f.def->arguments = {{"Amount", "85.9"}};
    auto bound = f.create(effect.GetTypeName());
    check(bound.apply(f.target, 4) && health.damage == 100 && health.delayed_death &&
          f.trace == "damage damage damage death sight ", "manager requests death after reporting damage");
    f.unchanged_rng();
}

void unit_movement() {
    UnitFixture f;
    GameEffects::Effects::RestoreUnitMovement effect;
    auto& move = f.moving(f.unit);
    move.remaining_q8 = 11;
    move.attacks_remaining = 0;
    f.unit.EditCombatModifiers().ChangeBonusAttacks(1);
    f.roster.attacks = [&](unsigned id, int value) {
        check(id == f.unit.id && value == 2, "restore bonus attacks on target");
        f.trace += "attacks ";
    };
    check(std::string_view(effect.GetTypeName()) == "EFFECT_RESTORE_UNIT_MOVEMENT" && effect.Initialize(f.parameters()) &&
          effect.Apply(&f.unit) && move.remaining_q8 == 512 && move.attacks_remaining == 2 &&
          f.trace == "restored attacks ", "restore movement before attacks by default");
    move.remaining_q8 = 100;
    move.attacks_remaining = 0;
    check(!effect.Remove(&f.unit) && move.remaining_q8 == 100 && !move.attacks_remaining,
          "removal does nothing");
    f.def->arguments = {{"MovementOnly", "true"}};
    auto bound = f.create(effect.GetTypeName());
    check(bound.apply(f.target, 4) && !bound.remove(f.target, 4) && move.remaining_q8 == 512 &&
          !move.attacks_remaining && f.trace == "restored attacks restored ", "movement only");
    f.unchanged_rng();
}

void unit_maintenance() {
    UnitFixture f;
    GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance effect;
    Simulation::ResourceClimate climate;
    Simulation::UnitActivation activation{0, climate};
    auto& move = f.moving(f.unit);
    Simulation::TurnUnit unit{move, f.unit.health, f.unit.operations};
    auto& record = activation.units.try_emplace(f.unit.id, unit).first->second;
    activation.definitions[move.type] = {0, 2};
    GameCore::Player::Resources stock{Simulation::Economic{100}, {GameCore::Definition::Resource_Consumption{true, 0, 0, 100}}};
    GameCore::Player::Influence influence;
    auto& state = f.roster.grants;
    Simulation::PlayerUpkeep upkeep{f.techs, state.techs, state.treasury, f.culture, state.culture, influence, stock};
    upkeep.unit_activation = &activation;
    f.roster.manager.upkeep = &upkeep;
    check(std::string_view(effect.GetTypeName()) == "EFFECT_ADJUST_UNIT_IGNORE_RESOURCE_MAINTENANCE" &&
          effect.Initialize(f.parameters()) && effect.Apply(&f.unit) && !record.GetIgnoreResourceMaintenance() &&
          effect.Remove(&f.unit) && record.GetIgnoreResourceMaintenance(), "default false removes to true");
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
        unit_teardown();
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

#include "GameEffects/Effects/UnitHealing.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Unit/Movement.hpp"
#include "HealingFixture.hpp"
#include "UnitAmountEffectFixture.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameEffects/Collections/Roster.hpp"
#include "GameEffects/Requirements/Unit.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "Database/Sqlite.hpp"

#include "GameCore/City/Districts.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"

#include <stdexcept>

extern "C" {
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_close(sqlite3*);
}

namespace {
using healing_tests::Log;
using namespace Simulation;
using namespace Simulation::Combat;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void territory_effects() {
    Test::ConstructionFixture f;
    f.processor.players[0].valid = true;
    auto& actor = *f.grants.State(0).AddUnitSlot();
    Test::UnitAmountFixture live{f.cities, actor};
    auto& unit = actor.health;
    using Ordinary = GameEffects::Effects::AdjustUnitHealingModifiers;
    Ordinary ordinary;
    GameEffects::Effects::AdjustUnitHealingReligionModifiers faith;
    check(ordinary.Apply(nullptr) && ordinary.Remove(nullptr) && faith.Apply(nullptr) && faith.Remove(nullptr),
          "both effects accept missing subjects");
    for (auto type : {"ALL", "FRIENDLY", "NEUTRAL", "ENEMY"}) {
        live.definition->arguments = {{"Amount", "3.99609375"}, {"Type", type}};
        check(ordinary.Initialize(live.params), "ordinary territory names accepted");
        live.definition->arguments = {{"Amount", "-1.00390625"}, {"Type", type}};
        check(faith.Initialize(live.params), "religious territory names accepted");
        auto product = GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers>()
            .Create(live.params);
        check(ordinary.Apply(&actor) && product && product->Apply(live.subject, 1), "effects applied");
        const std::string_view name = type;
        auto expected = [&](std::string_view territory, int amount) {
            return name == "ALL" || name == territory ? amount : 0;
        };
        check(unit.healing == GameCore::Unit::HealthModifiers{expected("ENEMY", 3), expected("NEUTRAL", 3), expected("FRIENDLY", 3)}
              && unit.religious_healing == GameCore::Unit::HealthReligionModifiers{expected("ENEMY", -2), expected("NEUTRAL", -2),
                                                                  expected("FRIENDLY", -2)},
              "integer amounts assigned to matching counters");
        check(ordinary.Remove(&actor) && product->Remove(live.subject, 1) && unit.healing == GameCore::Unit::HealthModifiers{} &&
              unit.religious_healing == GameCore::Unit::HealthReligionModifiers{}, "remove reverses each counter");
    }
    GameEffects::Factories::EffectFactory<Ordinary> factory;
    live.definition->arguments = {{"Type", "enemy"}, {"Amount", "-1.00390625"}};
    check(!ordinary.Initialize(live.params) && !factory.Create(live.params) && ordinary.Apply(&actor) &&
          unit.healing == GameCore::Unit::HealthModifiers{-2, 0, 0} && ordinary.Remove(&actor) &&
          !faith.Initialize(live.params) && faith.Apply(&actor) &&
          unit.religious_healing == GameCore::Unit::HealthReligionModifiers{-2, 0, 0} && faith.Remove(&actor),
          "amount stored before exact type validation");
    live.definition->arguments.clear();
    check(!factory.Create(live.params), "missing Type rejected");
    live.definition->arguments = {{"Type", "ALL"}};
    auto product = factory.Create(live.params);
    check(product && product->SupportsRemove() && !product->Apply(live.owner, 0) &&
          product->Apply(live.subject, 0) && product->Remove(live.subject, 0) &&
          unit.healing == GameCore::Unit::HealthModifiers{}, "zero fallback through unit factory");
}

namespace collect = Modifiers::Collections;
namespace ev = Modifiers::Events;
using GameCore::Utilities::MakeHash;

void naval_promotions() {
    Test::ConstructionFixture f;
    f.processor.players[0].valid = true;
    auto& ship = *f.grants.State(0).AddUnitSlot();
    f.game.player_to_index[0] = f.game.player_to_id[0] = f.game.players[0].id = 0;
    ev::Objects objects{f.cities, f.yields, {}};
    Modifiers::EffectBindings bindings;
    const auto type = MakeHash("MODIFIER_PLAYER_UNIT_ADJUST_HEAL_PER_TURN");
    bindings.modifiers.rows.push_back({MakeHash("COLLECTION_OWNER"), MakeHash("EFFECT_ADJUST_UNIT_HEALING_MODIFIERS"), type});
    GameEffects::Instance effects{objects.pool, std::move(bindings)};
    auto& system = effects.GetModifierSystem();
    ev::GameplayEvents events{objects, system};
    for (auto territory : {"NEUTRAL", "ENEMY"}) {
        auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
        definition->id = std::string("AUXILIARY_SHIPS_") + territory + "_TERRITORY_HEAL";
        definition->type = type;
        definition->arguments = {{"Type", territory}, {"Amount", std::string_view(territory) == "ENEMY" ? "5" : "10"}};
        system.AddModifierDefinition(definition);
        objects.rules[{ev::Source::promotion, 1}].modifiers.push_back(definition->id);
    }
    objects.rules.at({ev::Source::promotion, 1}).hash = MakeHash("PROMOTION_AUXILIARY_SHIPS");
    auto& unit = ship.health;
    unit.naval_domain = true;
    UnitEndPlot water{f.p->index, true};
    TurnUnit turn{f.grants.State(0).movement.units.at(ship.id), unit, ship.operations};
    turn.plot = &water;
    turn.SetEligibleToHeal(true);
    unit.damage = 65;
    Log log;
    turn.healing.territory = Territory::neutral;
    const auto draws = f.gameplay.GetCallCount();
    turn.Heal(log);
    check(log.calls.empty(), "ordinary ship cannot heal in neutral territory");
    events.OnUnitPromotionEarned_AttachGameEffects(&ship, 1);
    check(unit.healing == GameCore::Unit::HealthModifiers{5, 10, 0}, "naval promotion attached both registered effects");
    turn.Heal(log);
    turn.healing.territory = Territory::enemy;
    turn.Heal(log);
    check(log.calls == "DHDH" && log.actual == 5 && unit.damage == 50, "neutral and enemy turns read the unit counters");
    events.OnUnitPromotionRevoked_DetachGameEffects(&ship, 1);
    turn.Heal(log);
    check(unit.healing == GameCore::Unit::HealthModifiers{} && unit.damage == 50 &&
          f.gameplay.GetCallCount() == draws, "revocation restores naval restrictions without gameplay draws");
}

void stock(Test::ConstructionFixture& f) {
    const int cothon = GameCore::Definitions::GetDistrictDefinitions().FindIndex("DISTRICT_COTHON");
    const int sea = GameCore::Definitions::GetFeatureDefinitions().FindIndex("FEATURE_DEAD_SEA");
    check(cothon >= 0 && sea >= 0, "stock district and feature");
    f.defs.districts.resize(cothon + 1);
    f.defs.districts[cothon].hash = MakeHash("DISTRICT_COTHON");
    f.defs.features.resize(sea + 1);
    f.defs.features[sea] = {MakeHash("FEATURE_DEAD_SEA"), true};
    f.game.player_to_index[0] = f.game.player_to_id[0] = f.game.players[0].id = 0;
    f.grants.types.resize(2);
    f.grants.types[0].domain = 0;
    f.grants.types[1].domain = 2;
    auto& player = f.grants.State(0);
    auto& ship = *player.AddUnitSlot();
    auto& medic = *player.AddUnitSlot();
    ship.type = 0;
    medic.type = 1;
    ship.operations.location = medic.operations.location = f.p->location;
    ship.health.naval_domain = true;
    GameCore::Map::Instance map{f.map, f.world};
    auto& terrain = map.GetTerrainBuilder();
    f.game.map_instance = &map;
    DistrictConstruction::Placed district{f.yields, *f.p, 0};
    district.work.id = 19;
    district.work.SetType(cothon);
    district.work.SetLocation(f.map, f.p->location.x, f.p->location.y);
    district.work.SetCity(f.city);
    f.plot.district = &district.state;
    f.yields.cities[0].districts.push_back(&district.state);
    ev::Objects objects{f.cities, f.yields, [&](GameCore::Player::ComponentID key) {
        return key == district.work.GetComponentID(f.yields) ? &district.instance : nullptr;
    }};
    Requirements::PlotConditions plots{terrain, {}};
    const std::string domains[]{"DOMAIN_SEA", "DOMAIN_AIR", "DOMAIN_LAND"};
    Requirements::UnitConditions units{plots, domains};
    auto move = [&](GameCore::Unit::Instance& unit, PlotCoord to) {
        const auto from = std::exchange(unit.operations.location, to);
        f.game.GetSignals().unit_moved.Emit(&unit, from, to);
    };
    collect::Roster roster;
    Modifiers::EffectBindings bindings;
    bindings.unit_grants = &f.grants;
    bindings.plot_conditions = &plots;
    for (const auto* name : {"COLLECTION_PLAYER_UNITS", "COLLECTION_ALL_UNITS"})
        bindings.modifiers.collections.push_back(std::make_shared<Modifiers::CollectionFactory>(
            roster.Factory(MakeHash(name), name).value()));
    GameEffects::Instance effects{objects.pool, std::move(bindings)};
    effects.GetRequirementSystem().units = &units;
    auto& system = effects.GetModifierSystem();
    auto& db = effects.GetDatabaseUtility();
    ev::GameplayEvents events{objects, system};
    collect::Unit naval{objects.MakeObject(&ship), 0}, land{objects.MakeObject(&medic), 0};
    collect::Player owner{objects.MakeObject(&f.game.players[0]), 0};
    owner.units = {&naval, &land};
    roster.alive = {&owner};
    roster.player = [&](int id) { return id == 0 ? &owner : nullptr; };
    const auto draws = f.gameplay.GetCallCount();
    auto bind = [&](ev::Source source, int id, const char* name, const char* query, int count) {
        auto& rule = objects.rules[{source, id}];
        rule.hash = MakeHash(name);
        for (const auto& row : db.GetModifierDefinitions(query, name)) {
            const auto type = row->GetTypeId();
            if (type == MakeHash("MODIFIER_PLAYER_UNIT_ADJUST_HEAL_PER_TURN") ||
                type == MakeHash("MODIFIER_PLAYER_UNITS_ADJUST_HEAL_PER_TURN"))
                rule.modifiers.push_back(row->GetId());
        }
        check(int(rule.modifiers.size()) == count, name);
    };
    int id = 0;
    for (auto name : {"PROMOTION_AUXILIARY_SHIPS", "PROMOTION_SUPPLY_FLEET", "PROMOTION_SUPER_CARRIER"}) {
        bind(ev::Source::promotion, ++id, name, db.GetUnitPromotionModifiersSql(), 2);
        events.OnUnitPromotionEarned_AttachGameEffects(&ship, id);
        check(ship.health.healing == GameCore::Unit::HealthModifiers{5, 10, 0}, name);
        events.OnUnitPromotionRevoked_DetachGameEffects(&ship, id);
        check(ship.health.healing == GameCore::Unit::HealthModifiers{}, "promotion cleared");
    }
    bind(ev::Source::ability, 1, "ABILITY_HEAL_NEUTRAL_TERRITORY", db.GetUnitAbilityModifiersSql(), 1);
    bind(ev::Source::ability, 2, "ABILITY_MEDIC_HEAL", db.GetUnitAbilityModifiersSql(), 1);
    bind(ev::Source::promotion, 4, "PROMOTION_CHAPLAIN", db.GetUnitPromotionModifiersSql(), 1);
    events.OnUnitAbilityEarned_AttachGameEffects(&ship, 1);
    events.OnUnitAbilityEarned_AttachGameEffects(&medic, 2);
    events.OnUnitPromotionEarned_AttachGameEffects(&medic, 4);
    check(ship.health.healing == GameCore::Unit::HealthModifiers{40, 50, 40}, "Medic and Chaplain include distance zero");
    move(ship, f.neighbor(0)->location);
    check(ship.health.healing.neutral == 50, "adjacent ship stays in range");
    move(medic, {1, 1});
    check(ship.health.healing == GameCore::Unit::HealthModifiers{0, 10, 0}, "owner movement removes both auras");
    events.OnUnitPromotionRevoked_DetachGameEffects(&medic, 4);
    move(medic, f.p->location);
    check(ship.health.healing.neutral == 30, "only surviving aura returns");
    events.OnUnitAbilityRevoked_DetachGameEffects(&medic, 2);
    events.OnUnitAbilityRevoked_DetachGameEffects(&ship, 1);
    check(ship.health.healing == GameCore::Unit::HealthModifiers{} && medic.health.healing == GameCore::Unit::HealthModifiers{},
          "revoked ability effects removed");

    bind(ev::Source::district, cothon, "DISTRICT_COTHON", db.GetDistrictModifiersSql(), 1);
    events.OnDistrictConstructed_AttachGameEffects(district.instance, true);
    move(ship, f.p->location);
    check(!ship.health.healing.friendly, "incomplete Cothon");
    district.state.complete = true;
    plots.district_constructed.Emit(district.work);
    check(ship.health.healing == GameCore::Unit::HealthModifiers{0, 0, 100} && !medic.health.healing.friendly,
          "completed Cothon applies only to owned sea units");
    const auto district_owner = objects.MakeObject(&district.instance);
    auto duplicate = system.AttachModifier(district_owner, "COTHON_HEALFRIENDLY", true);
    check(duplicate.modifier && system.GetModifierAffectedByCount("COTHON_HEALFRIENDLY", naval.object) == 2 &&
          ship.health.healing.friendly == 100, "two Cothon sources respect the subject stack limit");
    system.ClearModifier(duplicate.modifier);
    duplicate.modifier.reset();
    check(ship.health.healing.friendly == 100, "removing a duplicate retains one bonus");
    move(ship, f.neighbor(0)->location);
    check(!ship.health.healing.friendly, "outside the purchasing city");
    move(ship, f.p->location);
    check(ship.health.healing.friendly == 100, "return to the purchasing city");
    events.OnDistrictPillaged_DetachGameEffects(&district.instance);
    check(!ship.health.healing.friendly, "pillaged Cothon detached");

    Modifiers::EventRules rules{objects, system};
    for (const auto& row : db.GetModifierDefinitions(db.GetGameModifiersSql()))
        if (row->GetTypeId() == MakeHash("MODIFIER_ALL_UNITS_ADJUST_HEAL_PER_TURN")) rules.game.push_back(row->GetId());
    check(rules.game.size() == 1, "one stock global unit healing modifier");
    f.other(0).feature = sea;
    events.OnGameStarted_AttachGameEffects(rules);
    check(medic.health.healing == GameCore::Unit::HealthModifiers{100, 100, 100} &&
          ship.health.healing == GameCore::Unit::HealthModifiers{}, "Dead Sea applies to adjacent land units");
    move(medic, {1, 1});
    check(!medic.health.healing.enemy && f.gameplay.GetCallCount() == draws, "moving away removes healing without draws");
    system.ClearAllModifiers();
}

void stock_database(const char* path) {
    sqlite3* raw = nullptr;
    const auto status = sqlite3_open_v2(path, &raw, 1, nullptr);
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    check(!status, "open gameplay database read-only");
    Test::ConstructionFixture f;
    f.processor.players[0].valid = true;
    auto* previous = GameCore::Context::Globals::ms_pkCurrentContext;
    auto catalog = std::make_unique<Test::DefinitionContext>(f.game);
    auto& context = catalog->context;
    context.Initialize(nullptr, std::make_unique<Database::SQLiteConnection>(raw));
    context.StartupGame();
    stock(f);
    context.ShutdownGame();
    context.Uninitialize();
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
}

void instant_and_action() {
    Test::ConstructionFixture f;
    f.processor.players[0].valid = true;
    auto& actor = *f.grants.State(0).AddUnitSlot();
    Test::UnitAmountFixture live{f.cities, actor};
    auto& unit = actor.health;
    Log log;
    live.effects.units()->health = &log;
    using Heal = GameEffects::Effects::AdjustUnitHeal;
    auto heal = Test::CreateAmount<Heal>(live, "5.00390625");
    check(!heal->Apply(live.subject, 1) && log.calls.empty(), "no SetDamage when already healthy");
    unit.damage = 4;
    check(!heal->Apply(live.subject, 1) && unit.damage == 0 && log.calls == "DQC",
          "instant heal clears queue without UnitHealed, returns false");
    check(!heal->SupportsRemove() && !heal->Remove(live.subject, 1) && unit.damage == 0, "instant heal is irreversible");
    unit.damage = 99;
    heal = Test::CreateAmount<Heal>(live, "-0.00390625");
    check(!heal->Apply(live.subject, 2) && unit.damage == 100 && log.calls == "DQCD",
          "negative amount can damage without manager kill");
    unit.damage = INT32_MAX;
    check(!heal->Apply(live.subject, 2) && !unit.damage && log.calls == "DQCDDQC", "wrapped subtraction before max");

    auto& move = f.grants.State(0).movement.units.at(actor.id);
    auto grant = Test::CreateAmount<GameEffects::Effects::GrantHealAfterAction>(live, nullptr);
    SetHealAfterAction(move, true);
    check(CanHealAfterAction(move) && !move.eligible_to_heal, "action permission is separate from eligibility");
    check(!grant->SupportsRemove() && grant->Remove(live.subject, 3) && !CanHealAfterAction(move) &&
          grant->Apply(live.subject, 3) && move.can_heal_after_action, "explicit remove clears even when unsupported");
}

} // namespace

int main(int argc, char** argv) {
    territory_effects();
    naval_promotions();
    if (argc > 1) stock_database(argv[1]);
    instant_and_action();
}

// XP2 test 0x2580910 AdjustDisableHealing::AdjustDisableHealing

#include "c6/game_effects_external_types.hpp"
#include "c6/game_effects_objects_emergency.hpp"
#include "c6/game_effects_objects_trade_route.hpp"
#include "c6/governor_effects.hpp"
#include "c6/relations.hpp"
#include "c6/trade_collections.hpp"
#include "c6/production_modifiers.hpp"
#include "c6/purchase.hpp"
#include "effect_owner_fixture.hpp"

namespace {
void resolution_prices() {
    using namespace c6::modifiers;
    OwnerFixture f;
    PlayerUnitProduction units;
    units.entries.resize(1);
    units.entries[0].cost = 100;
    TrainingDefinition defs[1]{};
    UnitTraining training{defs, units, &f.city.city};
    auto& queue = f.city.queue;
    queue.effects.units = &training;
    Treasury treasury{0};
    religion::FaithInputs inputs{.world = f.faith, .cities = {}};
    CityPurchase purchase{queue, 0, treasury, f.religion, inputs, f};
    ModifierSystem system;
    EventRules rules{f.objects, system};
    congress::Manager manager;
    ev::BindCongressObjects(rules, manager);
    const auto owner = ev::MakeCongressObject(f.objects);
    auto collection = std::make_shared<CollectionFactory>();
    collection->type = 1;
    collection->create = [](const Object& object) {
        auto result = std::make_shared<Owner>();
        result->Initialize(object);
        return result;
    };
    auto factory = std::make_shared<EffectFactory>();
    factory->type = 2;
    factory->create = [&](const Definition& def, const Object& object) {
        check(object == owner, "resolution attached to Congress");
        const auto& args = def->GetArguments();
        check(args.size() == 2 && args[0].name == "Amount" && args[1].name == "YieldType",
              "Congress supplies the selected yield alongside the base amount");
        production_modifiers::AdjustPlayerBuffUnitProductionYield buff;
        const auto yield = args[1].value == "YIELD_PRODUCTION" ? 1 : 2;
        check(buff.Initialize({.amount_q8 = std::stoi(args[0].value) * 256, .yield = yield}),
              "initialize resolution price effect");
        Effect effect;
        effect.apply = [&, buff](const Object&, int) { return buff.Apply(units); };
        effect.remove = [&, buff](const Object&, int) { return buff.Remove(units); };
        return effect;
    };
    system.GetLibrary().factories[3] = std::make_shared<DynamicModifierFactory>(Resolve{}, collection, factory);
    for (const auto& [name, amount] : {std::pair{"discount", "50"}, {"premium", "-100"}}) {
        auto def = std::make_shared<SimpleModifierDefinition>();
        def->id = name;
        def->type = 3;
        def->arguments.emplace_back("Amount", amount);
        system.AddModifierDefinition(def);
    }
    const auto kind = congress::TargetKind::yield;
    manager.target_definitions[kind] = {{71, "YIELD_PRODUCTION"}, {72, "YIELD_GOLD"}};
    manager.definitions = {{8, 108}};
    manager.definitions.front().effects = {{1, "discount"}, {2, "premium"}};
    congress::Resolution r(8, kind);
    r.winner = 0;
    r.options[0] = 1;
    r.target->final_target = 71;
    manager.ApplyResolution(r);
    check(system.GetModifiersOwnedBy(owner).size() == 1 && queue.GetUnitProductionCost(0, 0) == 50 &&
          purchase.GetUnitPurchaseCost(PurchaseYield::gold, 0, 0) == 400, "production discount only");
    manager.RemoveEffects();
    check(system.GetModifiersOwnedBy(owner).empty() && queue.GetUnitProductionCost(0, 0) == 100,
          "session expiry removes the production discount");
    r.options[0] = 2;
    r.target->final_target = 72;
    manager.ApplyResolution(r);
    check(queue.GetUnitProductionCost(0, 0) == 100 &&
          purchase.GetUnitPurchaseCost(PurchaseYield::gold, 0, 0) == 800, "gold premium only");
    manager.RemoveEffects();
    check(purchase.GetUnitPurchaseCost(PurchaseYield::gold, 0, 0) == 400 &&
          units.GetFavoredProductionYield() == PurchaseYield::none, "gold premium expires");
}
} // namespace

int main() {
    resolution_prices();
    OwnerFixture f;
    auto& objects = f.objects;
    modifiers::ModifierSystem system;
    modifiers::EventRules rules{objects, system};
    ev::BindGameObjects(rules);
    auto game = ev::MakeGameObject(objects, 0, 0);
    auto congress_owner = ev::MakeCongressObject(objects);
    check(game == rules.game_object(0, 0) && game != rules.game_object(0, 1) &&
          congress_owner == ev::MakeCongressObject(objects) && congress_owner != game,
          "game and congress share only identical owners");
    auto team = ev::MakeObject(objects, 1);
    check(team == ev::MakeObject(objects, 1) && team != ev::MakeObject(objects, 2), "team by ID");
    ev::ImprovementReference key(f.cities, &f.p, 3);
    auto improvement = ev::MakeObject(objects, key);
    check(improvement == ev::MakeObject(objects, key), "shared improvement");
    ++key.owner;
    check(improvement != ev::MakeObject(objects, key), "snapshot distinguishes previous owner");

    identity::Player player{.id = 0};
    identity::Context context{.map = &f.map};
    governors::Rules governor_rules;
    governors::Governors governors{player, context, governor_rules};
    auto* governor = governors.Add();
    governor->owner = 0;
    auto owner = ev::MakeObject(objects, governors, governor, 1, -5);
    check(owner == ev::MakeObject(objects, governors, governor, 1, -5) &&
          owner != ev::MakeObject(objects, governors, governor, 1, 5) &&
          dynamic_cast<governors::GovernorObject&>(*owner).GetGovernor() == governor,
          "live governor with signed subtype value");

    namespace col = modifiers::collections;
    diplomacy::DiplomaticRelations diplomacy{4};
    congress::EmergencyStore store;
    col::Roster roster;
    col::DiplomaticRoster groups{roster, store, diplomacy};
    trade::Manager manager(f.map);
    col::TradeRoster routes{groups, manager};
    modifiers::AllianceEffects effects{system, diplomacy, {}};
    ev::BindAllianceObjects(objects, effects);
    ev::BindRouteObjects(objects, routes, manager);
    const col::AllianceReference pair{1, 2, 6};
    auto alliance = ev::MakeObject(objects, pair);
    check(effects.make_object({2, 1, 6}) == alliance && groups.alliance_object(pair) == alliance &&
          groups.alliance(alliance) == pair && !groups.alliance(game), "canonical alliance owner");
    map::Instance world(f.map, f.b);
    auto reference = ev::MakeEmergencyReference(1, 7, -1);
    auto event = ev::MakeObject(objects, store, {world}, reference);
    check(reference == congress::EmergencyStore::Key{1, 7, -1} && groups.emergency(event) == reference &&
          !groups.emergency(alliance) && event == ev::MakeObject(objects, store, {world}, reference),
          "emergency preserves wildcard start");
    const trade::CityID a{1, 1}, b{2, 3};
    trade::Route route;
    route.Initialize(4, 1, {}, a, b, 6);
    auto active = routes.MakeObject(route);
    auto preview = routes.MakePotentialTradeRouteObject(a, b);
    check(active == routes.MakeTradeRouteObject(a, b) && active != routes.MakeTradeRouteObject(b, a) &&
          preview != active && preview == routes.MakePotentialTradeRouteObject(a, b) &&
          active->GetInstanceId() > 0 && preview->GetInstanceId() < 0, "separate preview pool");
    check(!dynamic_cast<ev::TradeRouteInterface&>(*preview).GetRoute(), "preview missing");
    auto& current = manager.CreateTempRoute(a, b, -1);
    check(dynamic_cast<ev::TradeRouteInterface&>(*preview).EditRoute() == &current,
          "existing owner resolves newly created preview");
}

#if 0 // XP2 scaffold
// GameEffects::PlotGoodyHutReference
// XP2 test 0x23de1d0
void test_0x23de1d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23de1d0";
}
// XP2 test 0x23de1e0
void test_0x23de1e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23de1e0";
}
// XP2 test 0x242f410
void test_0x242f410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242f410";
}
// XP2 test 0x23de1f0
void test_0x23de1f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23de1f0";
}
// XP2 test 0x23de210
void test_0x23de210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23de210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::UnitGoodyHutReference
// XP2 test 0x23de160
void test_0x23de160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23de160";
}
// XP2 test 0x23de170
void test_0x23de170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23de170";
}
// XP2 test 0x242f330
void test_0x242f330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242f330";
}
// XP2 test 0x23de180
void test_0x23de180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23de180";
}
// XP2 test 0x23de1a0
void test_0x23de1a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23de1a0";
}
#endif // XP2 scaffold

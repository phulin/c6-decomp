#include "c6/game_effects_external_types.hpp"
#include "c6/collection_requirements.hpp"
#include "c6/roster_collections.hpp"
#include "c6/game_effects_objects_emergency.hpp"
#include "c6/game_effects_objects_trade_route.hpp"
#include "c6/governor_effects.hpp"
#include "c6/relations.hpp"
#include "c6/trade_collections.hpp"
#include "c6/production_modifiers.hpp"
#include "c6/purchase.hpp"
#include "effect_owner_fixture.hpp"

namespace {
namespace col = c6::modifiers::collections;

struct VictoryRoster : OwnerFixture {
    col::Roster roster;
    modifiers::Object home = ev::MakeObject(objects, 5), away = ev::MakeObject(objects, 2);
    col::Player first{std::make_shared<modifiers::ModifierObject>(10), 0};
    col::Player second{std::make_shared<modifiers::ModifierObject>(11), 1};
    col::Player rival{std::make_shared<modifiers::ModifierObject>(12), 2};
    col::Player minor{std::make_shared<modifiers::ModifierObject>(13), 3, false, true};
    col::Player dead{std::make_shared<modifiers::ModifierObject>(14), 4, true, false, false};

    modifiers::Object player_owner = objects.MakeObject(&game.players[0]);

    VictoryRoster() {
        config.slots[0].team = 5;
        first.team = second.team = minor.team = 5;
        rival.team = 2;
        dead.team = 8;
        roster.alive = {&second, &dead, &minor, &rival, &first};
        roster.majors = {&second, &dead, &rival, &first};
    }
};

void team_players() {
    VictoryRoster f;
    auto& roster = f.roster;
    check(col::TeamPlayers::GetTypeName() == "COLLECTION_TEAM_PLAYERS" &&
          roster.Factory(1, "COLLECTION_TEAM_PLAYERS")->create(f.home), "team player factory");
    col::TeamPlayers players(roster);
    modifiers::Objects out{f.away};
    check(players.Initialize(f.first.object) && players.GetItems(out) && out == modifiers::Objects{f.away},
          "missing team interface leaves existing output alone");
    check(players.Initialize(f.player_owner) && players.OnInitialize() && players.GetItems(out) &&
          out == modifiers::Objects{f.away, f.second.object, f.minor.object, f.first.object},
          "living team members include minors in roster order");
    f.config.slots[0].team = 2;
    check(players.Items(out) && out == modifiers::Objects{f.rival.object}, "read team each time");
    f.config.slots[0].team = 5;
    int changes = 0;
    players.GetOnChanged().Subscribe([&] { ++changes; });
    players.OnPlayerRemovedFromOrAddedToGame();
    roster.player_destroyed.Emit(f.dead);
    roster.player_initialized.Emit(f.minor);
    roster.revived.Emit(f.rival);
    check(changes == 4, "every player change invalidates exactly once");
}

void opposing_players() {
    VictoryRoster f;
    auto& roster = f.roster;
    check(col::MajorOpposingPlayers::GetTypeName() == "COLLECTION_MAJOR_OPPOSING_PLAYERS" &&
          roster.Factory(1, "COLLECTION_MAJOR_OPPOSING_PLAYERS")->create(f.home), "opposing factory");
    col::MajorOpposingPlayers players(roster);
    check(!players.OnInitialize() && !players.Initialize(f.first.object) &&
          roster.player_initialized.Empty() && roster.player_destroyed.Empty() && roster.revived.Empty(),
          "missing owner or team interface rejects subscriptions");
    check(players.Initialize(f.player_owner) && players.OnInitialize(), "cache team");
    f.config.slots[0].team = 2;
    f.minor.team = 3;
    modifiers::Objects out{f.away};
    check(players.GetItems(out) && out == modifiers::Objects{f.away, f.rival.object},
          "append living opponents of the cached team");
    f.config.slots[0].team = 5;
    std::vector<int> events;
    players.GetOnItemsAddedOrRemoved().Subscribe([&](const modifiers::Object& item, bool added) {
        events.push_back((added ? 1 : -1) * item->GetInstanceId());
    });
    for (auto* row : roster.alive) {
        roster.player_destroyed.Emit(*row);
        roster.player_initialized.Emit(*row);
        roster.revived.Emit(*row);
    }
    check(events == std::vector<int>{-14, 14, 14, -12, 12, 12},
          "item signals check major status and team even during death");
}

void major_teams() {
    VictoryRoster f;
    auto& roster = f.roster;
    check(col::MajorTeams::GetTypeName() == "COLLECTION_MAJOR_TEAMS" &&
          !roster.Factory(1, "COLLECTION_MAJOR_TEAMS"), "team factory needs object pool");
    const auto calls = f.gameplay.GetCallCount();
    const auto seed = f.gameplay.GetSeed();
    col::MajorTeams teams(roster);
    modifiers::Objects out{f.home, f.away, f.home};
    check(!teams.GetItems(out) && out.size() == 3, "unbound pool rejects direct query");
    roster.team_objects = &f.objects;
    check(teams.OnInitialize(), "no owner required");
    modifiers::Objects expected{f.home, f.away};
    std::sort(expected.begin(), expected.end());
    check(teams.GetItems(out) && out == expected, "sort and deduplicate the full output by pointer");
    check(teams.Items(out) && out == expected, "one pooled wrapper per living major team");
    int changes = 0;
    teams.GetOnChanged().Subscribe([&] { ++changes; });
    teams.OnPlayerRemovedFromOrAddedToGame(f.minor);
    teams.OnPlayerRemovedFromOrAddedToGame(f.dead);
    roster.player_initialized.Emit(f.minor);
    roster.revived.Emit(f.minor);
    roster.player_destroyed.Emit(f.minor);
    check(changes == 1, "only major events invalidate teams");

    modifiers::RequirementSystem system;
    requirements::CollectionRules rules{system};
    const auto type = init::MakeHash("COLLECTION_MAJOR_TEAMS");
    rules.factories.push_back(roster.Factory(type, "COLLECTION_MAJOR_TEAMS").value());
    rules.arguments = [](const auto&) {
        return requirements::CollectionArguments{"COLLECTION_MAJOR_TEAMS", {}, 0, 256};
    };
    rules.object = [&](const auto&) { return f.home; };
    requirements::CollectionCountEquals last_team(rules);
    check(last_team.Initialize({std::make_shared<requirements::Definition>(), f.home, f.home}) &&
          !last_team.IsMet(), "two major teams");
    f.first.alive = false;
    roster.player_destroyed.Emit(f.first);
    check(!last_team.IsMet(), "teammate remains");
    f.rival.alive = false;
    roster.player_destroyed.Emit(f.rival);
    check(last_team.IsMet(), "one surviving team");
    f.rival.alive = true;
    roster.revived.Emit(f.rival);
    roster.player_initialized.Emit(f.first);
    check(!last_team.IsMet() && changes == 5, "revival refreshes the collection requirement");
    check(calls == f.gameplay.GetCallCount() && seed == f.gameplay.GetSeed(), "no gameplay RNG draws");
}

void nested_victory_collections() {
    VictoryRoster f;
    f.first.object = f.player_owner;
    f.roster.alive = {&f.first, &f.rival};
    f.roster.majors = f.roster.alive;

    modifiers::RequirementSystem system;
    requirements::CollectionRules rules{system};
    for (const auto* name : {"COLLECTION_TEAM_PLAYERS", "COLLECTION_MAJOR_OPPOSING_PLAYERS"})
        rules.factories.push_back(f.roster.Factory(init::MakeHash(name), name).value());
    rules.object = [&](const auto& object) { return object == f.home ? f.home : f.player_owner; };
    rules.arguments = [](const requirements::Parameters& p) {
        return p.subject == p.context
            ? requirements::CollectionArguments{"COLLECTION_TEAM_PLAYERS", "MEMBER"}
            : requirements::CollectionArguments{"COLLECTION_MAJOR_OPPOSING_PLAYERS", "OPPONENT"};
    };
    system.set_types[1] = [] { return std::make_shared<requirements::TestAll>(); };
    auto add_set = [&](const char* name, unsigned type, const char* requirement) {
        check(rules.Register(type, requirement), "register nested requirement");
        auto leaf = std::make_shared<requirements::Definition>();
        leaf->id = requirement;
        leaf->type = type;
        system.AddRequirementDefinition(leaf);
        system.AddRequirementSetDefinition(std::make_shared<requirements::SetDefinition>(
            requirements::SetDefinition{{requirement}, name, 1}));
    };
    add_set("MEMBER", 2, "REQUIREMENT_COLLECTION_ALL_MET");
    add_set("OPPONENT", 3, "REQUIREMENT_NEVER_MET");
    auto team = std::make_shared<requirements::CollectionAnyMet>(rules);
    check(team->Initialize({std::make_shared<requirements::Definition>(), f.home, f.home}) &&
          team->GetRequirements().size() == 1 && !team->IsMet(), "unmet opposing player requirement");
    f.rival.alive = false;
    f.roster.player_destroyed.Emit(f.rival);
    check(team->IsMet(), "last opposing major removed from member requirement");
    f.rival.alive = true;
    f.roster.revived.Emit(f.rival);
    check(!team->IsMet(), "revived opponent restores unmet requirement");
    team.reset();
    check(f.roster.player_destroyed.Empty() && f.roster.player_initialized.Empty() && f.roster.revived.Empty(),
          "releasing the graph disconnects both collections");
}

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
    team_players();
    opposing_players();
    major_teams();
    nested_victory_collections();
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

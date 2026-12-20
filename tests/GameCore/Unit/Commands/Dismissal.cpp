#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/RecruitUnitsNode.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "UnitAmountEffectFixture.hpp"
#include "EffectDefinition.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameEffects/Effects/UnitActions.hpp"
#include "GameCore/Map/Plot/Yields.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "UnitOwnerFixture.hpp"

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace owner_tests;
namespace dc = DismissalCommands;
namespace cmd = UnitCommands;
namespace po = PlayerOperations;

struct Game : Fixture {
    const bool founders[2]{true, false};
    dc::State state{transfer, founders};
    GameCore::XP2::Unit::Commands::Manager registry;
    PlayerUnitProduction costs;
    std::vector<Id> reports;
    Id refreshed = -1;

    Game() {
        processor.players[0].alive = processor.players[1].alive = true;
        processor.turn = 12;
        lifetime.at_war = [](Id, Id) { return false; };
        state.players[0].stats = &stats;
        state.players[0].production = &costs;
        state.players[1].level = Influence::CivilizationLevel{false, true};
        state.players[1].suzerain = 0;
        costs.entries.resize(2);
        costs.entries[warrior].cost = 40;
        costs.entries[apostle].cost = 20;
        state.military_duration = 3;
        state.purchase_percent = 25;
        state.report_player = [&](Id id) { reports.push_back(id); };
        transfer.initialize = [&](Id owner, PlotCoord where, Hash type, bool levy) {
            auto* next = grants.InitUnit(owner, where, type);
            if (next) next->levied = levy;
            return next;
        };
        registry.worlds.dismissal = &state;
        registry.Initialize();
    }

    void UpdateEndTurnBlockingState(Id owner) override { refreshed = owner; }

    Unit& borrow(PlotCoord p, Id original = 1) {
        auto& unit = *grants.InitUnit(0, warrior, p);
        moving(unit).SetOriginalOwner(original);
        unit.levied = true;
        unit.levy_start = 10;
        unit.levy_duration = 3;
        return unit;
    }

    GameCore::City::Instance& city() {
        game.players[0].city_order = {17};
        auto& city = cities.players[0].cities.try_emplace(17, WorkerCityID{0, 17},
                                                         grants.State(0).religion).first->second;
        city.identity.location = center;
        return city;
    }
};

struct Dispatch {
    Game& game;
    ops::Context context;
    GameCore::Unit::Operations::Manager operations;
    cmd::Actor actor;
    GameCore::Cache::Unit::Manager cache;
    Dispatch(Game& f, Unit& u)
        : game(f), context{u.owner, u.id, 0, -1, 12, -1, -1, true, true, true, false,
                           false, true, true, 1, 1},
          operations{f.moving(u), u.operations, nullptr, context, f}, actor{operations, u},
          cache{f.registry, [this](Id owner, Hash id) -> cmd::Actor* {
                    return owner == context.owner && id == context.unit_id &&
                           game.lifetime.EditUnit({PlayerTypes(owner), id, ComponentID::UNIT}) ? &actor : nullptr;
                }, [](Id) { return true; }, [](Id) { return true; },
                [this](const GameCore::Messages::UnitCommand& message) { message.Execute(cache); }} {}
};

void registration() {
    Game f;
    GameCore::XP2::Unit::Commands::Manager blank;
    check(GameCore::Unit::Commands::Delete::GetCommandType(blank) == -1 && GameCore::Unit::Commands::Unlevy::GetCommandType(blank) == -1,
          "missing command IDs");
    GameCore::Unit::Commands::Delete::Register(blank, f.state);
    GameCore::Unit::Commands::Unlevy::Register(blank, f.state);
    check(blank.GetHandler(0)->GetHash() == dc::delete_unit &&
          blank.GetHandler(1)->GetHash() == dc::unlevy, "register in order");
    GameCore::Unit::Commands::Delete erase(f.state);
    GameCore::Unit::Commands::Unlevy release(f.state);
    check(GameCore::Unit::Commands::Delete::Create(f.state)->GetHash() == erase.GetHash() &&
          GameCore::Unit::Commands::Unlevy::Create(f.state)->GetHash() == release.GetHash(), "factory hashes");
    const auto d = GameCore::Unit::Commands::Delete::MakeRequest(f.registry);
    const auto r = GameCore::Unit::Commands::Unlevy::MakeRequest(f.registry);
    check(GameCore::Unit::Commands::Delete::GetCommandType(f.registry) == 2 && d.runtime_id == 2 && !d.parameters &&
          !d.flags && !d.from_user && GameCore::Unit::Commands::Unlevy::GetCommandType(f.registry) == 33 &&
          r.runtime_id == 33 && !r.parameters && !r.flags && !r.from_user, "preserve XP2 slots");
    erase.Start(nullptr);
    release.Start(nullptr, r);
    check(!release.CanStart(nullptr) && f.trace.empty(), "null paths");
}

void deletion() {
    Game f;
    auto& u = *f.grants.InitUnit(0, warrior, center);
    const auto id = u.id;
    Dispatch d(f, u);
    GameCore::Unit::Commands::Delete erase(f.state);
    const auto request = GameCore::Unit::Commands::Delete::MakeRequest(f.registry);
    cmd::Values out;
    auto can = [&] { return erase.CanStart(d.actor, request, true, &out); };
    check(f.state.IsFoundReligion(apostle) && !f.state.IsFoundReligion(warrior) &&
          !dc::IsLevied(u) && can(), "ordinary unit");
    u.type = apostle;
    check(!can(), "founder protected");
    u.type = -1;
    check(can(), "missing definition falls through");
    u.type = warrior;
    u.health.damage = -1;
    check(can(), "signed damage comparison");
    u.health.damage = 1;
    f.registry.Execute(d.actor, request);
    check(!can() && f.lifetime.EditUnit({PlayerTypes(0), id, ComponentID::UNIT}) == &u && f.trace.empty(), "reject injured unit");
    u.health.damage = 0;
    u.levied = true;
    check(dc::IsLevied(u) && !can() && out.strings.empty(), "levy protected");
    u.levied = false;
    u.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(3), GameCore::GreatPersonClassTypes(4), 0);
    f.state.log_great_person = [&](const Unit& person) {
        check(int(person.GetGreatPerson().GetIndividual()) == 3 && f.trace.empty(), "log before removal");
        f.trace += "log ";
    };
    Id garrison = 0, outer = 0;
    TurnDistrict district{3, garrison, outer};
    const auto* adjacent = f.map.GetAdjacentPlot(center, 0);
    auto& tile = f.cities.plots.at(adjacent->index);
    tile.owner = 1;
    tile.city = true;
    f.lifetime.districts.emplace(adjacent->index, UnitLifetime::District{{1, 3}, district});
    f.lifetime.best_defender = [](Id, PlotCoord) { return false; };
    f.lifetime.enemy_or_zoc = [](Id, PlotCoord) { return false; };
    f.lifetime.auto_siege = [](const Unit&) { return true; };
    f.lifetime.at_war = [](Id, Id) { return true; };
    f.lifetime.report_siege = [&](WorkerCityID, bool value) {
        check(bool(f.lifetime.EditUnit({PlayerTypes(0), id, ComponentID::UNIT})) == value, "siege pass around roster erasure");
        f.trace += value ? "before " : "after ";
    };
    check(d.cache.CanStartCommand(0, id, dc::delete_unit, {}, false, nullptr), "great person allowed");
    d.cache.RequestCommand(0, id, dc::delete_unit, {});
    d.cache.RequestCommand(0, id, dc::delete_unit, {});
    check(!f.lifetime.EditUnit({PlayerTypes(0), id, ComponentID::UNIT}) && f.grants.occupants.GetUnits(center).empty() &&
          f.grants.State(0).movement.formations.empty() && !district.besieged &&
          f.trace == "log before death sight after " && f.events.empty() && f.refreshed == 0,
          "immediate destruction and stale message rejection without base start");
    auto* other = f.grants.InitUnit(0, warrior, center);
    other->health.damage = 2;
    erase.Start(other);
    check(f.grants.State(0).units.empty(), "direct start does not revalidate");
    f.unchanged_rng();
}

void manual_return() {
    Game f;
    auto& u = f.borrow(center);
    Dispatch d(f, u);
    GameCore::Unit::Commands::Unlevy release(f.state);
    const auto request = GameCore::Unit::Commands::Unlevy::MakeRequest(f.registry);
    auto can = [&] { return release.CanStart(d.actor, request, false, nullptr); };
    check(f.state.IsPlayerAlive(1) && !f.state.IsPlayerAlive(-1) && can(), "live original owner");
    u.levied = false;
    check(!can(), "not levied");
    u.levied = true;
    u.operations.delayed_death = true;
    check(!can(), "dying");
    u.operations.delayed_death = false;
    f.moving(u).SetOriginalOwner(0);
    check(!can(), "already home");
    f.moving(u).SetOriginalOwner(1);
    f.processor.players[1].alive = false;
    check(!can(), "dead original owner");
    f.processor.players[1].alive = true;
    u.levy_start.reset();
    check(!can(), "missing start");
    u.levy_start = 10;
    u.levy_duration.reset();
    check(!can(), "missing duration");
    u.levy_duration = INT32_MAX;
    check(!can(), "signed wrapped expiry");
    u.levy_duration = 2;
    f.registry.Execute(d.actor, request);
    check(!can() && f.trace.empty() && !u.operations.IsDelayedDeath(), "exact expiry rejects command");
    u.levy_duration = 3;
    u.health.damage = 26;
    u.promotions.insert(1);
    f.grants.plot = [](const Unit& unit, const GameCore::Map::IInstance::Plot& plot) {
        return init::PlacementPlot{.impassable = unit.owner == 1 && plot.location == center, .revealed = true};
    };
    f.transfer.unit_signal = [&](Unit& dest) {
        check(!dest.levied && dest.processed_turn && dest.owner == 1, "replacement committed");
        f.trace += "signal ";
    };
    d.cache.RequestCommand(0, u.id, dc::unlevy, {});
    const auto& home = f.grants.State(1).units.begin()->second;
    check(u.operations.IsDelayedDeath() && home.health.damage == 26 && home.promotions.contains(1) &&
          home.operations.location.IsValid() && home.operations.location != center &&
          !home.levy_start && !home.levy_duration && !can() && f.trace.ends_with("signal event ") &&
          f.events.back() == ops::Event{cmd::command_started, dc::unlevy} &&
          f.reports.empty() && f.refreshed == 0, "alternate placement then command on source");
    f.unchanged_rng();

    Game failed;
    auto& old = failed.borrow(center);
    Dispatch binding(failed, old);
    failed.transfer.initialize = [](Id, PlotCoord, Hash, bool) -> Unit* { return nullptr; };
    GameCore::Unit::Commands::Unlevy(failed.state).Start(&binding.actor, request);
    check(old.operations.IsDelayedDeath() && failed.events.size() == 1 &&
          failed.events[0].type == cmd::command_started, "allocation failure still starts base");
}

void city_effect() {
    Game f;
    auto& city = f.city();
    city.districts.world = &f.cities;
    auto* first = f.grants.InitUnit(1, warrior, center);
    Test::UnitAmountFixture live{f.cities, *first};
    f.game.player_to_index[0] = f.game.player_to_id[0] = f.game.players[0].id = 0;
    live.effects.units()->dismissal = &f.state;
    Test::EffectCatalog catalog{f.game};
    Test::AddEffectDefinition(GameCore::Definitions::GetUnitDefinitions(), &GameCore::Definition::Unit::SetUnitType,
                              "UNIT_WARRIOR", warrior);
    auto subject = live.objects.MakeObject(&city, 0, 0);
    using Levy = GameEffects::Effects::CityLevyUnitsInTerritory;
    auto effect = Test::CreateAmount<Levy>(live, nullptr);
    check(!effect->SupportsRemove() && !effect->Remove(subject, 0), "one-shot defaults");
    live.definition->arguments = {{"UnitType", "UNIT_WARRIOR"}, {"Duration", "3.99609375"}};
    effect = GameEffects::Factories::EffectFactory<Levy>().Create(live.params);
    const auto adjacent = f.map.GetAdjacentPlot(center, 1)->location;
    const auto other = f.map.GetAdjacentPlot(center, 2)->location;
    const auto skipped = f.map.GetAdjacentPlot(center, 3)->location;
    auto* second = f.grants.InitUnit(1, warrior, adjacent);
    auto* wrong_city = f.grants.InitUnit(1, warrior, other);
    auto* wrong_type = f.grants.InitUnit(1, apostle, skipped);
    f.cities.plots.at(f.map.GetPlotIndex(center)).working = city.key;
    f.cities.plots.at(f.map.GetPlotIndex(adjacent)).working = {1, city.key.id};
    f.cities.plots.at(f.map.GetPlotIndex(other)).working = {0, city.key.id + 1};
    f.cities.plots.at(f.map.GetPlotIndex(skipped)).working = city.key;
    f.grants.plot = [&](const Unit& u, const GameCore::Map::IInstance::Plot& plot) {
        return init::PlacementPlot{.impassable = u.owner == 0 && plot.location == adjacent, .revealed = true};
    };
    std::vector<Unit*> made;
    f.state.report_unit = [&](UnitLifetime::Component key, Id value) {
        auto* next = f.lifetime.EditUnit(key);
        check(next && next->levy_start == 12 && next->levy_duration == 3 && !value &&
              made.size() == f.reports.size(), "both properties before paired reports");
        made.push_back(next);
    };
    check(effect && effect->Apply(subject, 0) && made.size() == 2 && made[0]->levied &&
          made[0]->operations.location == center && made[1]->operations.IsDelayedDeath() &&
          first->operations.IsDelayedDeath() && second->operations.IsDelayedDeath() &&
          !wrong_city->operations.IsDelayedDeath() && !wrong_type->operations.IsDelayedDeath() &&
          f.reports == std::vector<Id>{0, 0}, "ID-only working city comparison and strict placement");
    GameCore::Unit::Commands::Unlevy release(f.state);
    check(release.CanStart(made[0]) && !release.CanStart(made[1]), "manual window");
    f.processor.turn = 15;
    check(!release.CanStart(made[0]), "automatic return boundary");
    f.state.ManageIndividualLevies(0);
    check(made[0]->operations.IsDelayedDeath() && f.reports.size() == 3 &&
          f.grants.occupants.GetUnits(center).front().GetOwner() == GameCore::PlayerTypes(1), "individual return");
    f.unchanged_rng();
}

void individual_expiry() {
    Game f;
    auto& first = f.borrow(center);
    auto& gone = f.borrow({1, 4});
    const auto stale = gone.id;
    auto& dead_owner = f.borrow({2, 4}, barbarians);
    auto& same_owner = f.borrow({3, 4}, 0);
    auto& untimed = f.borrow({4, 4});
    untimed.levy_duration.reset();
    f.state.ManageIndividualLevies(0);
    check(f.trace.empty() && f.reports == std::vector<Id>{0}, "report even when none due");
    f.processor.turn = 13;
    f.transfer.unit_signal = [&](Unit&) {
        f.lifetime.Kill(&gone, false, -1);
        untimed.levy_duration = 3;
    };
    f.state.ManageIndividualLevies(0);
    check(first.operations.IsDelayedDeath() && !f.lifetime.EditUnit({PlayerTypes(0), stale, ComponentID::UNIT}) &&
          dead_owner.operations.IsDelayedDeath() && f.grants.State(1).units.size() == 1 &&
          !same_owner.operations.IsDelayedDeath() && !untimed.operations.IsDelayedDeath() &&
          f.reports == std::vector<Id>{0, 0}, "snapshot, stale key, kill and same-owner filters");
    f.unchanged_rng();
}

void costs() {
    Game f;
    auto& buyer = f.state.players[0];
    auto& lender = f.state.players[1];
    check(!buyer.HasSuzerain() && lender.HasSuzerain() && lender.GetSuzerain() == 0 &&
          !lender.HasLevyActive() && lender.GetLevyTurnCounter() == -1, "initial lender state");
    check(!f.state.CanLevyMilitary(0, 1) && !f.grants.players.contains(1), "empty army query is read only");
    auto* other = f.grants.InitUnit(1, apostle, center);
    check(!dc::CanBeLevied(f.grants, *other, 1), "civilian");
    f.grants.types[apostle].formation_class = 0xf1c32241;
    check(dc::CanBeLevied(f.grants, *other, 1), "formation class one");
    auto* soldier = f.grants.InitUnit(1, warrior, {1, 4});
    check(dc::CanBeLevied(f.grants, *soldier, 1) && !dc::CanBeLevied(f.grants, *soldier, 0) &&
          f.state.GetLevyMilitaryCost(0, 1) == 60, "combat, original owner and buyer costs");
    f.lifetime.Kill(other, true, -1);
    check(!dc::CanBeLevied(f.grants, *other, 1) && f.state.GetLevyMilitaryCost(0, 1) == 40,
          "exclude dying units");
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    auto& grants = f.grants.State(0);
    auto& treasury = grants.treasury;
    PlayerUpkeep upkeep{f.techs, grants.techs, treasury, f.culture, grants.culture, influence, resources};
    upkeep.levies = &f.state;
    auto& owner = f.game.players[0];
    f.game.turn_state(0).valid = true;
    owner.id = 0;
    owner.upkeep = &upkeep;
    auto& discounts = *owner.EditInfluence();
    discounts.AddLevyDiscountPercent(10);
    discounts.AddLevyDiscountPercent(25);
    discounts.AddLevyDiscountPercent(10);
    discounts.RemoveLevyDiscountPercent(30);
    discounts.RemoveLevyDiscountPercent(10);
    check(buyer.discounts == std::vector<Id>{25, 10} &&
          buyer.GetLevyDiscountPercent(25 * 256) == 4312 && f.state.GetLevyMilitaryCost(0, 1) == 26,
          "remove first, truncate each Q8 discount before multiplying");
    treasury.SetGoldBalance(26 * 256);
    check(!f.state.CanLevyMilitary(0, 1), "equal balance rejected");
    check(!GameCore::AI::ValueManager::LevyValue(owner, GameCore::PlayerTypes{1}, {}, 0, 3).raw,
          "equal treasury stops levy valuation before the capital lookup");
    owner.upkeep = nullptr;
    f.game.GetSignals().player_levy_military.Subscribe([](Id, Id) {
        check(false, "rejected levy signaled");
    });
    f.state.LevyMilitary(0, 1);
    check(treasury.GetGoldBalance() == 26 * 256 && f.reports.empty() && !lender.HasLevyActive(),
          "rejection no effects");
    treasury.ChangeGoldBalance(1);
    check(f.state.CanLevyMilitary(0, 1), "one fractional gold step above cost");
    lender.suzerain = -1;
    check(!f.state.CanLevyMilitary(0, 1), "requires suzerain");
    lender.suzerain = 0;
    lender.counter = 0;
    check(!f.state.CanLevyMilitary(0, 1), "already active");
    lender.counter = -1;
    lender.level->can_receive = false;
    check(!f.state.CanLevyMilitary(0, 1), "cannot receive");
    lender.level->can_receive = true;
    f.lifetime.at_war = [](Id, Id) { return true; };
    check(!f.state.CanLevyMilitary(0, 1), "at war");
    f.unchanged_rng();
}

void military() {
    Game f;
    auto& lender = f.state.players[1];
    auto& treasury = f.grants.State(0).treasury;
    treasury.SetGoldBalance(120 * 256 + 5);
    auto* first = f.grants.InitUnit(1, warrior, center);
    auto* second = f.grants.InitUnit(1, warrior, {1, 4});
    auto* civilian = f.grants.InitUnit(1, apostle, {2, 4});
    bool dispatched = false;
    f.game.GetSignals().player_levy_military.Subscribe([&](Id owner, Id target) {
        dispatched = owner == 0 && target == 1 && f.stats.GetGoldSpentLevying() == 80;
    });
    f.state.levied = [&](Id owner, Id target) {
        check(dispatched, "game levy signal after stats");
        check(owner == 0 && target == 1 && f.stats.GetGoldSpentLevying() == 80 &&
              f.reports == std::vector<Id>{1}, "counter and stats before signal");
        f.trace += "levied ";
    };
    f.transfer.levy_changed = [&](Unit&) {
        check(treasury.GetGoldBalance() == 40 * 256 + 5, "debit precedes transfers");
    };
    GameCore::Player::Operations::Manager registry;
    registry.Initialize();
    po::Manager operations{registry, f, 0, true, true, true, false};
    operations.calls.valid_player = [](Id id) { return id == 1; };
    f.state.Bind(operations);
    GameCore::Player::Operations::Request request;
    check(operations.MakeRequest(po::Operation::levy_military, {{po::Key::player_one, 1u}}, request),
          "levy request");
    operations.Process(request);
    auto& roster = f.grants.State(0).units;
    check(roster.size() == 2 && first->operations.IsDelayedDeath() && second->operations.IsDelayedDeath() &&
          !civilian->operations.IsDelayedDeath() && lender.counter == 0 && f.trace.ends_with("levied "),
          "army transferred with independent source deaths");
    for (auto [id, unit] : roster) {
        check(unit.levied && f.moving(unit).GetOriginalOwner() == 1 &&
              !GameCore::Unit::Commands::Unlevy(f.state).CanStart(&unit), "no individual return of military levy");
    }
    check(operations.MakeRequest(po::Operation::return_levied_military,
                                 {{po::Key::player_one, 1u}}, request), "return request");
    operations.Process(request);
    check(lender.counter == -1 && f.reports == std::vector<Id>{1, 1} &&
          f.grants.State(1).units.size() == 5 && roster.begin()->second.operations.IsDelayedDeath() &&
          f.stats.GetGoldSpentLevying() == 80, "return without refund");
    f.unchanged_rng();
}

void recruitLevy() {
    namespace bt = GameCore::AI::BehaviorTree;
    Game f;
    auto& grants = f.grants.State(0);
    grants.treasury.SetGoldBalance(100 * 256);
    auto* soldier = f.grants.InitUnit(1, warrior, center);
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, grants.techs, grants.treasury, f.culture, grants.culture, influence, resources};
    upkeep.levies = &f.state;
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.upkeep = &upkeep;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    GameCore::Player::Operations::Manager registry;
    registry.Initialize();
    po::Manager orders{registry, f, 0, false, true, false, false};
    orders.calls.valid_player = [](Id id) { return id == 1; };
    f.state.Bind(orders);
    Simulation::Messages::Manager messages;
    messages.Initialize();
    messages.BindPlayerOperations([&](Id) { return &orders; });
    f.game.messages = &messages;
    GameCore::AI::Control::Manager control;
    control.initialized = true;
    player.ai_control = &control;
    bt::Manager trees;
    player.behavior_trees = &trees;
    trees.Initialize(&player);
    GameCore::AI::Military military;
    player.military_ai = &military;
    auto& op = military.install(0x10001, player);
    op.editTeams().emplace_back();
    auto& tree = trees.install(0x10002, "Simple City Defense", 1, GameCore::AI::Control::ControlPriority{1});
    tree.editOperationId() = op.GetControlId();
    auto& node = tree.editDefinitions().front();
    node = {bt::NODE_SHAPE::NS_DECISION, bt::NODE_TYPE::NT_RECRUIT_UNITS, {bt::RecruitUnitsData{}}, 1};
    auto* flags = trees.EditBlackboard().GetList<bool>(bt::DataTypes::BOOL_DATA);
    auto& data = node.Data.get<bt::RecruitUnitsData>();
    data.AllowLevying.Initialize(flags, int(bt::DataTypes::BOOL_DATA), flags->emplace(true));
    using Q8 = FixedPointT<8>;
    // Supply off-turn military scores independently of the treasury and unit roster.
    const_cast<std::vector<Q8>&>(military.GetLevyValues()) = {Q8{0}, Q8{4}};
    const_cast<std::vector<Q8>&>(military.GetLevyCosts()) = {Q8{0}, Q8{6}};
    auto execute = [&] { bt::RecruitUnitsNode::Execute(node.Data, tree, trees, player); };
    tree.SetPresentValue(Q8{2});
    execute();
    check(grants.units.empty(), "equal levy score does not qualify");
    tree.SetPresentValue(Q8::FromRaw(513));
    execute();
    check(grants.units.empty() && !soldier->operations.IsDelayedDeath(), "inactive turn blocks levy request");
    orders.turn_active = true;
    execute();
    check(grants.units.size() == 1 && grants.units.begin()->second.GetAiController() == tree.GetControlId() &&
          soldier->operations.IsDelayedDeath() && grants.treasury.GetGoldBalance() == 60 * 256 &&
          f.stats.GetGoldSpentLevying() == 40, "recruitment assigns the newly transferred levy");
    execute();
    check(grants.units.size() == 1 && grants.treasury.GetGoldBalance() == 60 * 256, "cannot repeat an active levy");
    f.unchanged_rng();
}

void counters() {
    Game f;
    auto& player = f.state.players[1];
    auto& borrowed = f.borrow(center);
    borrowed.levy_start.reset();
    f.grants.economic = Economic{67};
    check(f.state.GetLevyTurnLimit() == 2, "turn limit uses game speed");
    player.counter = 0;
    f.state.IncrementLevyTurnCounter(1);
    check(player.counter == 1 && f.reports.size() == 1, "ordinary increment");
    player.suzerain = -1;
    f.state.IncrementLevyTurnCounter(1);
    check(player.counter == 2 && f.reports.size() == 1, "expired without suzerain suppresses report");
    player.suzerain = 0;
    f.state.IncrementLevyTurnCounter(1);
    check(!player.HasLevyActive() && f.reports == std::vector<Id>{1, 1, 1} &&
          borrowed.operations.IsDelayedDeath(), "expiry reports reset and increment");
    player.counter = 7;
    player.level.reset();
    f.state.IncrementLevyTurnCounter(1);
    f.state.ResetLevyTurnCounter(1);
    check(player.counter == 7 && f.reports.size() == 3, "living non-receiver ignored");
    auto& orphan = f.borrow({2, 4});
    f.processor.players[1].alive = false;
    f.state.ReturnLeviedMilitary(0, 1);
    check(orphan.operations.IsDelayedDeath() && player.counter == -1 &&
          f.grants.State(1).units.size() == 1 && f.reports.size() == 4, "dead lender kills and resets");
    f.state.ResetLevyTurnCounter(1);
    check(f.reports.size() == 5, "dead lender reset reports even if unchanged");
    f.unchanged_rng();
}

struct Activation : ActivationEffects {
    void Run(ActivationStep) override {}
    void CalculateScore(bool) override {}
    void ActivateAIControl(bool) override {}
    std::span<const Id> CityOrder() const override { return {}; }
    ActivationCity* FindCity(Id) override { return nullptr; }
    void ActivateCity(Id) override {}
    void TransferCityByCulturalIdentity(Id, std::int32_t) override {}
    std::span<const Id> UnitOrder() const override { return {}; }
    void TurnStartCheck(Id) override {}
    void CheckPromoteNotification(Id) override {}
    bool& ProcessedTurn(Id) override { throw std::logic_error("no scheduled units"); }
    void ReportAttacksRemaining(Id, std::int32_t) override {}
    void ReportProcessedTurn(Id) override {}
    std::span<const Id> FormationOrder() const override { return {}; }
    void Send(Simulation::Movement::Event) override {}
};

void activation() {
    Game f;
    auto& due = f.borrow(center);
    f.processor.turn = 13;
    GameCore::Player::Influence points;
    points.base_points_per_turn_q8 = 256;
    GameCore::Player::Resources resources{Economic{100}, {}};
    auto& player = f.grants.State(0);
    PlayerUpkeep upkeep{f.techs, player.techs, player.treasury, f.culture, player.culture, points, resources};
    upkeep.influence_context.owner = {0, true, Influence::CivilizationLevel{true, false}};
    upkeep.influence_context.cities = 1;
    upkeep.levies = &f.state;
    upkeep.observe_influence = [&](const auto&, Influence::Signal step) {
        if (step == Influence::Signal::SendTokenNotification) {
            check(!due.operations.IsDelayedDeath(), "notification before individual expiry");
            f.trace += "notify ";
        }
    };
    Activation host;
    GameCore::Player::TurnManager manager{player.movement, host, &upkeep};
    manager.DoTurnActivate(true);
    manager.DoTurnActivate(false);
    check(points.points_earned_q8 == 256 && f.trace.starts_with("notify death ") &&
          due.operations.IsDelayedDeath() && f.reports == std::vector<Id>{0},
          "first activation only, accrual then expiry");
    f.state.players[1].counter = 0;
    upkeep.influence_context.owner = {1, true, Influence::CivilizationLevel{false, true}};
    f.state.DoTurn(points, upkeep.influence_context);
    check(f.state.players[1].counter == 1 && points.points_earned_q8 == 256 &&
          f.reports == std::vector<Id>{0, 1}, "non-giver runs only active counter");
    f.unchanged_rng();
}

void sight() {
    Game f;
    auto& city = f.city();
    city.identity.capital = city.original_capital = true;
    city.identity.original_owner = 1;
    f.game.allocation = f.game.lists.alive = f.game.lists.ever_alive = {0, 1};
    GameCore::Map::Player::Visibility::Manager visibility{f.game};
    f.game.visibility = &visibility;
    visibility.Initialize(12, 9, true, false);
    visibility.ChangeRadiusVisibilityCount(1, 1, 3, 2);
    visibility.ChangeVisibilityCount(1, f.map.GetPlotIndex(center), 1);
    auto& city_state = f.state.players[0];
    city_state.suzerain = 1;
    city_state.capital_sight = 2;
    GameCore::Player::Influence points;
    Influence::Context context;
    context.owner.id = 0;
    f.state.DoTurn(points, context);
    check(city_state.capital_sight == 2 && !visibility.GetVisibility(0).HasOutgoingVisibilityTo(1),
          "foreign original capital ignored");
    city.identity.original_owner = 0;
    f.state.DoTurn(points, context);
    check(!city_state.capital_sight && visibility.GetVisibility(0).HasOutgoingVisibilityTo(1) &&
          visibility.GetVisibility(1).GetVisibilityCount(1) == 0 &&
          visibility.GetVisibility(1).GetVisibilityCount(f.map.GetPlotIndex(center)) == 1,
          "XP2 removes radius at plot one before sharing outgoing visibility");
    f.unchanged_rng();
}
} // namespace

int main() {
    registration();
    deletion();
    manual_return();
    city_effect();
    individual_expiry();
    costs();
    military();
    recruitLevy();
    counters();
    activation();
    sight();
}

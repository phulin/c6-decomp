#include "Simulation/Religion/Faith.hpp"
#include "UnitAmountEffectFixture.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Unit/GreatPerson/Activation.hpp"
#include "GameEffects/Effects/UnitActions.hpp"
#include "GameCore/Unit/GreatPerson.hpp"

#include "GameCore/Game/Eras.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::GreatPeople;
namespace init = Initialization;
namespace rel = Simulation::Religion;
namespace ops = SkipTurn;
namespace cmd = UnitCommands;

constexpr PlotCoord here{3, 3}, east{4, 3};
constexpr Hash city_id = 17;
constexpr bool founders[]{true};
constexpr rel::Site holy[]{{true, true}};

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : init::Effects, rel::Effects, rel::FoundingEffects, Simulation::Movement::Reporter, ops::Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map_random;
    Simulation::Map::LiveCityMap map;
    init::Initializer setup{config, processor, gameplay, map_random, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture civics;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants units{setup, techs, civics, policies, faith, *this, *this};
    GameCore::Game::Religion religion{map, *this};
    GameCore::City::Placement world{units, religion};
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras eras{setup, people, techs, civics, scores};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GreatGrants grants{units, eras, defs};
    Relics::Rules rules;
    Relics::Culture culture{gameplay, rules, 31};
    GreatActivation state{people, world, culture};
    ReligiousUnits::FoundingRules founding{world, *this, founders};
    GameCore::Unit::Operations::FoundReligion prophet{founding};
    ops::Context context{0, 0, 0, -1, 31, 17, 8, true, true, true, false, false, true, true, 1, 1};
    GameCore::XP2::Unit::Commands::Manager registry;
    GameCore::Unit::Commands::Request request;
    Unit* unit = nullptr;
    const Int center = map.GetPlotIndex(here), neighbor = map.GetPlotIndex(east);
    std::string trace;
    std::vector<ops::Event> events;

    explicit Fixture(int height = 10) : map(12, height, true, false) {
        people.classes = {{.unit = 0, .district = 0}};
        people.individuals = {{0, 0, 2}};
        gameplay.Initialize(123);
        config.slots[0].level = init::major;
        setup.players[0].location = here;
        units.types = {{.hash = 21, .base_moves = 3, .action_charges = 7}, {.hash = 22, .base_moves = 2}};
        units.plot = [](const Unit&, const GameCore::Map::IInstance::Plot&) { return init::PlacementPlot{.city_domain_valid = true}; };
        defs.districts = {{111}};
        people.grants = &grants;
        people.turn = 31;
        people.gameplay = &gameplay;
        grants.created = [&](Unit& u) { unit = &u; };
        Entry entry{0, none, 0, 0, 12};
        NewPersonInitializationParameters params;
        params.outside_timeline = true;
        check(people.GrantPerson(entry, 0, params) && unit && unit->operations.location == here, "grant");
        context.unit_id = unit->id;
        context.map = &map;
        world.plots.resize(map.GetPlotCount());
        auto& city = *world.players[0].CreateAt(city_id, player().religion, {.world = &world});
        city.identity.location = city.view.location = here;
        city.faith.Initialize(city.view);
        city.buildings.entries.resize(2);
        world.plots[center].owner = 0;
        world.plots[center].purchased = city.key;
        world.workers = [](auto&) { return WorkerInputs{.food_surplus_q8 = [] { return 0; }}; };
        world.dispatch = [&](FoundCity::Step step, auto*, auto*, Int) {
            if (step == FoundCity::Step::delayed_death) trace += 'd';
            if (step == FoundCity::Step::annexed) trace += 't';
        };
        state.actions.resize(1);
        state.types.resize(2);
        state.founding = &prophet;
        state.holy_site = 3;
        state.at_war = [](Int a, Int b) { return a == 0 && b == 2; };
        const auto missing = GameCore::Unit::Commands::ActivateGreatPerson::MakeRequest(registry);
        check(missing.runtime_id == -1 && !missing.parameters && !missing.flags && !missing.from_user,
              "unregistered activation preserves default request");
        registry.worlds.great_people = &state;
        registry.Initialize();
        check(dynamic_cast<GameCore::Unit::Commands::ActivateGreatPerson*>(registry.GetHandlerFromHash(activate_great_person)),
              "registered great person command");
        auto original = registry.GetHandlerIDFromHash(activate_great_person);
        GameCore::Unit::Commands::ActivateGreatPerson::Register(registry, state);
        check(original >= 0 && registry.MakeRequest(activate_great_person, {}, request) &&
              request.runtime_id == original && !request.parameters, "in-place command registration");
        request = GameCore::Unit::Commands::ActivateGreatPerson::MakeRequest(registry);
        check(request.runtime_id == original && !request.parameters && !request.flags && !request.from_user,
              "activation resolves the current handler ID without a payload");
        trace.clear();
    }
    init::GrantPlayer& player() { return units.players.at(0); }
    Simulation::Movement::Unit& moving() { return player().movement.units.at(unit->id); }
    GameCore::Unit::Operations::Manager manager() { return {moving(), unit->operations, nullptr, context, *this}; }
    Action& rule() { return state.actions[0]; }
    GameCore::City::Instance& city() { return world.players.at(0).cities.at(city_id); }
    bool valid() {
        ActivationResults r;
        return state.CanActivate(0, 0, false, here, r);
    }
    Unit& occupant(Int owner, PlotCoord where) {
        auto& p = units.State(owner);
        const Hash id = Hash(100 + owner);
        auto& u = p.units.emplace(id, Unit{owner, 1, id}).first->second;
        p.movement.units[id].domain = 2;
        units.occupants.AddUnit({GameCore::PlayerTypes(owner), id, GameCore::Player::ComponentID::UNIT}, where, 0, map);
        return u;
    }

    void Run(init::Step, Int, Int) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Int EngineLocalPlayer() const override { return 0; }
    Int HistoricalAgenda(Int) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Int) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override { throw std::runtime_error("setup"); }
    bool CanTrain(Hash, Int) override { return false; }
    bool CanConstruct(Hash, Int) override { return false; }
    Int PurchaseCost(Hash, rel::FaithItem, Int, Int) override { return 0; }
    void NotifyPurchase(Int, rel::FaithItem, Int) override {}
    void Notify(Int, rel::FaithNotice) override {}
    void PurchaseSignal(Int, Int, Int) override {}
    void BalanceSignal(Int, Int) override {}
    void Report(Int, rel::FaithReport) override {}
    void GiveFreeTokenToPlayer(Int, Int) override {}
    void CityChangedReligion(GameCore::City::Religion&, Int, Int) override {}
    void ReportReligion(const GameCore::City::Religion&, Int) override {}
    void PlayerSignal(Int, Int, Int) override {}
    void SetHasCityConvertedBy(Int, Int, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Int, Int) const override { return false; }
    Int TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Int, bool) const override { return 0; }
    void Send(Simulation::Movement::Event event) override {
        if (event.type == Simulation::Movement::EventType::unit_exhausted) trace += 'm';
    }
    std::optional<bool> CanStartOperation(Int, Int, Int) override { return true; }
    void Send(Int owner, Hash id, ops::Event event) override {
        check(owner == 0 && id == unit->id, "actor");
        events.push_back(event);
        trace += 'e';
    }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Int) override {}
    void BeliefAdded(Int, Int, Int) override {}
    void CityPantheonChanged(GameCore::City::Religion&, Int, Int) override {}
    void ReportPantheon(Int, Int) override {}
    void PantheonFounded(Int, Int) override {}
    void ReportHolyCity(const GameCore::City::Religion&) override {}
    void ReportFounding(Int, Int) override {}
    void ReligionFounded(Int, Int) override {}
    void ReportBelief(Int, Int) override {}
    void FoundedReligionAIEvent(Int) override {}
    void BeliefEarned(Int) override {}
    void ReportBeliefsEarned(Int) override {}
    void ReportOperation(Int, Hash) override {}
    void FounderActivated(Unit&, Int) override {}
    void FounderChosen(Int) override {}
};

void command() {
    Fixture f;
    auto& game = f.state;
    auto& u = *f.unit;
    auto& gold = f.player().treasury;
    auto op = f.manager();
    cmd::Actor actor{op, u};
    GameCore::Unit::Commands::ActivateGreatPerson handler(game);
    auto created = GameCore::Unit::Commands::ActivateGreatPerson::Create(game);
    check(handler.GetHash() == activate_great_person && &created->game == &game &&
          dynamic_cast<GameCore::Unit::Commands::ActivateGreatPerson*>(f.registry.GetHandler(f.request.runtime_id)), "handler");
    check(int(u.GetGreatPerson().GetClass()) == 0 && int(u.GetGreatPerson().GetIndividual()) == 0 &&
          game.GetClassDefinition(u) == &f.people.classes[0] &&
          game.GetIndividualDefinition(u) == &f.people.individuals[0], "live component");
    Unit empty{0, 0, 777};
    ActivationResults r;
    check(!game.GetClassDefinition(empty) && !game.GetIndividualDefinition(empty) &&
          !game.CanActivate(empty, here, r) && r.hidden, "empty component");
    f.rule().gold = 10;
    gold.SetGoldBalance(2559);
    r = {};
    check(!game.CanActivate(u, here, r) && r.gold_shortfall == 1 && !r.hidden, "fractional shortfall");
    check(handler.CanStart(actor, f.request, true, nullptr) && !handler.CanStart(actor, f.request, false, nullptr),
          "preview accepts unmet visible requirement");
    const auto calls = f.gameplay.calls;
    const auto moves = f.moving().remaining_q8;
    f.registry.Execute(actor, f.request);
    check(f.trace.empty() && gold.GetGoldBalance() == 2559 && u.GetGreatPerson().GetActionCharges() == 2 &&
          f.moving().remaining_q8 == moves && f.gameplay.calls == calls, "rejected execution");
    f.world.plots[f.center].impassable = true;
    check(!handler.CanStart(actor, f.request, true, nullptr), "impassable hidden");
    f.world.plots[f.center].impassable = false;
    f.context.has_plot = false;
    check(!handler.CanStart(actor, f.request, true, nullptr), "missing plot");
    f.context.has_plot = true;
    f.context.friendly_count = 2;
    check(!handler.CanStart(actor, f.request, true, nullptr), "overstacked");
    f.context.friendly_count = 1;
    auto formation = f.moving().formation;
    f.moving().formation.reset();
    check(!handler.CanStart(actor, f.request, true, nullptr), "formation required");
    f.moving().formation = formation;
    u.EditGreatPerson().ChangeActionCharges(-u.GetGreatPerson().GetActionCharges());
    check(!handler.CanStart(actor, f.request, true, nullptr), "no works or charges");
    u.EditGreatPerson().ChangeActionCharges(2 - u.GetGreatPerson().GetActionCharges());
    gold.SetGoldBalance(5120);
    gold.gold_signal = [&](Int, Int) { f.trace += 'g'; };
    f.units.report_great_person = [&](const Unit&) { f.trace += 'c'; };
    game.activated = [&](Unit& person, Int individual) {
        check(&u == &person && individual == 0 && gold.GetGoldBalance() == u.GetGreatPerson().GetActionCharges() * 2560
              && !u.operations.IsDelayedDeath(), "paid and decremented before signal");
        f.trace += 'a';
    };
    game.observer_can_see = [](Int owner) { return owner == 0; };
    game.visible_to_local = [](PlotCoord p) { return p == here; };
    check(handler.CanStart(actor, f.request, false, nullptr), "eligible");
    handler.Start(actor, f.request);
    check(f.trace == "egcaeeme" && !f.moving().CanMove() && !u.operations.IsDelayedDeath()
          && u.GetActionCharges() == 7 && u.GetGreatPerson().GetActionCharges() == 1, "first charge order");
    check(f.events == std::vector<ops::Event>{{ops::EventType(0x0379681d), 0, 0, 0},
          {ops::EventType(0xb6b48d9c), 0, here.x, here.y}, {ops::EventType(0x981a9186), 0x124a351f},
          {cmd::command_started, activate_great_person}}, "event payloads");
    check(!f.registry.CanStart(actor, f.request, true), "out of moves");
    f.player().movement.RestoreUnitMovement(u.id, f);
    f.trace.clear();
    f.registry.Execute(actor, f.request);
    check(f.trace == "egcaeeede" && u.GetGreatPerson().GetActionCharges() == 0 && !gold.GetGoldBalance() &&
          u.operations.IsDelayedDeath() && u.health.delayed_death && !u.operations.location.IsValid() &&
          !f.units.occupants.GetUnitCount(here) && f.player().FindByID(u.id) == &u, "last charge order");
    f.registry.Execute(actor, f.request);
    check(f.trace == "egcaeeede" && f.gameplay.calls == calls, "repeat rejected without RNG");
}

void sites() {
    Fixture f;
    auto& game = f.state;
    auto& rule = f.rule();
    auto& tile = f.world.plots[f.center];
    auto& east_tile = f.world.plots[f.neighbor];
    ActivationResults r;
    check(game.CanActivate(none, 0, false, init::invalid, r) && !r.allowed && !r.hidden,
          "invalid coordinate bypasses requirements");
    check(!game.CanActivate(0, 0, false, {100, 90}, r) && r.hidden, "off map hidden");
    r = {};
    check(!game.CanActivate(none, 0, false, here, r) && !r.hidden, "missing individual");
    rule.unowned = rule.enemy = rule.non_hostile = rule.city_state = rule.suzerain = rule.adjacent_owned = true;
    check(!game.CanActivate(0, 0, false, here, r) && r.unowned && r.enemy && r.non_hostile &&
          r.city_state && r.suzerain && r.adjacent_owned, "collect all failures including own territory");
    f.config.slots[1].level = rel::minor_level;
    f.processor.players[1].valid = true;
    game.suzerain = [](Int minor) { return minor == 1 ? 0 : none; };
    tile.owner = 1;
    rule.unowned = rule.enemy = false;
    east_tile.owner = 0;
    bool found = false;
    game.InspectOwner(nullptr, 0, found);
    check(!found, "null plot");
    game.InspectOwner(f.map.GetPlot(east), 0, found);
    check(found && f.valid(), "peaceful minor territory and adjacent owner");
    tile.owner = 2;
    rule = {.enemy = true};
    check(f.valid(), "at war");
    tile.owner = none;
    rule = {.unowned = true};
    check(f.valid(), "unowned tile");
    rule = {.owned = true};
    check(!f.valid(), "owner mismatch");

    tile.owner = 0;
    rule = {.incomplete_wonder = true, .district = 0};
    const ZoningDefinition defs[2]{};
    const Int replacements[]{1, 1};
    GameCore::Player::Districts districts{defs, {}};
    districts.build_districts = replacements;
    game.districts[0] = &districts;
    game.wonder_district = 0;
    auto& site = game.sites[f.center];
    PlotYield::DistrictState data{1, true};
    DistrictWork district{data, f.center};
    site.district = &district;
    site.wonder = 4;
    f.city().queue.entries = {{{ProductionKind::building, 4}}};
    check(f.valid(), "replacement and active wonder");
    site.wonder_complete = data.pillaged = true;
    r = {};
    check(!game.CanActivate(0, 0, false, here, r) && r.incomplete_wonder && r.district == 1,
          "finished wonder and pillaged replacement");
    rule.incomplete_wonder = data.pillaged = false;
    data.type = 0;
    check(f.valid(), "base district accepted with replacement");
    data.complete = false;
    check(!f.valid(), "incomplete district");
    rule = {.space_project = true, .missing_building = 1};
    f.city().buildings.SetBuildingLocation(1, f.center);
    r = {};
    check(!game.CanActivate(0, 0, false, here, r) && r.space_project && r.building == 1, "city queue gates");
    f.city().queue.entries = {{{ProductionKind::project, 2}}};
    game.space_projects = {2};
    f.city().buildings.SetBuildingLocation(1, none);
    check(f.valid(), "space race front");
    rule = {.visible_luxury = true, .adjacent_mountain = true, .natural_wonder = true, .feature = 7};
    game.visible_luxury = [&](Int player, Int plot) { return player == 0 && plot == f.center; };
    f.units.types[0].domain = 0;
    r = {};
    check(!game.CanActivate(0, 0, false, here, r) && r.mountain && r.natural_wonder &&
          r.feature == 7 && r.visible_luxury, "sea domain needs water");
    tile.water = true;
    game.sites[f.neighbor].mountain = site.natural_wonder = true;
    east_tile.feature = 7;
    check(f.valid(), "mixed near and on features");
    tile.owner = 1;
    check(!f.valid(), "foreign district blocks luxury");
}

void nearby() {
    Fixture f;
    auto& game = f.state;
    auto& rule = f.rule();
    auto& ally = f.occupant(0, here);
    auto& move = f.player().movement.units.at(ally.id);
    move.ranged_combat = 12;
    ally.military_formation = 1;
    rule.military_domain = 2;
    rule.military_formation = 1;
    rule.gain_experience = true;
    game.can_earn_experience = [](const Unit&) { return false; };
    ActivationResults r;
    check(!game.CanActivate(*f.unit, here, r) && r.experience && !r.military,
          "experience failure separate from missing unit");
    game.can_earn_experience = [](const Unit&) { return true; };
    check(f.valid(), "military and formation match");
    game.types[1].can_form = false;
    check(!f.valid(), "XP2 ban");
    game.types[1].can_form = game.types[1].max_melee_trained = true;
    check(!f.valid(), "max melee trained exclusion");
    move.domain = 0;
    r = {};
    check(!game.CanActivate(*f.unit, here, r) && r.military && r.domain == 2 && r.formation == 1
          && r.experience, "separate failures");
    rule = {.no_military = true};
    check(f.valid(), "other domain ignored");
    move.domain = 2;
    check(!f.valid(), "same domain combat unit");

    const auto* center = f.map.GetPlot(here);
    const auto* other = f.map.GetPlot(east);
    bool found = false;
    game.InspectLandUnit(*center, 0, found);
    check(found, "land visitor");
    found = false;
    game.types[1].tags = {8};
    game.InspectTagA(*center, 0, 9, found);
    check(!found, "tag A miss");
    game.InspectTagB(*center, 0, 8, found);
    check(found, "tag B hit");
    rule = {.tag_a = 9, .tag_b = 8, .land_range = 0, .enemy_range = -1};
    check(f.valid(), "one tag sufficient, radius zero includes self, negative skipped");
    rule.tag_b = 10;
    check(!f.valid(), "neither tag");
    f.occupant(2, east);
    f.config.slots[2].level = init::barbarian;
    f.processor.players[2].valid = true;
    found = false;
    game.InspectEnemy(*other, 0, found);
    check(found, "enemy visitor accepts civilian");
    rule = {.adjacent_barbarian = true, .enemy_range = 1};
    check(f.valid(), "adjacent barbarian");
    rule.enemy_range = 0;
    check(!f.valid(), "enemy out of range");
}

void plots() {
    Fixture f;
    auto& game = f.state;
    f.setup.allocation = f.setup.lists.ever_alive = {0};
    GameCore::Map::Player::Visibility::Manager sight(f.setup);
    sight.Initialize(12, 10, true, false);
    f.setup.visibility = &sight;
    auto& view = sight.EditVisibility(0);
    std::vector<Hash> out{123};
    ActivationResults r;
    game.InspectActivationPlot(f.map.GetPlot(here), 0, 0, false, r, out);
    check(out.size() == 1, "unrevealed");
    view.SetGroupRevealed(Visibility::combined, f.neighbor, true);
    view.SetGroupRevealed(Visibility::combined, f.center, true);
    game.InspectActivationPlot(f.map.GetPlot(here), 0, 0, false, r, out);
    check(out == std::vector<Hash>{123, Hash(f.center)}, "visitor appends");
    game.GetActivationPlots(0, 0, out);
    check(out == std::vector<Hash>{Hash(f.center), Hash(f.neighbor)}, "clear and visit in plot order");
    f.people.classes[0].max_player_instances = 1;
    game.GetActivationPlots(0, 0, out);
    check(out.empty(), "positive player cap selects founding checks for static query");
    f.state.types[0].found_religion = true;
    f.unit->EditGreatPerson().ChangeActionCharges(-f.unit->GetGreatPerson().GetActionCharges());
    r = {};
    check(!game.CanActivate(*f.unit, here, r) && r.no_pantheon && r.district == 3 && !r.hidden,
          "founder without pantheon or site");
    f.faith.players[0].pantheon = 0;
    f.city().view.buildings = holy;
    f.city().buildings.SetBuildingLocation(0, f.center);
    game.GetActivationPlots(0, 0, out);
    check(out == std::vector<Hash>{Hash(f.center)} && game.CanActivate(*f.unit, here, r), "holy city");
    GameCore::Unit::Movement::PlotList targets;
    f.unit->GetGreatPerson().GetActivationPlots(game, targets);
    check(targets.size() == 1 && targets[0].index == f.center, "zero-charge founder targets the holy city");
    auto op = f.manager();
    cmd::Actor actor{op, *f.unit};
    check(!f.registry.CanStart(actor, f.request, true), "founding has its own operation");
}

void unit_plots() {
    Fixture f(24);
    f.setup.allocation = f.setup.lists.ever_alive = {0, 1};
    GameCore::Map::Player::Visibility::Manager sight(f.setup);
    sight.Initialize(12, 24, true, false);
    f.setup.visibility = &sight;
    f.processor.local_player = 1;
    auto& view = sight.EditVisibility(0);
    for (int i : {0, 27, 38, 39, 40, 52}) view.SetGroupRevealed(Visibility::combined, i, true);
    sight.EditVisibility(1).SetGroupRevealed(Visibility::combined, 28, true);
    f.world.plots[27].impassable = true;
    const auto calls = f.gameplay.calls;
    const auto& bound = f.unit->GetGreatPerson();
    GameCore::Unit::GreatPerson person;
    person = GameCore::Unit::GreatPerson(bound);
    GameCore::Unit::Movement::PlotList entries;
    entries.emplace_back(-1);
    person.GetActivationPlots(f.state, entries, 0);
    check(entries.size() == 1 && entries[0].index == 39, "range zero clears and tests the center");
    person.GetActivationPlots(f.state, entries, 1);
    check(entries.size() == 4 && entries[0].index == 39 && entries[1].index == 52 &&
          entries[2].index == 38 && entries[3].index == 40,
          "center then native ring order, skipping impassable and other-player revelations");
    Types::Vector<unsigned, Types::LinearAlloc::Default<1, 0>> indices;
    indices.emplace_back(999);
    person.GetActivationPlots(f.state, indices);
    check(indices.size() == 5 && indices[0] == 0 && indices[1] == 38 && indices[2] == 39 &&
          indices[3] == 40 && indices[4] == 52, "full-map indices replace the output in ascending order");
    f.world.plots[27].impassable = false;
    for (unsigned i = 0; i < f.map.GetPlotCount(); ++i) view.SetGroupRevealed(Visibility::combined, i, true);
    person.GetActivationPlots(f.state, entries);
    person.GetActivationPlots(f.state, indices);
    check(entries.size() == 288 && indices.size() == 288, "map search grows beyond inline storage");
    for (unsigned i = 0; i < indices.size(); ++i)
        check(entries[i].index == int(i) && indices[i] == i, "entry order survives spill and conversion");

    f.unit->EditGreatPerson().ChangeActionCharges(-f.unit->GetGreatPerson().GetActionCharges());
    person.GetActivationPlots(f.state, indices, 1);
    check(indices.empty(), "unit with neither charges nor works loses all targets");
    f.unit->EditGreatPerson().ChangeActionCharges(2 - f.unit->GetGreatPerson().GetActionCharges());
    f.rule().owned = true;
    f.rule().gold = 1;
    f.player().treasury.SetGoldBalance(255);
    person.GetActivationPlots(f.state, entries);
    check(entries.empty() && f.events.empty() && f.gameplay.calls == calls, "shortfall rejects without effects");
    auto op = f.manager();
    cmd::Actor actor{op, *f.unit};
    f.registry.Execute(actor, f.request);
    check(f.events.empty() && f.unit->GetGreatPerson().GetActionCharges() == 2, "same shortfall blocks dispatch");
    f.player().treasury.SetGoldBalance(512);
    person.GetActivationPlots(f.state, indices, 1);
    check(indices.size() == 1 && indices[0] == 39, "live ownership and treasury select only the center");
    f.registry.Execute(actor, f.request);
    person.GetActivationPlots(f.state, entries, 0);
    check(entries.size() == 1 && entries[0].index == 39 && f.unit->GetGreatPerson().GetActionCharges() == 1 &&
          !f.registry.CanStart(actor, f.request, false), "target remains eligible when movement blocks dispatch");
    f.player().movement.RestoreUnitMovement(f.unit->id, f);
    f.registry.Execute(actor, f.request);
    f.player().treasury.SetGoldBalance(512);
    person.GetActivationPlots(f.state, indices);
    check(indices.empty() && f.unit->operations.IsDelayedDeath() && f.gameplay.calls == calls,
          "expenditure removes live targets without a gameplay draw");
}

void tiles() {
    Fixture f;
    f.processor.players[0].valid = true;
    GreatPeople::ActivationCity listener{f.city()};
    Test::UnitAmountFixture live{f.world, *f.unit};
    auto subject = live.objects.MakeObject(&f.city(), 0, 0);
    using Tiles = GameEffects::Effects::AddExpendedGreatPersonTiles;
    auto effect = Test::CreateAmount<Tiles>(live, nullptr);
    check(effect->Apply(subject, 0) && !listener.GetExpendedGreatPersonTiles(), "Amount defaults to zero");
    effect = Test::CreateAmount<Tiles>(live, "1.99609375");
    listener.ChangeExpendedGreatPersonTiles(-1);
    check(effect->Apply(subject, 0) && !listener.GetExpendedGreatPersonTiles(), "signed modifier");
    auto calls = f.gameplay.calls;
    listener.OnGreatPersonExpended(f.world, *f.unit, 0);
    check(effect->Apply(subject, 0) && listener.GetExpendedGreatPersonTiles() == 1, "positive modifier");
    listener.OnActivation(f.world, nullptr, 0);
    Unit other{1, 0, 9};
    listener.OnActivation(f.world, &other, 0);
    f.world.plots[f.center].purchased->id = 99;
    listener.OnActivation(f.world, f.unit, 0);
    check(f.gameplay.calls == calls, "no award to other city");
    f.world.plots[f.center].purchased = f.city().key;
    f.world.buyable = [&](auto&) { return std::vector<Int>{f.neighbor}; };
    auto op = f.manager();
    cmd::Actor actor{op, *f.unit};
    f.state.activated = [&](Unit&, Int) { f.trace += 'a'; };
    f.registry.Execute(actor, f.request);
    check(f.trace == "etame" && f.world.plots[f.neighbor].purchased == f.city().key &&
          f.city().turn.culture.plots_acquired == 1 && f.gameplay.calls == calls + 1,
          "first charge triggers city acquisition through shared gameplay RNG");
    check(effect->Remove(subject, 0) && listener.GetExpendedGreatPersonTiles() == 0, "remove effect");
}

void works() {
    Fixture f;
    auto& game = f.state;
    auto& u = *f.unit;
    auto& culture = f.culture;
    auto& city = f.city();
    auto& rule = f.rule();
    u.EditGreatPerson().ChangeActionCharges(-u.GetGreatPerson().GetActionCharges());
    rule.type = GameCore::Utilities::MakeHash("PERSON");
    rule.works = {none, 3, 2};
    rule.gold = 1;
    f.player().treasury.SetGoldBalance(256);
    f.rules.definitions = {{.object = 4}, {.object = 4, .person = "OTHER"},
                           {.object = 4, .person = "PERSON"}, {.object = 4, .person = "PERSON"}};
    f.rules.valid = {{9, 4}};
    f.rules.buildings.resize(2);
    f.rules.buildings[1].rows = {{9, 2, 1}};
    f.rules.relic_object = 4;
    f.rules.relic_buildings = {1};
    Relics::Buildings slots{city.identity, city.buildings, {{0, {{9}}}, {1, {{9}, {9}}}}};
    Relics::Player player{f.player().religion, f.map, culture, {&slots, 1}};
    game.relic_players[0] = &player;
    city.buildings.SetBuildingLocation(0, f.neighbor);
    const auto calls = f.gameplay.calls;
    check(!game.CanAddGreatWork(none) && game.CanAddGreatWork(0) &&
          game.GetFreeGreatWorkForSlot(0, 9, 88) == 2 && game.GetFreeGreatWorkForSlot(0, 8) == none,
          "definition order, author hash and slot compatibility");
    rule.relic_slot = true;
    rule.work_object = 4;
    ActivationResults r;
    check(!game.CanActivate(u, here, r) && r.work_object == 4 && r.relic_slot && r.work_slot,
          "missing work, no relic slot and no building here");
    Int building = 123;
    check(!game.CanAddGreatWorkToBuilding(slots, 0, here) &&
          game.AddGreatWorkToBuilding(slots, 0, here, building) == none && building == 123,
          "location filter preserves output");
    check(game.CanAddGreatWorkToTile(0, 0, east) && game.CanAddGreatWorkToTile(1, 0, here) &&
          !game.CanAddGreatWorkToTile(0, 0, here), "only owned city checks local slots");
    game.AddGreatWorkToTile(u, 0, east);
    check(culture.works.empty(), "no write outside owned city");
    city.buildings.SetBuildingLocation(1, f.center);
    check(game.CanAddGreatWorkToBuilding(slots, 0, here) &&
          game.AddGreatWorkToBuilding(slots, 0, here, building) == 2 &&
          building == 1 && slots.GetGreatWorkInSlot(1, 0) == 0 && culture.works.empty(),
          "slot reserves next global index");
    slots.works[1].slots[0].work = none;
    city.identity.great_works = 0;
    rule.work_object.reset();
    check(f.valid(), "vacant relic slot");
    rule.relic_slot = false;
    game.unit_name = [](const Unit&) { return "Writer"; };
    culture.themed = [&](const auto&, Int b) {
        check(b == 1 && culture.works.size() == 2, "theming after append");
        f.trace += 'h';
    };
    culture.report = [&](Relics::Report report) {
        check(report.unit == u.id && report.city == here && report.building == 1 &&
              report.work == Int(culture.works.size()) - 1, "work report");
        f.trace += 'w';
    };
    game.activated = [&](Unit&, Int) { f.trace += 'a'; };
    auto op = f.manager();
    cmd::Actor actor{op, u};
    f.registry.Execute(actor, f.request);
    check(f.trace == "ewame" && culture.works.size() == 1 && culture.works[0].type == 2 &&
          culture.works[0].turn == 31 && culture.works[0].name == "Writer" && city.identity.great_works == 1 &&
          game.CanAddGreatWork(0) && game.GetFreeGreatWorkForSlot(0, 9) == 3 &&
          !u.operations.IsDelayedDeath() && !f.moving().CanMove(), "first work");
    check(game.HasGreatWorkInTile(slots, 0, here) && !game.HasGreatWorkInTile(slots, 0, east) &&
          !game.HasGreatWorkInTile(slots, 1, here), "created work matches its author and building plot");
    rule.work_object = 4;
    f.player().movement.RestoreUnitMovement(u.id, f);
    f.trace.clear();
    f.registry.Execute(actor, f.request);
    check(f.trace == "ehwaede" && !game.CanAddGreatWork(0) && !game.CanAddGreatWorkToTile(0, 0, east) &&
          culture.works.size() == 2 && culture.works[1].type == 3 && slots.GetGreatWorkInSlot(1, 1) == 1 &&
          city.identity.great_works == 2 && u.operations.IsDelayedDeath() &&
          f.player().treasury.GetGoldBalance() == 256 && f.gameplay.calls == calls,
          "last work exhausts artist without payment or RNG");
    culture.works[0].type = -1;
    check(game.HasGreatWorkInTile(slots, 0, here), "skip missing definition and continue to second slot");
    culture.works[1].type = 0;
    check(!game.HasGreatWorkInTile(slots, 0, here), "null author");
    culture.works[1].type = 1;
    check(!game.HasGreatWorkInTile(slots, none, here), "unresolved author never matches sentinel");
    rule.type = GameCore::Utilities::MakeHash("OTHER");
    city.buildings.SetBuildingLocation(1, f.neighbor);
    check(game.HasGreatWorkInTile(slots, 0, east) && !game.HasGreatWorkInTile(slots, 0, here) &&
          f.gameplay.calls == calls, "live author and building location across multiple buildings");
}

} // namespace

int main() {
    try {
        command();
        sites();
        nearby();
        plots();
        unit_plots();
        tiles();
        works();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

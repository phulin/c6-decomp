#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "Simulation/Score/Player.hpp"
#include "ConstructionFixture.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Emergency/Manager.hpp"

#include "GameCore/City/Instance.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/TermSetup.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <tuple>

namespace {
using namespace Simulation::Emergency;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    GameCore::Congress::Manager session;
    GameCore::Diplomacy::Manager diplomacy;
    GameCore::Emergency::Manager m{session, diplomacy};
    GameCore::Player::Religion religion{2};
    GameCore::City::Instance city{{2, 9}, religion};
    GameCore::Player::Treasury treasury{0};
    GameCore::Player::Stats stats{treasury, session.players[0]};
    std::array<GameCore::Player::Diplomacy, 4> players{};
    Definition& d = m.definitions[7];

    Fixture() {
        session.alive_majors = {0, 1, 2, 3};
        for (auto id : session.alive_majors) {
            session.players[id].id = id;
            diplomacy.players[id].ai = id == 1;
            m.teams[id] = id;
            players[id].met[2] = id != 3;
            m.relations[id] = &players[id];
        }
        m.stats[0] = &stats;
        m.city_at = [&](Hash plot) { return plot == 5 ? &city : nullptr; };
        m.capital_plot = [](Int id) -> std::optional<Hash> {
            if (id == 2) return 5;
            return {};
        };
        city.identity.original_owner = 3;
        city.identity.owner_before_occupation = 0;
        d.hostile = true;
        d.lockout = 5;
        d.duration = 6;
        d.trigger = 0x193aa34e;
    }

    Instance& active(Int target = 2, Int type = 7) {
        auto& e = m.add(target, type);
        e.start = 10;
        e.end = 17;
        e.members = {0, 1};
        e.data_type = 0;
        e.data = {5};
        e.goals = {false};
        return e;
    }
};

void test_loyalty() {
    Simulation::Test::ConstructionFixture world;
    Simulation::CityTransfer::World transfers{world.cities};
    Simulation::CityTransfer::Player owner{transfers, 2};
    Simulation::CityTransfer::Roster roster{owner};
    world.processor.players[2].valid = true;
    world.gameplay.Initialize(91);
    Events events;
    events.game = &world.game;
    Fixture f;
    auto& m = f.m;
    check(!m.GetParent(), "no parent before initialization");
    m.Initialize(&events);
    check(m.events == &events && !m.GetParent() && !m.EditParent(), "standalone event view");
    constexpr auto player = GameCore::PlayerTypes(2);
    std::vector<Hash> plots{999};
    m.GetLowestLoyaltyCities(plots, 4, player);
    check(plots == std::vector<Hash>{999}, "empty player retains output despite other player's city");

    auto& cities = *world.game.players[2].EditCities();
    const auto add = [&](Hash id, Int plot, Int loyalty, Int population) {
        auto* city = cities.AddAt(id, world.grants.State(2).religion);
        city->identity.location = world.map.GetPlot(plot)->location;
        city->identity.loyalty_q8 = loyalty;
        city->city.population = population;
        return city;
    };
    auto* a = add(0x10003, 11, 4096, 4);
    auto* b = add(0x80001, 71, 4096, 4);
    auto* c = add(0x20005, 42, 4096, 3);
    auto* d = add(0x30002, 14, 4095, 9);
    check(!m.LowerLoyalty(a, b) && !m.LowerLoyalty(b, a) &&
          m.LowerLoyalty(c, b) && m.LowerLoyalty(d, c), "Q8 loyalty then population, no ID comparison");
    m.GetLowestLoyaltyCities(plots, 0, player);
    m.GetLowestLoyaltyCities(plots, 3, player);
    check(plots == std::vector<Hash>{999, 14, 42, 71}, "append capped selection in recycled slot tie order");
    a->identity.loyalty_q8 = -1;
    plots.clear();
    m.GetLowestLoyaltyCities(plots, UINT32_MAX, player);
    check(plots == std::vector<Hash>{11, 14, 42, 71}, "live loyalty, unsigned request clamped to city count");

    cities.Destroy();
    for (Int i = 0; i < 32; ++i) add(0x10000 + i, i, i == 0 || i == 25 ? 5 : 10, 1);
    plots.clear();
    m.GetLowestLoyaltyCities(plots, 4, player);
    check(plots == std::vector<Hash>{0, 25, 1, 2}, "32 cities retain tied input order");
    add(0x10020, 32, 20, 1);
    plots.clear();
    m.GetLowestLoyaltyCities(plots, 4, player);
    check(plots == std::vector<Hash>{0, 25, 2, 3}, "partition moves a tied city at 33");
    check(world.gameplay.seed == 91 && !world.gameplay.calls && cities.GetList().size() == 33,
          "sorting only copies city pointers");
    m.Uninitialize();
}

void test_nuclear_start() {
    Events events;
    Fixture f;
    auto& m = f.m;
    f.d.trigger = 0xf4a7407b;
    f.d.target_requirements = "target";
    f.session.current_turn = 17;
    GameCore::Player::Instance target;
    target.id = 2;
    auto& entries = f.session.emergencies.entries;
    Instance data;
    data.data_type = 0;
    data.data = {9};
    data.strings = {"retained"};
    m.SetNuclearData(data);
    check(data.data_type == -1 && data.data.empty() && data.strings.size() == 1, "clear typed plot data only");
    bool allow = false;
    m.effects.requirements = [&](const Instance& candidate, Int, const std::string&) {
        check(candidate.data_type == -1 && candidate.data.empty() && candidate.target == 2, "provisional target data");
        return allow;
    };
    m.Initialize(&events);
    m.CheckNuclearStart(nullptr, {1, 2}, 7);
    m.CheckNuclearStart(&target, {3, 4}, 7);
    check(entries.empty() && f.session.emergencies.evaluating.empty(), "missing or rejected target");
    allow = true;
    events.nuclear.Emit(&target, {4, 5}, GameCore::WMDTypes(1));
    m.CheckNuclearStart(&target, {9, 9}, 7);
    check(entries.size() == 1 && entries.front().target == 2 && entries.front().start == 17 &&
          entries.front().data_type == -1 && entries.front().data.empty(), "signal starts once without plot data");
    m.Uninitialize();
    check(events.nuclear.Empty(), "disconnect start event");
}

void test_manager_access() {
    namespace cc = Simulation::Components;
    GameCore::Congress::Manager session;
    GameCore::Diplomacy::Manager diplomacy;
    Events events;
    auto owned = GameCore::Emergency::Manager::CreateComponent(diplomacy);
    auto& manager = *owned;
    check(!session.emergency_manager && !manager.congress && !manager.EditParent() &&
          manager.signals.empty() && manager.triggers.empty() && manager.score_handles.empty() &&
          !manager.destroyed && !manager.player_turn, "initial emergency state");
    cc::Context context;
    cc::Game game(context, {});
    check(!GameCore::Emergency::Manager::Get(game), "missing emergency manager");
    game.AddComponent(std::move(owned), "EmergencyManager");
    game.emergency_index = 0;
    check(GameCore::Emergency::Manager::Get(game) == &manager, "emergency manager is the live component");
    GameCore::Emergency::Manager standalone(session, diplomacy);
    standalone.Initialize(&events);
    check(standalone.events == &events && &standalone.Session() == &session &&
          session.emergency_manager == &standalone, "supplied sessions and events");
    standalone.Uninitialize();
}

void test_definition_access() {
    GameCore::Congress::Manager session;
    GameCore::Diplomacy::Manager diplomacy;
    GameCore::Emergency::Manager manager(session, diplomacy);
    check(!manager.size() && !manager.At(0) && !manager.Find(0), "empty emergency catalog");
    auto& first = manager.definitions[0];
    auto& last = manager.definitions[1];
    first.hash = 1;
    last.hash = 0xff001122;
    check(manager.GetCount() == 2 && manager.size() == 2 && manager.At(0) == &first &&
          manager.At(1) == &last && !manager.At(2) && !manager.At(UINT32_MAX), "unsigned index bounds");
    check(manager.Find(1) == &last && manager.Find(0xff001122) == &last && !manager.Find(2) &&
          !manager.Find(UINT32_MAX), "dense indices take precedence over matching hashes");
    first.hash = 2;
    check(manager.Find(2) == &first, "hash search starts at count");
}

void test_instance() {
    Fixture f;
    auto& e = f.active();
    check(e.GetTarget() == 2 && e.GetType() == 7 && e.GetStartingTurn() == 10 &&
          e.GetEndingTurn() == 17 && !e.IsExpired() && !e.IsComplete(), "instance keys and flags");
    check(e.GetMemberPlayers() == e.members.cbegin() && e.GetMemberPlayersEnd() == e.members.cend()
          && e.GetDataEnd() == e.GetData(0).end() && e.GetDataEnd() == e.GetData(1).begin(), "underlying vector boundaries");
    e.strings = {"A", "B"};
    auto copy = e.GetStringData(1);
    e.strings[1].clear();
    check(copy == "B" && e.GetStringData(2).empty() && e.GetStringData(~0u).empty(), "string bounds and copy");
    for (auto compare : {Instance::HigherTopScore, Instance::HigherBottomScore}) {
        check(compare({0, 1}, {2, -1}) && !compare({0, -1}, {2, 1}) &&
              !compare({2, 1}, {0, 1}), "signed comparison ignores player");
    }
    check(e.GetData(0).front() == 5 && e.GetData(1).empty(), "typed data");
    check(e.GetNumMembers() == 2 && e.ContainsPlayerID(2) && e.ContainsPlayerID(0) &&
          !e.ContainsPlayerID(3), "membership includes target");
    check(e.IsActive() && e.GetTurnsRemaining(18) == -1, "unclamped turns");
    e.end = -1;
    check(!e.IsActive(), "pending");
    e.end = 20;
    e.expired = true;
    check(!e.IsActive() && e.IsExpired(), "expired");
    e.expired = false;
    e.complete = true;
    check(e.IsComplete() && !e.IsActive() && !e.IsGoalCompleted(), "completion independent of goals");
    e.goals.clear();
    check(e.IsGoalCompleted(), "empty goals");
    e.goals = {true, true};
    check(e.IsGoalCompleted(), "all goals");
    e.examined = {true, false};
    e.SetPlayerExamined(0, false);
    check(e.examined.front(), "inconsistent vector ignored");
    f.m.TargetNeedsToLookAtEmergency(&e);
    check(e.examined.size() == 3 && !e.HasPlayerExamined(2) && e.HasPlayerExamined(0)
          && e.HasPlayerExamined(3), "resize and outsider");
    e.SetPlayerExamined(2, true);
    f.m.PlayerGlancedAtEmergency(1, &e);
    check(e.HasPlayerExamined(1) && e.HasPlayerExamined(2), "member and target write");
    f.m.MembersNeedToLookAtEmergency(&e);
    check(e.examined == std::vector<bool>({false, false, true}), "only members reset");
    f.m.TargetNeedsToLookAtEmergency(&e);
    check(!e.HasPlayerExamined(2), "target reset");
}

void test_triggers() {
    Fixture f;
    auto& m = f.m;
    auto& city = f.city;
    auto& entries = f.session.emergencies.entries;
    f.session.current_turn = 12;
    f.d.target_requirements = "target";
    m.effects.requirements = [](const Instance&, Int, const std::string&) { return true; };
    m.player_name = [](Int id) { return std::to_string(id); };
    m.religion_name = m.player_name;
    m.holy_city = [&](Int) { return &city; };
    m.religion_created = [](Int id) { return id + 10; };
    city.name = "Port";
    Instance data;
    m.CheckMilitaryAllianceStart(0, 2, nullptr, 7);
    m.CheckMilitaryAllianceStart(0, 2, &city, 7);
    check(entries.empty(), "missing city or plot");
    city.plot_state.center = 5;
    f.diplomacy.players[0].major = false;
    m.CheckMilitaryAllianceStart(0, 2, &city, 7);
    check(entries.empty(), "previous owner must be major");
    f.diplomacy.players[0].major = true;
    auto& prior = f.active(0, 4);
    prior.members = {2};
    prior.complete = true;
    m.CheckMilitaryAllianceStart(0, 2, &city, 7);
    check(entries.size() == 1, "completed emergency still blocks reverse start");
    prior.expired = true;
    m.SetMilitaryData(data, city);
    m.CheckMilitaryAllianceStart(0, 2, &city, 7);
    auto& e = entries.back();
    check(e.target == 2 && e.start == 12 && data.strings == e.strings && e.GetStringData(0) == "Port" &&
          e.GetData(0).front() == 5, "military plot and name");
    e.data = {5, 3, 5};
    e.goals = {false, false, false};
    m.CheckMilitaryAllianceGoal(2, &city, 7);
    check(!e.goals.front(), "pending goal ignored");
    e.end = 19;
    m.MarkMilitaryGoal(e, 1, city);
    m.CheckMilitaryAllianceGoal(2, nullptr, 7);
    check(!e.goals.front(), "wrong previous owner or missing city");
    m.CheckMilitaryAllianceGoal(2, &city, 7);
    check(e.goals == std::vector<bool>({true, false, true}), "all matching goals");
    e.goals.assign(3, false);
    m.MarkCityStateGoal(e, city);
    check(e.goals.back(), "city-state goal ignores owner");
    e.goals.assign(3, false);
    m.CheckCityStateGoal(&city, 7);
    check(e.goals.front(), "city-state goal");
    e.goals.assign(3, false);
    m.MarkReligiousGoal(e, city, 12, 12);
    m.CheckReligiousGoal(&city, 11, 10, 7);
    check(!e.goals.front(), "religion retained or unrelated");
    m.CheckReligiousGoal(&city, 12, -1, 7);
    check(e.goals.back(), "lost target religion");

    entries.clear();
    m.SetSettlementData(data, city);
    m.CheckSettlementAllianceStart(&city, true, 7);
    check(entries.back().target == -1 && entries.back().data == data.data && data.data_type == 0,
          "global settlement");
    entries.clear();
    m.minors.insert(3);
    m.CheckCityStateStart(3, &city, 7);
    city.original_capital = true;
    m.CheckCityStateStart(0, &city, 7);
    check(entries.empty(), "original capital and owner required");
    m.SetCityStateData(data, city);
    m.CheckCityStateStart(3, &city, 7);
    check(entries.back().strings == data.strings && entries.back().target == 2, "minor capital");
    entries.clear();
    city.key.owner = 0;
    city.faith.previous_majority = 10;
    m.CheckReligiousStart(&city, 10, -1, 7);
    m.CheckReligiousStart(&city, 10, 10, 7);
    m.CheckReligiousStart(&city, 10, 20, 7);
    check(entries.empty(), "conversion requires a different living founder");
    m.SetReligiousData(data, city);
    m.CheckReligiousStart(&city, -1, 12, 7);
    check(entries.back().target == 2 && data.strings == entries.back().strings &&
          entries.back().GetStringData(1) == "0", "holy city conversion uses last real religion");
    entries.clear();
    m.SetSpyingData(data);
    m.CheckSpyingStart(2, -1, 7);
    check(entries.empty() && data.data.empty() && data.data_type == -1, "missing spy victim");
    m.CheckSpyingStart(2, 0, 7);
    check(entries.back().target == 2 && entries.back().data.empty(), "spy");
    entries.clear();
    for (Hash war : {0xfb189687u, 0x1f4de45u, 0x114b1c94u}) m.CheckBackstabStart(2, 1, 7, war);
    m.CheckBackstabStart(-1, 1, 7, 0);
    check(entries.empty(), "backstab exclusions");
    m.SetBackstabData(data, 1);
    m.CheckBackstabStart(2, 1, 7, 0);
    check(entries.back().target == 2 && entries.back().GetData(1).front() == 1 &&
          data.strings == entries.back().strings && data.strings == std::vector<std::string>{"", "", "1"},
          "backstab victim parameters");
    entries.clear();
    m.CheckAidRequestStart(2, 3, 1, 1, 7);
    f.diplomacy.players[2].alive = false;
    m.CheckAidRequestStart(2, 4, 1, 1, 7);
    check(entries.empty(), "half-weighted damage and living player");
    f.diplomacy.players[2].alive = true;
    m.SetAidData(data, 2);
    m.CheckAidRequestStart(2, 4, 1, 1, 7);
    check(entries.back().data == data.data && data.GetData(1).front() == 2, "aid threshold equality");
    entries.clear();
    GameCore::Game::DiplomaticRelations relations(4);
    f.players[2].player = 2;
    m.diplomatic_relations = &relations;
    m.military_aid_min = 8;
    auto& pair = relations.pairs[relations.index(2, 1)];
    pair.holder = 2;
    pair.grievance = 7;
    m.CheckMilitaryAidStart(1, 2, 7, 0);
    check(entries.empty(), "low grievances");
    pair.grievance = 8;
    m.SetMilitaryAidData(data, 2);
    m.CheckMilitaryAidStart(1, 2, 7, 0);
    check(entries.back().target == 2 && entries.back().data == data.data && data.data_type == 1, "military aid");
    entries.clear();
    m.SetInjectionData(data);
    m.CheckInjectionStart(7);
    check(entries.back().target == -1 && entries.back().data.empty() && data.data_type == -1, "injected start");
}

void test_score_events() {
    Fixture f;
    auto& m = f.m;
    auto& e = f.active();
    f.session.current_turn = 14;
    f.session.alive_majors = {0, 2};
    ScoreRule rule{{7, 2}};
    rule.project = 5;
    rule.great_person = 6;
    const auto& s = rule.score;
    int reports = 0;
    m.project_report = [&](Hash kind, Int owner, Int type) {
        check(kind == 0x6a1f04b8 && type == 7 && owner == f.city.key.owner, "project report fields");
        ++reports;
    };
    m.ScoreOnProjectComplete(f.city, {}, rule);
    m.ScoreOnProjectComplete(f.city, 4, rule);
    m.ScoreOnProjectComplete(f.city, 5, rule);
    check(reports == 1 && !e.scores[2], "report even when target cannot score");
    f.city.key.owner = 0;
    m.ScoreOnProjectComplete(f.city, 5, rule);
    m.ScoreOnGreatPersonPoints(0, 6, 3, rule);
    m.ScoreOnGreatPersonPoints(0, 6, -1, rule);
    m.ScoreOnGreatPersonPoints(0, 7, 2, rule);
    check(reports == 2 && e.scores[0] == 8, "matching project and positive class points");

    Simulation::Combat::MeleeUnit a, b;
    a.owner = 0;
    a.combat = 10;
    b.owner = 2;
    Simulation::Combat::ProposedCombat p{&a, {}, nullptr, 2};
    m.ScoreOnAttackedEnemyCity({p, 0xc2f3d823, false}, s);
    m.ScoreOnAttackedEnemyCity({p, 0xc2f3d823, true}, s);
    m.ScoreOnReligionAttack({p, 0x58e7998b}, s);
    check(e.scores[0] == 10, "city center and versus checks");
    p.defender = &b;
    m.ScoreOnReligionAttack({p, 0x58e7998b}, s);
    m.ScoreOnKilledEnemy({p, 0}, s);
    check(e.scores[0] == 12, "religious combat needs both units, defender survived");
    b.delayed_death = true;
    p.attacker = nullptr;
    p.attacking_district_owner = 0;
    m.ScoreOnKilledEnemy({p, 0}, s);
    m.ScoreOnSacrificedUnit(a, s);
    check(e.scores[0] == 34, "district credit and unit strength");
    f.players[0].at_war[2] = true;
    m.ScoreOnAtWarPerTurn(s);
    check(e.scores[0] == 36, "war against target only");

    Simulation::Deals::Context ctx;
    GameCore::Diplomacy::Deal::Instance deal(ctx, 0, 2);
    auto immediate = std::make_unique<GameCore::Diplomacy::Deal::Item::Gold>(ctx);
    DealTermSetup::ConfigureAmount(*immediate, 0, 2, 0, 3);
    deal.items.emplace_back(std::move(immediate));
    auto recurring = std::make_unique<GameCore::Diplomacy::Deal::Item::Gold>(ctx);
    DealTermSetup::ConfigureAmount(*recurring, 0, 2, 5, 4);
    deal.items.emplace_back(std::move(recurring));
    m.ScoreOnGoldPerTurn(0, 2, deal, s);
    m.ScoreOnGoldFromDeal(0, 2, deal, s);
    check(e.scores[0] == 36, "nongift ignored");
    deal.SetIsGift(true);
    m.ScoreOnGoldFromDeal(1, 3, deal, s);
    check(e.scores[0] == 42, "lump gift uses item endpoints");
    m.ScoreOnGoldPerTurn(0, 2, deal, s);
    check(e.scores[0] == 66, "gift capped to remaining turns");
    m.ScoreOnGoldPerTurnReneged(1, 2, *deal.items.back(), s);
    m.ScoreOnGoldPerTurnReneged(0, 2, *deal.items.front(), s);
    check(e.scores[0] == 66, "wrong sender and instant gift ignored");
    f.session.current_turn = 15;
    m.ScoreOnGoldPerTurnReneged(0, 2, *deal.items.back(), s);
    check(e.scores[0] == 50, "subtract remaining turns at cancellation");

    Simulation::Movement::Unit unit{};
    unit.religion = 1;
    Simulation::SkipTurn::Operations live, dead;
    dead.delayed_death = true;
    m.units[0] = std::vector<UnitView>{{unit, live}, {unit, dead}, {unit, live}};
    m.units.try_emplace(2);
    m.owning_city = [&](Simulation::PlotCoord) { return &f.city; };
    m.ScoreOnReligionInEnemyTerritory(s);
    check(e.scores[0] == 54, "each live religious unit at goal city");
    Events events;
    m.events = &events;
    rule.religious = rule.religious_units = rule.gold = rule.war = true;
    rule.sacrifice = rule.religion_attack = rule.killed = rule.city_attack = true;
    m.score_rules.push_back(rule);
    m.AttachScoreListeners();
    events.turn.Emit(15);
    check(e.scores[0] == 64, "two independent religion subscriptions, one war");
    events.gift.Emit(0, 2, deal);
    events.reneged.Emit(0, 2, *deal.items.back());
    events.points.Emit(0, 6, 3 * 256 + 255, 0);
    events.project.Emit(f.city, 5);
    events.sacrificed.Emit(a);
    events.combat.Emit({p, 0});
    check(e.scores[0] == 100 && reports == 3, "gift and refund, Q8 points, project, strength and kill listeners");
}

void test_listeners() {
    Fixture f;
    auto& m = f.m;
    auto& entries = f.session.emergencies.entries;
    Events events;
    f.active();
    m.Initialize(static_cast<Events*>(nullptr));
    m.Uninitialize();
    m.enabled = false;
    m.Initialize(&events);
    check(entries.size() == 1 && events.turn.Empty(), "null parent and disabled capability");
    m.enabled = true;
    f.d.trigger = f.d.goal_trigger = 0x61a4d669;
    f.d.target_requirements = "target";
    f.city.plot_state.center = 5;
    m.effects.requirements = [](const Instance&, Int, const std::string&) { return true; };
    m.definitions[8] = f.d;
    m.definitions[8].trigger = 0x63e0b202;
    m.definitions[8].goal_trigger = 0;
    ScoreRule rule{{7, 3}};
    rule.military = true;
    ScoreRule buildings_rule{{7, 1}}, districts_rule{{7, 2}};
    buildings_rule.building = ScoreSource{7, 1, 1};
    districts_rule.district = ScoreSource{7, 2, 1};
    m.score_rules = {rule, buildings_rule, districts_rule};
    m.Initialize(&events);
    check(entries.empty() && !events.occupied.Empty() && !events.damage.Empty() &&
          !events.turn.Empty() && !events.destroyed.Empty() && !events.player_turn.Empty(),
          "initialize clears history and binds signals");
    m.OnOccupation(0, f.city, 7);
    m.OnDamage(2, 0, 4, 0, 8);
    check(entries.size() == 2 && entries.front().target == 2 && entries.back().type == 8, "start callbacks");
    m.Reset();
    events.occupied.Emit(0, &f.city);
    events.damage.Emit(99, 2, 0, 4, 0);
    check(entries.size() == 2, "events start emergencies");
    auto& e = f.active();
    m.OnOccupationGoal(2, &f.city, 7);
    check(e.goals[0], "goal callback");
    e.goals[0] = false;
    events.occupied.Emit(2, &f.city);
    check(e.goals[0], "goal follows start");
    m.signals.emplace_front(0, e, start_event);
    int reports = 0;
    m.effects.report = [&](Hash, Int, Int, Int) { ++reports; };
    m.OnTurnStarted(0);
    events.player_turn.Emit(0);
    check(reports == 4, "one player listener after reset");

    f.session.alive_majors = {0, 2};
    Simulation::Score::Player empire, empty;
    GameCore::City::Buildings buildings{{{}, {1}}};
    Simulation::Score::CityView views[]{{f.city.city, buildings}};
    Simulation::Score::District districts[]{{1, true, true}};
    empire.cities = views;
    empire.districts = districts;
    m.scores = {{0, &empire}, {2, &empty}};
    Simulation::Movement::Unit unit{};
    unit.combat = 1;
    Simulation::SkipTurn::Operations live;
    m.units[0] = std::vector<UnitView>{{unit, live}};
    m.units.try_emplace(2);
    m.plot_owner = [](Simulation::PlotCoord) { return 2; };
    m.OnMilitaryTurn(rule.score, 0);
    m.OnBuildingTurn(*buildings_rule.building, 0);
    m.OnDistrictTurn(*districts_rule.district, 0);
    check(e.scores[0] == 6, "three direct callbacks");
    events.turn.Emit(14);
    check(e.scores[0] == 12, "three turn subscriptions after reset");
    m.DetachScoreListeners();
    check(events.turn.Empty() && !events.occupied.Empty(), "only score handles removed");
    m.AttachScoreListeners();
    events.turn.Emit(15);
    check(e.scores[0] == 18, "reattached once");
    m.Uninitialize();
    check(events.turn.Empty() && events.occupied.Empty() && events.damage.Empty() &&
          events.destroyed.Empty() && events.player_turn.Empty() && !entries.empty(),
          "disconnect retains emergency state");
    f.session.emergencies.evaluating.emplace_back();
    m.Reset();
    check(entries.empty() && m.signals.empty() && f.session.emergencies.evaluating.empty(),
          "reset clears both stores and signal queue");

    m.Uninitialize();
    m.score_rules.clear();
    m.definitions.clear();
    const Hash starts[] = {0xa4fb4f0f, 0x193aa34e, 0x7088855a, 0x48ed2676, 0xf4a7407b,
                           0x6134199e, 0xb8f3b387, 0x4822d7a8, 0x9a428a94};
    const Hash goals[] = {0xbbceab76, 0x7088855a, 0xda9861cd};
    for (int i = 0; i < 9; ++i) {
        m.definitions[i].trigger = starts[i];
        m.definitions[i].goal_trigger = i < 3 ? goals[i] : 0;
        m.definitions[i].target_requirements = "target";
    }
    m.Initialize(&events);
    check(!events.built.Empty() && !events.captured.Empty() && !events.converted.Empty() &&
          !events.spying.Empty() && !events.nuclear.Empty() && !events.declaration.Empty() &&
          !events.congress.Empty() && !events.turn.Empty() && !events.liberated.Empty(),
          "remaining trigger and goal channels");
    events.built.Emit(&f.city, true);
    events.congress.Emit();
    events.turn.Emit(19);
    check(entries.size() == 3 && entries.front().type == 0 && entries.back().type == 8,
          "independent settlement, Congress and world turn starts");
    m.Uninitialize();
    check(events.turn.Empty() && events.converted.Empty() && events.declaration.Empty(),
          "all handles detached");
}

void test_start() {
    Fixture f;
    auto& m = f.m;
    auto& store = f.session.emergencies;
    auto& d = f.d;
    int callbacks = 0;
    auto setup = [&](Instance& e) {
        ++callbacks;
        e.data = {5};
        e.data_type = 0;
    };
    d.target_requirements = "target";
    d.member_requirements = "member";
    bool allow = false;
    m.effects.requirements = [&](const Instance& e, Int id, const std::string& name) {
        check(store.GetEmergency(e.target, e.type) == &e, "requirement lookup");
        if (name == "target") {
            check(store.GetEmergency(e.target, -1) == nullptr && e.start == -1, "temporary exact key");
            return allow;
        }
        return id != 3 || allow;
    };
    m.enabled = false;
    m.StartEmergency(2, 7, 10, setup);
    check(callbacks == 0, "disabled");
    m.enabled = true;
    m.StartEmergency(2, 7, 10, setup);
    check(callbacks == 1 && store.evaluating.empty() && store.entries.empty(), "failed requirement");
    allow = true;
    m.teams[1] = 2;
    m.StartEmergency(2, 7, 10, setup);
    check(callbacks == 2 && store.entries.empty(), "one member insufficient");
    m.teams[1] = 1;
    m.StartEmergency(2, 7, 10, setup);
    auto* e = store.EditEmergency(2, -1);
    check(callbacks == 4 && e && e == store.GetEmergency(2, 7) &&
          e->members == std::vector<Int>({0, 1}) && e->start == 10 && e->end == -1,
          "temporary and stored initialization, team and contact filters");
    m.StartEmergency(2, 7, 10, setup);
    check(callbacks == 4, "duplicate");
    f.players[3].met[2] = true;
    m.ExpandEmergencyInvitees(e);
    check(e->members == std::vector<Int>({0, 1, 3}), "new contact");
    f.players[3].met[2] = false;
    m.PrepareEmergencyForCongress(2, 7);
    check(e->GetNumMembers() == 2, "invitees replaced");
    e->examined.resize(3);
    int rejected = 0;
    m.effects.dispatch = [&](Signal s, const Instance& x) {
        check(s == Signal::rejected && x.members == std::vector<Int>{0} && x.examined[1],
              "examined before removal and signal");
        ++rejected;
    };
    m.RejectEmergency(2, 2, 7);
    m.RejectEmergency(3, 2, 7);
    f.session.current_turn = 13;
    f.session.discussion_definitions = {{4, 104, 7}};
    f.session.discussions = {{2, 0, 4}};
    f.session.segment = Simulation::World::Congress::special;
    e->members.clear();
    GameCore::Random rng;
    f.session.OnNewPhaseStarted(-1, rng);
    check(e->GetNumMembers() == 2 && rng.calls == 0, "special session prepares invitees");
    auto& ballot = f.session.discussions.front();
    ballot.votes[0] = 1;
    f.session.OnPhaseEnded();
    check(rejected == 1 && ballot.passed && e->start == 13 && e->end == 20,
          "Congress removes nonpositive voters and schedules shared instance");
    m.effects.dispatch = {};
    m.DoTurn(14);
    check(!e->complete && f.stats.GetEmergenciesJoined() == 1, "voted activation");
    e->expired = true;
    check(!store.GetEmergency(2, 7) && !store.EditEmergency(2, -1), "expired ignored");
    m.StartEmergency(2, 7, 30, setup);
    check(store.entries.size() == 2 && store.GetEmergency(2, 7) != e && e->expired, "retain history");
    m.StartEmergency(-1, 7, 30, setup);
    check(store.GetEmergency(-1, 7)->members == f.session.alive_majors, "global invitation");
}

void test_history() {
    Fixture f;
    auto& store = f.session.emergencies;
    auto& old = f.active();
    old.expired = old.complete = true;
    auto& current = f.active();
    current.start = 24;
    auto& pending = f.active(3, 9);
    pending.end = -1;
    pending.members = {0, 0};
    auto& canceled = f.active(0, 8);
    canceled.complete = true;
    canceled.end = canceled.start;
    auto& prior = f.active(1);
    prior.complete = true;
    prior.end = 27;
    check(store.GetEmergency(2, -1, 10) == &old && store.EditEmergency(2, 7, 10) == &old &&
          !store.GetEmergency(2, 7, 11) && !store.EditEmergency(2, 9, 10), "exact history");
    check(store.GetEmergency({2, 7, 10}) == &old && store.EditEmergency({2, 7, 10}) == &old &&
          store.GetEmergency({2, 7, -1}) == &current && store.EditEmergency({2, 7, -1}) == &current,
          "modifier reference resolution");
    using List = std::vector<const Instance*>;
    List result{&old};
    store.GetPlayersEmergencies(result, 0);
    check(result == List{&current, &pending, &canceled, &prior} &&
          store.GetPlayersEmergencies(0, -1) == result &&
          store.GetPlayersEmergencies(0, 7) == List{&current, &prior}, "filtered insertion order");
    check(store.GetPlayersCompletedEmergencies(0, 7) == List{&old, &prior} &&
          store.GetPlayersCompletedEmergencies(0, -1).empty(), "completed exact type includes history");
    store.GetCurrentEmergencies(result, 28);
    check(result == List{&current, &prior}, "current includes yesterday's resolution");
    store.GetCurrentEmergencies(result, 11);
    check(result == List{&current}, "excluded immediate cancellation");
    store.GetPendingEmergencies(result, 28);
    check(result == List{&pending}, "pending only");
    std::vector<Instance*> edits{&old};
    store.EditPlayersEmergencies(edits, 2);
    check(edits == std::vector<Instance*>{&current}, "editable target lookup");
    int removed = 0;
    f.m.effects.dispatch = [&](Signal s, const Instance&) { removed += s == Signal::member_lost; };
    f.m.OnPlayerDestroyed(0);
    check(removed == 4 && pending.members.empty() && current.members == std::vector<Int>{1} &&
          old.members.size() == 2 && canceled.members.size() == 2, "remove every occurrence except targets");
}

void test_confirm_fill() {
    Fixture f;
    auto& m = f.m;
    auto& e = f.active();
    auto& d = f.d;
    check(m.ConfirmEmergency(nullptr, false) == -1 && m.ConfirmEmergency(&e, false) == -1, "valid");
    f.city.key.owner = 3;
    check(m.ConfirmEmergency(&e, false) == 2, "capture checks the target first");
    d.trigger = 0x61a4d669;
    check(m.ConfirmEmergency(&e, false) == 0, "original owner");
    f.city.key.owner = 0;
    check(m.ConfirmEmergency(&e, false) == 1, "pre-occupation owner");
    e.data = {99};
    check(m.ConfirmEmergency(&e, false) == 3 && m.ConfirmEmergency(&e, true) == -1, "missing plot");
    d.goal_trigger = 0xda9861cd;
    check(m.ConfirmEmergency(&e, true) == 3, "goal confirmation");
    e.data = {5, 6};
    m.FillEmergency(&e);
    check(e.data == std::vector<Hash>{5} && !e.goals.front(), "capital fallback");
    f.city.key.owner = 2;
    e.data = {5, 7};
    f.m.capital_plot = [](Int) { return std::optional<Hash>{}; };
    m.FillEmergency(&e);
    check(e.data == std::vector<Hash>{5}, "owned city retained");
    d.trigger = 0xf4a7407b;
    m.FillEmergency(&e);
    check(e.data.empty() && e.goals.empty() && e.data_type == 0, "no capital");
    d.trigger = 0x193aa34e;
    e.data = {5, 6};
    m.FillEmergency(&e);
    check(e.data.size() == 1 && e.goals.size() == 1, "capture truncates");
    d.trigger = 0x7088855a;
    m.speed.scaling = {{0xafc894aa, 100, {{6, 9}}}};
    m.FillEmergency(&e);
    check(e.data == std::vector<Hash>(5, 5) && e.goals == std::vector<bool>(5), "scaled religious goals");
    e.data_type = 4;
    d.trigger = 0x4822d7a8;
    m.FillEmergency(&e);
    check(e.goals.size() == 1 && e.data.size() == 5 && e.data_type == 4, "non-city goal");
    d.trigger = 0;
    e.goals[0] = true;
    m.FillEmergency(&e);
    check(e.goals[0], "unrecognized trigger");
}

void test_relations() {
    Fixture f;
    auto& m = f.m;
    auto& e = f.active();
    e.members.push_back(3);
    using Pair = std::pair<Int, Int>;
    std::vector<Pair> pairs;
    std::vector<Relation> calls;
    std::vector<bool> flags;
    m.effects.relation = [&](Relation what, Int a, Int b, bool flag) {
        pairs.emplace_back(a, b);
        calls.push_back(what);
        flags.push_back(flag);
        if (what == Relation::war || what == Relation::peace)
            f.players[a].at_war[b] = f.players[b].at_war[a] = what == Relation::war;
    };
    f.players[0].at_war[3] = true;
    f.players[1].at_war[3] = true;
    m.ApplyPeace(&e);
    check(pairs == std::vector<Pair>{{0,3}, {1,3}} && !f.players[0].at_war[3], "peace pairs");
    pairs.clear();
    calls.clear();
    m.friendships = {{0,2}, {2,0}};
    f.players[0].allied[2] = f.players[2].allied[0] = true;
    f.players[1].at_war[2] = true;
    m.ApplyWar(&e);
    using enum Relation;
    check(pairs == std::vector<Pair>{{0,2},{2,0},{0,2},{2,0},{0,2},{3,2}} &&
          calls == std::vector<Relation>{end_friendship,end_friendship,end_alliance,end_alliance,war,war}
          && m.friendships.empty() && !f.players[2].allied[0], "friendship then alliance then new war");
    m.friendships = {{0,2}, {2,0}};
    m.ApplyNotDeclaredFriends(&e);
    check(m.friendships.size() == 1 && m.friendships.contains({2,0}), "one-way friendship call");
    auto verify = [&](Relation kind, bool enabled) {
        check(pairs == std::vector<Pair>{{0,3},{3,0},{0,1},{1,0},{1,3},{3,1}}
              && calls == std::vector<Relation>(6, kind) && flags == std::vector<bool>(6, enabled),
              "reverse inner pair ordering");
        pairs.clear();
        calls.clear();
        flags.clear();
    };
    pairs.clear();
    calls.clear();
    flags.clear();
    m.ApplyOpenBorders(&e);
    verify(borders, true);
    m.ApplySharedVis(&e);
    verify(visibility, true);
    m.RemoveOpenBorders(&e);
    verify(borders, false);
    m.RemoveSharedVis(&e);
    verify(visibility, false);
}

void test_effects() {
    Fixture f;
    auto& m = f.m;
    auto& e = f.active();
    auto& d = f.d;
    d.buffs = {"A", "B", "A"};
    d.rewards = {{true, "win"}, {false, "lose"}, {true, "extra"}};
    std::vector<std::string> steps;
    m.effects.attach = [&](const Instance& owner, const std::string& name, bool flag) {
        check(&owner == &e && flag && !owner.complete, "attach to active object");
        steps.push_back(name);
    };
    m.effects.owned = [](const Instance&) {
        return std::vector<Modifier>{{9,"B"}, {12,"other"}, {3,"A"}};
    };
    m.effects.clear = [&](Hash id) { steps.push_back(std::to_string(id)); };
    m.ApplyBuffs(&e);
    m.RemoveBuffs(&e);
    m.ApplyRewards(&e, true);
    m.ApplyRewards(&e, false);
    m.ApplyRewards(nullptr, false);
    check(steps == std::vector<std::string>{"A","B","A","9","3","win","extra","lose"},
          "buff definition order, single clear per owned instance, reward polarity");
    steps.clear();
    d.open_borders = d.shared_visibility = true;
    m.effects.relation = [&](Relation r, Int, Int, bool) {
        steps.push_back(r == Relation::borders ? "border" : "vis");
    };
    std::vector<Hash> notices;
    m.effects.notify = [&](Int, Hash kind, const Instance& x, Int) {
        check(!x.complete, "notify before completion");
        notices.push_back(kind);
    };
    m.effects.dispatch = [&](Signal s, const Instance& x) {
        if (s == Signal::started) {
            check(!f.stats.GetEmergenciesJoined() && m.signals.empty(), "start before member accounting");
            steps.push_back("start");
        } else {
            check(x.complete && x.end == 13, "completion before dispatch");
            steps.push_back("end");
        }
    };
    GameCore::Emergency::EmergencySignal signal{};
    // The empty XP2 constructor leaves every field for the caller to populate.
    signal = GameCore::Emergency::EmergencySignal{3, e, 7};
    check(int(signal.player) == 3 && int(signal.target) == 2 && signal.start == 10 &&
          int(signal.type) == 7 && std::uint32_t(signal.event) == 7, "signal snapshot");
    m.ApplyEmergency(&e);
    check(steps == std::vector<std::string>{"A","B","A","border","border","vis","vis","start"} &&
          notices == std::vector<Hash>{0xb5dc4ce3, 0xb5dc4ce3} &&
          f.stats.GetEmergenciesJoined() == 1 && m.signals.size() == 2 &&
          int(m.signals.front().player) == 2 && int(m.signals.back().player) == 0, "activation");
    std::vector<Hash> reports;
    m.effects.report = [&](Hash kind, Int target, Int type, Int start) {
        check(target == 2 && type == 7 && start == 10, "report key");
        reports.push_back(kind);
    };
    m.OnPlayerTurnStarted(1);
    m.OnPlayerTurnStarted(0);
    check(reports == std::vector<Hash>{start_event, update_event} && m.signals.size() == 2,
          "human replay without consumption");
    steps.clear();
    notices.clear();
    e.examined.assign(3, true);
    m.RemoveEmergency(&e, true, 14);
    check(steps == std::vector<std::string>{"9","3","win","extra","border","border","vis","vis","end"}
          && notices == std::vector<Hash>{0x2ddcd4d1,0x488e63f4,0x2ddcd4d1}
          && e.examined == std::vector<bool>(3) && std::uint32_t(m.signals.front().event) == target_end,
          "resolution order");
    reports.clear();
    m.OnPlayerTurnStarted(0);
    check(reports == std::vector<Hash>{update_event, start_event, update_event}, "newest signal first");
}

void test_turn() {
    Fixture f;
    auto& m = f.m;
    auto& e = f.active();
    auto& d = f.d;
    e.end = -1;
    m.signals.emplace_front(0, e, start_event);
    m.enabled = false;
    m.DoTurn(11);
    check(m.signals.size() == 1 && e.end == -1, "capability gate");
    m.enabled = true;
    m.DoTurn(11);
    check(m.signals.empty() && e.end == -1, "wait for Congress");
    d.no_congress = true;
    m.speed.cost_percent = 150;
    m.effects.dispatch = [&](Signal s, const Instance& x) {
        if (s == Signal::started && x.target == 2) {
            auto& extra = f.active(3);
            extra.members.clear();
        }
    };
    m.DoTurn(11);
    auto* extra = f.session.emergencies.EditEmergency(3, 7);
    check(e.end == 20 && !e.complete && extra && !extra->complete, "speed and snapshot");
    m.DoTurn(12);
    check(!e.complete && extra->complete && extra->end == 11, "late empty membership");
    f.city.key.owner = 1;
    d.goal_trigger = 0xda9861cd;
    m.DoTurn(13);
    check(!e.goals[0], "religious goals ignore changes of ownership");
    d.goal_trigger = 0;
    m.DoTurn(14);
    check(e.complete && e.end == 13 && e.goals[0], "ordinary ownership change wins");
    m.DoTurn(17);
    check(!e.expired, "lockout retained");
    m.DoTurn(18);
    check(e.expired, "inclusive lockout");

    Fixture g;
    auto& invalid = g.active();
    invalid.data = {99};
    auto& empty = g.active(3);
    empty.members.clear();
    auto& missing = g.active(2, 8);
    auto& absent = g.active(3, 9);
    g.m.definitions[9].no_congress = true;
    absent.end = -1;
    int notices = 0;
    g.m.effects.notify = [&](Int id, Hash kind, const Instance& x, Int reason) {
        check(id == 0 && reason == 3 && !x.complete && kind == 0x8c168dfc, "human rejection");
        ++notices;
    };
    g.m.DoTurn(11);
    check(notices == 1 && invalid.complete && invalid.end == 10 && empty.complete &&
          empty.end == 10 && !missing.complete && absent.end == -1, "first-turn rejection and missing rows");

    Fixture h;
    auto& dead = h.active();
    dead.members.clear();
    dead.failed = true;
    h.diplomacy.players[2].alive = false;
    auto& failed = h.active(3);
    failed.failed = true;
    auto& neutral = h.active(-1, 8);
    auto& hostile = h.active(-1, 9);
    auto& expired = h.active(-1, 10);
    for (Int type : {8, 9, 10}) h.m.definitions[type].lockout = type == 10 ? 0 : 3;
    h.m.definitions[8].hostile = false;
    h.d.rewards = {{true, "success"}, {false, "failure"}};
    std::vector<std::string> result;
    h.m.effects.attach = [&](const Instance&, const std::string& name, bool) { result.push_back(name); };
    neutral.data.clear();
    hostile.data.clear();
    h.m.DoTurn(17);
    check(dead.goals[0] && !failed.goals[0] && result == std::vector<std::string>{"success","failure"},
          "dead target precedes no members and failure");
    check(neutral.complete && neutral.goals[0] && hostile.complete && !hostile.goals[0] &&
          expired.expired && !expired.complete, "non-hostile, default hostile and zero lockout");
}

void test_religious() {
    Fixture f;
    auto& m = f.m;
    auto& e = f.active();
    auto& other = f.active(3);
    other.end = -1;
    auto& complete = f.active(0);
    complete.complete = true;
    int calls = 0;
    m.ApplyFunctionToMatchingEmergencies(7, [&](Instance& x) {
        check(&x == &e, "only active goal");
        ++calls;
    });
    check(calls == 1, "matching callback");
    m.religion_created = [](Int) { return 3; };
    f.city.faith.majority = 4;
    e.goals = {false, false, false};
    e.data = {5, 5, 5};
    m.CheckReligiousProgress(e, 11, 11);
    check(!e.goals[0], "first turn excluded");
    m.CheckNewReligiousGoal(7, 12, 12);
    check(e.goals == std::vector<bool>{true, false, false}, "one goal per event");
    f.city.faith.majority = 3;
    m.CheckReligiousProgress(e, 15, 15);
    check(!e.failed, "equal time remaining");
    m.CheckReligiousProgress(e, 16, 16);
    check(e.failed && !e.complete, "insufficient time recorded for turn processing");
}

void test_scores() {
    Fixture f;
    auto& e = f.active();
    auto& other = f.active(3);
    auto& m = f.m;
    auto& pending = f.active(1);
    pending.end = -1;
    m.ChangePlayerScore(0, 2, 7, 12);
    m.ChangePlayerScore(2, 2, 7, 1000);
    m.ChangePlayerScore(3, 2, 7, 1000);
    m.ChangePlayerScore(0, 7, -2);
    check(e.GetPlayerScore(0) == 10 && other.GetPlayerScore(0) == -2 &&
          pending.GetPlayerScore(0) == 0 && !e.GetPlayerScore(2) && !e.GetPlayerScore(3)
          && !e.GetPlayerScore(-1) && !e.GetPlayerScore(64), "targeted and general scores");
    other.expired = true;
    e.complete = true;
    m.ChangePlayerScore(0, 7, 1);
    check(other.scores[0] == -1 && e.scores[0] == 10, "skip complete but not expired");
    e.complete = false;
    e.scores[1] = std::numeric_limits<Int>::max();
    m.ChangePlayerScore(1, 7, 1);
    check(e.scores[1] == std::numeric_limits<Int>::min(), "wrapped addition");

    e.members = {0,1,3,4,5,6,7,8,9,10};
    e.scores = {80,80,120,60,50,40,30,20,10,0,-10,55};
    check(e.IsPlayerInFirstPlace(0) && e.IsPlayerInFirstPlace(1) && !e.IsPlayerInFirstPlace(2),
          "positive first-place ties only for members");
    check(e.IsPlayerInTopScoreBracket(3) && !e.IsPlayerInTopScoreBracket(4) &&
          !e.IsPlayerInTopScoreBracket(9), "positive count quarter inclusive");
    check(!e.IsPlayerInBottomScoreBracket(3) && e.IsPlayerInBottomScoreBracket(4) &&
          e.IsPlayerInBottomScoreBracket(5) && !e.IsPlayerInBottomScoreBracket(6),
          "lower bracket boundaries");
    check(e.GetPlayerTier(0) == 1 && e.GetPlayerTier(1) == 1 && e.GetPlayerTier(3) == 2 &&
          e.GetPlayerTier(5) == 3 && e.GetPlayerTier(6) == 0 && e.GetPlayerTier(9) == -1 &&
          e.GetPlayerTier(10) == 0 && e.GetPlayerTier(11) == -1, "tier precedence and sign");
    e.scores[3] = e.scores[4];
    check(e.IsPlayerInTopScoreBracket(3) && !e.IsPlayerInTopScoreBracket(4), "small tie order");
    e.scores.fill(0);
    check(!e.IsPlayerInFirstPlace(0) && !e.IsPlayerInBottomScoreBracket(0), "zero scores");
    e.members.clear();
    e.scores.fill(10);
    for (Int id = 0; id < 33; ++id) e.members.push_back(id);
    e.scores[0] = e.scores[25] = 20;
    e.scores[32] = 5;
    check(!e.IsPlayerInTopScoreBracket(1) && e.IsPlayerInTopScoreBracket(8) &&
          e.IsPlayerInBottomScoreBracket(9), "33 positive scores move a tied member behind the pivot");
    for (Int id = 33; id < 64; ++id) e.members.push_back(id);
    for (Int id = 0; id < 64; ++id) e.scores[id] = id + 1;
    check(e.IsPlayerInTopScoreBracket(47) && !e.IsPlayerInTopScoreBracket(46) &&
          e.IsPlayerInBottomScoreBracket(31) && !e.IsPlayerInBottomScoreBracket(30),
          "full roster with ascending scores");
}

void test_sources() {
    Fixture f;
    auto& m = f.m;
    auto& e = f.active();
    f.session.alive_majors = {0};
    f.stats.history.current_favor = 43;
    f.stats.history.previous_favor = 40;
    m.ScoreOnFavorPerTurn({7, 5});
    f.stats.history.current_favor = 12;
    m.ScoreOnFavorPerTurn({7, 5});
    check(e.scores[0] == 15, "positive favor only");
    auto& p = f.session.players[0];
    p.this_co2 = 43;
    p.last_co2 = 30;
    m.ScoreOnCO2PerTurn({7, 2}, 15);
    m.ScoreOnCO2PerTurn({7, 2}, 10);
    check(e.scores[0] == 19, "worst CO2 minus emissions delta");
    f.session.average_last_co2 = 8;
    m.ScoreOnBadCO2PerTurn({7, -501});
    check(e.scores[0] == 17, "bad CO2 truncated toward zero");

    Simulation::Score::Player empire;
    GameCore::City::Buildings buildings{{{}, {1}, {2}}};
    Simulation::Score::CityView views[]{{f.city.city, buildings}};
    Simulation::Score::District districts[]{{1, true, true}, {2, false, false}, {2, true, false}};
    empire.cities = views;
    empire.districts = districts;
    m.scores[0] = &empire;
    m.ScoreFromBuilding({7, 1, 0, {1, 2}});
    m.ScoreFromBuilding({7, 3, 1, {2}});
    m.ScoreFromBuilding({7, 4, {}, {2}});
    check(e.scores[0] == 22, "buildings use replacements only without base");
    m.ScoreFromDistrict({7, 5, 0, {1, 2}});
    m.ScoreFromDistrict({7, 2, 1, {2}});
    check(e.scores[0] == 34, "complete districts include pillaged");
    Simulation::Movement::Unit soldier{}, civilian{};
    soldier.combat = 1;
    Simulation::SkipTurn::Operations active, dead;
    dead.delayed_death = true;
    auto& other = f.active(3);
    f.session.alive_majors = {0, 2, 3};
    std::map<Int, std::vector<UnitView>> units{
        {0, {{civilian, active}, {soldier, dead}, {soldier, active}, {soldier, active}}},
        {2, {}}, {3, {}}};
    int lookups = 0;
    m.ScoreOnMilitaryInEnemyTerritory({7, 6}, units, [&](Simulation::PlotCoord) {
        ++lookups;
        return 2;
    });
    check(lookups == 3 && e.scores[0] == 40 && other.scores[0] == 0,
          "once per target with early exit, no delayed or civilian units");
}
} // namespace

int main() {
    try {
        test_loyalty();
        test_nuclear_start();
        test_manager_access();
        test_definition_access();
        test_instance();
        test_triggers();
        test_score_events();
        test_listeners();
        test_start();
        test_history();
        test_confirm_fill();
        test_relations();
        test_effects();
        test_turn();
        test_religious();
        test_scores();
        test_sources();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}

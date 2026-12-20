#include "GameCore/Player/Religion.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include <algorithm>
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "ConstructionFixture.hpp"

#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Trade.hpp"

#include <iostream>
#include <stdexcept>
#include <tuple>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
using Contact::Int;
using Contact::Id;
namespace init = Simulation::Initialization;
namespace vis = Simulation::Visibility;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

const ComponentID scout{PlayerTypes(0), 196610, ComponentID::UNIT};

struct Fixture : init::Effects, SkipTurn::Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map_random;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    init::Initializer game{config, processor, gameplay, map_random, *this, &map};
    GameCore::Map::Player::Visibility::Manager visibility{game};
    GameCore::Diplomacy::Manager sessions;
    GameCore::Game::DiplomaticRelations relations{6};
    GameCore::Player::Diplomacy p[6];
    Contact::Manager contacts{game, relations, sessions, 6, &visibility};
    Simulation::Movement::Unit movement, actor;
    Combat::MeleeUnit health;
    SkipTurn::Operations operations, seen_operations;
    TurnUnit unit{movement, health, seen_operations};
    SkipTurn::Context context{};
    GameCore::Unit::Operations::Manager mover{actor, operations, nullptr, context, *this};
    GameCore::Player::Religion faith{0};
    FoundCity::Player cities[2];
    std::vector<Id> events;
    std::vector<GameCore::Player::ComponentID> sources;
    std::vector<std::pair<Int, Int>> signals;
    std::vector<std::tuple<Int, Int, PlotCoord>> notices;
    int lookups = 0, completed = 0;
    const GameCore::Map::IInstance::Plot* plot = map.GetPlot(18, 4);

    Fixture() {
        config.game_mode = 0xe9685ee7;
        game.allocation = {0, 2, 1, 3, 4, 5};
        for (Int i : game.allocation) {
            auto& slot = config.slots[i];
            if (!i) slot.SetAsHuman();
            else slot.SetAsAI();
            slot.level = i == 3 ? Contact::minor : i == 4 ? init::barbarian :
                         i == 5 ? init::free_cities : init::major;
            game.players[i].ever_alive = true;
            game.players[i].era = i + 2;
            processor.players[i].valid = processor.players[i].alive = true;
            p[i].player = i;
            p[i].manager = &sessions;
            relations.players[i] = &p[i];
            sessions.players[i].ai = !slot.IsHuman();
            sessions.players[i].major = slot.IsMajor();
        }
        game.InitializeLists();
        visibility.Initialize(44, 26, true, false);
        sessions.ever_alive = game.lists.ever_alive;
        sessions.local_player = 0;
        contacts.notify = [&](Id type, Int to, Int other, PlotCoord where) {
            check(type == 0x8953b839, "notification type");
            notices.emplace_back(to, other, where);
        };
        contacts.report = [&](Id type, GameCore::Player::ComponentID source, Int a, Int b) {
            check(p[a].met[b] && p[b].met[a], "both flags precede event");
            events.push_back(type);
            sources.push_back(source);
        };
        contacts.players_met = [&](Int a, Int b) { signals.emplace_back(a, b); };
        actor.owner = context.owner = int(scout.GetOwner());
        context.unit_id = scout.GetID();
        contacts.edit_unit = [&](GameCore::Player::ComponentID key) {
            ++lookups;
            return key == scout ? &mover : nullptr;
        };
    }

    void city(Int player, Id id, PlotCoord where) {
        relations.sources[player].cities = &cities[player];
        cities[player].cities.try_emplace(id, WorkerCityID{player, id}, faith).first->second.identity.location = where;
        game.players[player].city_order.push_back(static_cast<Int>(id));
    }

    void Run(init::Step, Int, Int) override {}
    bool AIActive() const override { return false; }
    Id ComponentCount() const override { return 0; }
    Int EngineLocalPlayer() const override { return 0; }
    Int HistoricalAgenda(Int) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Int) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Id) override { throw std::logic_error("unexpected setup"); }
    std::optional<bool> CanStartOperation(Int, Int, Int) override { return {}; }
    void Send(Int owner, Id id, SkipTurn::Event event) override {
        check(owner == 0 && id == scout.GetID() && event.type == SkipTurn::EventType::movement_completed &&
              !operations.needs_movement_completion && events.empty(), "movement before meeting reports");
        ++completed;
    }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Int) override {}
};

void visibility_row() {
    GameCore::Game::Gossip::TurnVisibility row;
    check(row.GetTurn() == 0 && row.GetViewedPlayer() == -1 && row.GetViewingPlayer() == -1 &&
          row.GetVisibility() == -1 && row.GetSource() == -1 && row.GetSourceNameIndex() == -1,
          "default gossip visibility fields");
    row.SetTurn(-1);
    row.SetViewingPlayer(385);
    row.SetViewedPlayer(256);
    row.SetVisibility(130);
    row.SetSource(254);
    row.SetSourceNameIndex(INT32_MIN);
    const GameCore::Game::Gossip::TurnVisibility copy(row);
    row.SetTurn(9);
    check(copy.GetTurn() == 65535 && copy.GetViewingPlayer() == -127 && copy.GetViewedPlayer() == 0 &&
          copy.GetVisibility() == -126 && copy.GetSource() == -2 && copy.GetSourceNameIndex() == INT32_MIN,
          "copy retains unsigned turn, signed bytes and full name index");
}

void visibility_history() {
    Fixture f;
    GameCore::Game::Gossip::Manager manager{f.contacts};
    manager.fallback.SetVisibility(4);
    check(&manager.GetMostRecent(0, 2) == &manager.fallback, "empty history uses current fallback");
    GameCore::Game::Gossip::TurnVisibility row;
    row.SetViewingPlayer(0);
    row.SetViewedPlayer(2);
    row.SetTurn(40);
    manager.history.push_back(row);
    row.SetTurn(3);
    manager.history.push_back(row);
    row.SetViewedPlayer(0);
    manager.history.push_back(row);
    row.SetViewingPlayer(2);
    manager.history.push_back(row);
    check(&manager.GetMostRecent(0, 2) == &manager.history[1] &&
          &manager.GetMostRecent(2, 0) == &manager.history[3] &&
          &manager.GetMostRecent(0, 0) == &manager.fallback &&
          &manager.GetMostRecent(0, 1) == &manager.fallback, "reverse insertion order, direction and self");
}

void visibility_names() {
    Test::ConstructionFixture f;
    f.game.grants = &f.grants;
    f.gameplay.Initialize(591941);
    GameCore::Diplomacy::Manager sessions;
    GameCore::Game::DiplomaticRelations relations{2};
    GameCore::Player::Diplomacy owner;
    owner.player = 0;
    relations.players[0] = &owner;
    Contact::Manager contacts{f.game, relations, sessions, 0};
    contacts.sources = {{.index = 7, .tech = true}, {.index = 8, .trait = true},
                        {.index = 9, .great_person = true}};
    GameCore::Game::Gossip::Manager manager{contacts};
    auto& names = f.grants.State(0);
    auto& viewer = f.game.players[0];
    viewer.game = &f.game;
    viewer.id = 0;
    check(manager.ChooseNewSource(0, 0) == -1 && !f.gameplay.calls, "empty name manager");
    names.names = {{false, false}, {true, false}, {false, true}, {true, true}};
    viewer.EditNameManager().EditUsageCounts().assign(4, 0);
    check(manager.ChooseNewSource(0, 4) == 0 && f.gameplay.seed == 2931538842u &&
          f.gameplay.calls == 1, "select by diplomatic source on gameplay stream");
    owner.AddDynamicVisibility(1, 7, 5);
    owner.AddDynamicVisibility(1, 8, 6);
    owner.AddDynamicVisibility(2, 7, 3);
    owner.AddDynamicVisibility(1, 9, 3);
    GameCore::Game::Gossip::TurnVisibility row;
    row.SetViewingPlayer(0);
    row.SetViewedPlayer(1);
    row.SetVisibility(1);
    row.SetSource(7);
    manager.AddTurnVisibility(row);
    check(manager.history.at(0).GetSourceNameIndex() == 1 && row.GetSourceNameIndex() == -1,
          "last matching technology origin and by-value argument");
    row.SetTurn(10);
    row.SetSourceNameIndex(20);
    manager.AddTurnVisibility(row);
    check(manager.history.size() == 1 && f.gameplay.calls == 2, "turn and name ignored for duplicate");
    row.SetSource(8);
    manager.AddTurnVisibility(row);
    check(manager.history.back().GetSourceNameIndex() == 2, "source-only change uses trait origin");
    row.SetSource(9);
    manager.AddTurnVisibility(row);
    check(manager.history.back().GetSourceNameIndex() == 3, "other definitions use unrestricted pool");
    row.SetVisibility(0);
    manager.AddTurnVisibility(row);
    check(manager.history.size() == 4 && manager.history.back().GetSourceNameIndex() == 20 &&
          std::ranges::equal(names.name_manager->UsageCounts(), std::vector<std::int16_t>{2, 1, 1, 1}) && f.gameplay.calls == 5 &&
          f.gameplay.seed == 613021542u && !f.map_rng.calls, "zero visibility still consumes a name");
    row.SetSource(-1);
    row.SetSourceNameIndex(-1);
    manager.AddTurnVisibility(row);
    check(manager.history.back().GetSourceNameIndex() == -1 && f.gameplay.calls == 6 &&
          f.gameplay.seed == 3607337639u, "absent source still selects a citizen");
    row.SetSource(42);
    try {
        manager.AddTurnVisibility(row);
        throw std::runtime_error("unresolved source accepted");
    } catch (const std::logic_error&) {}
    check(manager.history.size() == 5 && f.gameplay.calls == 6, "no write or draw on missing definition");
}

void record_visibility() {
    Fixture f;
    GameCore::Game::Gossip::Manager manager{f.contacts};
    auto& owner = f.p[0];
    owner.RecordVisibilityLevels(manager);
    check(manager.history.empty(), "self and unmet majors skipped");
    owner.SetHasMet(2, f.contacts);
    owner.SetVisibilityOn(2, 1, f.relations);
    owner.SetHasMet(1, f.contacts);
    manager.fallback.SetVisibility(0);
    f.game.SetCurrentGameTurn(84);
    try {
        owner.RecordVisibilityLevels(manager);
        throw std::runtime_error("missing citizen manager accepted");
    } catch (const std::logic_error&) {}
    check(manager.history.empty() && !f.gameplay.calls, "missing binding fails before append");
    manager.fallback.SetVisibility(1);
    owner.SetVisibilityOn(1, 1, f.relations);
    owner.RecordVisibilityLevels(manager);
    check(manager.history.empty(), "fallback comparison precedes name lookup");
}

void queries() {
    Fixture f;
    auto& a = f.p[0];
    auto& b = f.p[1];
    auto& g = f.relations;
    check(g.HasMet(0, 0) && !a.HasMet(0, g) && a.GetMetTurn(0, g) == -1, "self at player layer");
    check(!a.HasMet(-1, g) && a.GetMetTurn(6, g) == -1 && !a.HasMet(1, g), "invalid and unknown");
    f.game.SetCurrentGameTurn(12);
    a.SetHasMet(1, f.contacts);
    check(b.HasMet(0, g) && a.GetMetTurn(1, g) == 12 && a.gossip.at(1).empty() &&
          b.gossip.empty() && f.signals.empty(), "single setter creates one gossip map");
    a.gossip.at(1)[411] = 17;
    f.game.SetCurrentGameTurn(14);
    a.SetHasMet(1, f.contacts);
    check(a.gossip.at(1).at(411) == 17 && b.GetMetTurn(0, g) == 14, "setter preserves gossip and restamps");
    b.OnPlayersMet(0, 1, f.contacts);
    a.OnPlayersMet(0, -1, f.contacts);
    check(b.met_era[0] == -1 && a.met_era[1] == -1, "only first listener with counterpart");
    a.OnPlayersMet(0, 1, f.contacts);
    check(a.met_era[1] == 2 && b.met_era[0] == 3, "record each player's own era");
    a.SetHasMet(3, f.contacts);
    f.processor.players[3].alive = false;
    f.game.InitializeLists();
    check(!a.gossip.contains(3) && a.GetNumMinorsMet(f.contacts) == 1 &&
          f.p[3].GetNumMinorsMet(f.contacts) == 0, "include eliminated minors, omit self");
}

void visibility_levels() {
    Fixture f;
    auto& a = f.p[0];
    auto& c = f.contacts;
    std::vector<std::pair<Int, Int>> changes;
    f.relations.effects.report = [&](Id type, Int player, Int target, Int) {
        check(type == 0x3b09d4be && player == 0 && target == 1, "visibility report payload");
        changes.emplace_back(a.GetVisibilityOn(target), a.GetVisibilitySource(target));
    };
    a.SetVisibilitySource(1, 23);
    a.SetVisibilityOn(1, 5, f.relations);
    a.SetVisibilityOn(1, 4, f.relations);
    a.SetVisibilityOn(1, -2, f.relations);
    check(changes == decltype(changes){{4, 23}, {-2, 23}}, "upper clamp, no lower clamp, report changes only");
    a.AddDynamicVisibility(2, 8, 90);
    a.AddDynamicVisibility(3, 7, 91);
    a.AddDynamicVisibility(1, 8, 92);
    check(a.GetDynamicVisibility(8) == std::vector<Diplomacy::VisibilityAddition>{{2,8,90},{1,8,92}},
          "ordered additions");
    c.sources = {{.index = 8, .tech = true}, {.index = 1, .delegate = true},
                 {.index = 2, .ally = true}};
    a.delegation[1] = true;
    a.RecheckVisibilityOn(1, c);
    check(changes.back() == std::pair{3, 23} && a.GetVisibilitySource(1) == 1,
          "first addition per source, stamp last contributor after report");
    a.RemoveDynamicVisibility(8);
    check(a.DynamicBonuses().size() == 1 && a.GetDynamicVisibility(7) == std::vector<Diplomacy::VisibilityAddition>{{3,7,91}}, "remove all matches");
    f.relations.effects.report = {};
    c.sources = {{.index = 7, .trait = true}};
    a.SetVisibilityOn(3, 2, f.relations);
    f.processor.players[2].alive = false;
    f.game.InitializeLists();
    a.RecheckVisibilityOnAll(c);
    check(a.GetVisibilityOn(0) == 3 && a.GetVisibilityOn(1) == 3 && a.GetVisibilityOn(3) == 2 &&
          a.GetVisibilityOn(2) == 0, "living majors including self");
    c.sources.clear();
    a.RecheckVisibilityOn(1, c);
    check(a.GetVisibilityOn(1) == 0 && a.GetVisibilitySource(1) == -1, "empty collection");
}

void source_activity() {
    Fixture f;
    auto& a = f.p[0];
    auto active = [&](Contact::VisibilitySource source) {
        return a.IsVisibilitySourceActive(1, source, f.contacts);
    };
    a.embassy[1] = true;
    check(!a.HasDelegationAt(1) && a.HasEmbassyAt(1) && active({.index=4, .delegate=true}), "embassy fallback");
    a.embassy[1] = false;
    a.delegation[1] = true;
    check(a.HasDelegationAt(1) && active({.index=4, .delegate=true}), "delegation");
    check(!active({.index=4, .tech=true, .delegate=true}), "tech branch takes precedence");
    f.relations.SetIsAllied(1, 0, 0, 1);
    check(a.HasAllied(1, f.relations) && active({.index=4, .ally=true}), "live alliance");
    f.contacts.spying_level = [](Int from, Int to) { return to - from; };
    check(active({.index=4, .spy=true}) && active({.index=4, .spy=true, .level_required=1}) &&
          !active({.index=4, .spy=true, .level_required=2}), "spy thresholds");
    GameCore::Trade::Manager routes{f.map};
    routes.players[1].war.insert(0);
    routes.cities = {{{0, 1}}, {{1, 2}}};
    routes.cities[1].m_vbConstructedTradingPosts[0] = true;
    f.relations.trade = &routes;
    check(!Contact::HasTradingPostInOpponentCity(routes, 0, 1, true) &&
          Contact::HasTradingPostInOpponentCity(routes, 0, 1, false), "inactive trading post");
    a.AddDynamicVisibility(2, 4, 7);
    check(active({.index=4, .great_person=true}) && active({.index=4, .trade_post_trait=true}) &&
          !active({.index=3, .trade_post_trait=true}), "dynamic and XP1 sources");
    routes.players[1].war.clear();
    check(Contact::HasTradingPostInOpponentCity(routes, 0, 1, true) &&
          !active({.index=4, .trader=true}), "active post without route");
    routes.graph.AddPath({0,1}, {1,2}, {1,2});
    GameCore::Trade::Route activeRoute;
    activeRoute.origin = {0,1};
    activeRoute.destination = {1,2};
    routes.graph.AddRoute({0,1}, {1,2}, activeRoute);
    check(active({.index=4, .trader=true}), "active outgoing route");
}

void complete_movement() {
    Fixture f;
    f.operations.needs_movement_completion = true;
    for (auto source : {ComponentID{PlayerTypes(-1), 3, ComponentID::UNIT}, ComponentID{PlayerTypes(0), UINT32_MAX, ComponentID::UNIT},
                        ComponentID{PlayerTypes(0), 3, ComponentID::CITY}, ComponentID{PlayerTypes(0), 3, ComponentID::UNIT}})
        f.contacts.CompleteMovement(source);
    check(f.lookups == 1 && f.operations.needs_movement_completion, "component validation then lookup");
    f.contacts.CompleteMovement(scout);
    check(f.completed == 1 && f.lookups == 2, "component resolves live mover");
}

void archived_contact() {
    Fixture f;
    // Native-positive-5 starts with an unmet pair. Enter at ViewUnit after the Scout moved.
    f.gameplay.seed = 184651763;
    f.gameplay.calls = 602;
    f.map_random.seed = 4048492502u;
    f.map_random.calls = 345951;
    f.movement.owner = 1;
    f.unit.location = {18, 4};
    f.operations.location = {17,2};
    f.operations.needs_movement_completion = true;
    const auto origin = f.map.GetPlotIndex(17, 2);
    check(!f.p[0].HasMet(1, f.relations) && !f.p[1].HasMet(0, f.relations), "unmet initially");
    f.contacts.ViewUnit(0, &f.unit, f.plot, origin, true, scout);
    check(f.p[0].HasMet(1, f.relations) && f.p[1].HasMet(0, f.relations), "mutual contact");
    check(f.gameplay.seed == 184651763 && f.gameplay.calls == 602 &&
          f.map_random.seed == 4048492502u && f.map_random.calls == 345951, "archived RNG unchanged");
    check(f.sessions.open.size() == 1 && f.sessions.open.front().pending.size() == 1, "one opening statement");
    const auto& session = f.sessions.open.front();
    const auto& s = *session.pending.front();
    check(session.id == 1 && s.type == 3600420322u && s.subtype == 3069842052u, "recorded opening statement");
    check(s.from == 1 && s.to == 0 && s.initiator == 1 && s.hospitality_city == init::invalid &&
          f.completed == 1 && f.events == std::vector<Id>{0x133d411c, 0x892f171c}, "AI starts session after reports");
}

void meeting_order() {
    Fixture f;
    f.config.slots[0].team = f.config.slots[2].team = 3;
    f.game.InitializeLists();
    f.contacts.sources = {{.index=5, .tech=true}};
    for (auto& p : f.p) p.AddDynamicVisibility(2, 5, 7);
    std::vector<Int> order;
    f.relations.effects.report = [&](Id, Int player, Int other, Int) {
        check(f.p[player].gossip.contains(other) && f.relations.HasMet(player, other) == (player == 1),
              "gossip before recheck, symmetric flag between directions");
        order.push_back(player);
    };
    f.contacts.players_met = [&](Int first, Int second) {
        check(first == 0 && second == 1 && f.sessions.HasOpenSession(0,1) &&
              f.p[1].met_era[0] == 3 && f.events.size() == 2, "final signal after session");
        order.push_back(9);
    };
    f.processor.players[2].alive = false;
    for (auto [a,b] : {std::pair{-1,1}, {0,-1}, {1,1}, {0,2}, {2,0}})
        f.contacts.Meet(a, b, f.plot, scout);
    check(f.lookups == 0 && f.events.empty() && order.empty() && f.p[0].gossip.empty(), "rejected meetings");
    f.processor.players[2].alive = true;
    f.contacts.Meet(0, 1, f.plot, scout);
    f.game.SetCurrentGameTurn(20);
    f.contacts.Meet(1, 0, f.plot, scout);
    check(f.p[0].GetMetTurn(1, f.relations) == 1 && order == std::vector<Int>{0,1,9} &&
          f.lookups == 1 && !f.p[2].HasMet(1, f.relations), "pair only, reverse repeat is inert");
    check(f.notices == decltype(f.notices){{0,1,{18,4}}, {1,0,{18,4}}}, "paired notices in argument order");
}

void meeting_branches() {
    Fixture f;
    f.contacts.Meet(4, 0, f.plot, scout);
    check(f.p[4].met[0] && f.events == std::vector<Id>{0x09a285e8} && f.signals.empty() &&
          f.notices.empty() && f.p[0].met_era[4] == -1, "barbarian exits after special event");
    f.events.clear();
    f.contacts.Meet(3, 0, nullptr, vis::no_source);
    f.contacts.Meet(1, 3, nullptr, vis::no_source);
    f.contacts.Meet(0, 5, nullptr, vis::no_source);
    f.contacts.Meet(0, 1, nullptr, vis::no_source);
    check(f.events == std::vector<Id>{0x133d411c,0x08b3bf96,0x133d411c,0x08b3bf96,0x133d411c,0x133d411c}
          && f.signals.size() == 4 && f.notices.empty() && f.sessions.open.empty(), "no plot and exact level checks");
    f.game.generating = true;
    f.config.game_mode = 0x0c67cee3;
    f.contacts.Meet(2, 0, f.plot, vis::no_source);
    check(f.notices.empty() && f.sessions.open.empty() && f.events.back() == 0x892f171c,
          "mixed multiplayer suppresses notices, generation suppresses session");
    f.game.generating = false;
    f.contacts.Meet(1, 2, f.plot, vis::no_source);
    check(f.notices.size() == 2 && f.sessions.open.empty(), "two AI players get notices only");
    Fixture denied;
    denied.sessions.diplomacy_enabled = false;
    denied.contacts.Meet(0, 1, denied.plot, vis::no_source);
    check(denied.sessions.open.empty() && denied.signals.size() == 1 && denied.p[0].met[1],
          "failed session request leaves contact intact");
}

void hospitality() {
    auto s = Contact::FirstMeeting::Create(37, 1, 0);
    check(s.type == 37 && s.from == 1 && s.to == 0 && s.session == UINT32_MAX &&
          s.hospitality_city == init::invalid && s.ai_state == -1, "unbound typed statement");
    Contact::FirstMeeting::SetHospitalityCityLocation(s, {4, 6});
    check(s.hospitality_city == PlotCoord{4, 6}, "hospitality location copied");
    Fixture f;
    f.city(0, 11, {12, 4});
    f.city(0, 7, {24, 4});
    f.city(0, 1, {28, 4});
    auto& c = f.contacts;
    c.owner = [](const auto&) { return 0; };
    c.owning_city = [](const auto&) { return 1u; };
    check(c.FindClosest(0, *f.plot, true, 0)->key.id == 1 &&
          c.FindClosest(0, *f.plot, true, 1)->key.id == 11 &&
          !c.FindClosest(1, *f.plot, false, -1), "owning override, roster tie and absent city");
    c.owning_city = [](const auto&) { return 9u; };
    check(c.FindClosest(0, *f.plot, true, 0)->key.id == 11, "unresolved owning city falls back");
    c.Meet(0, 1, f.plot, vis::no_source);
    check(f.sessions.HasPendingSessionStatements(0, 1, Diplomacy::incoming), "pending invitation");
    const auto& first = *f.sessions.open.front().pending.front();
    check(first.type == 0x411e77e0 && first.hospitality_city == PlotCoord{12,4}, "inclusive threshold");
    Fixture far;
    far.city(1, 2, {25,4});
    far.contacts.Meet(0, 1, far.plot, vis::no_source);
    check(far.sessions.HasPendingSessionStatements(0, 1, Diplomacy::incoming) &&
          far.sessions.open.front().pending.front()->type == 0xd69a0de2, "city beyond threshold");
    Fixture tie;
    tie.city(0, 2, {17,4});
    tie.city(1, 3, {19,4});
    tie.contacts.Meet(1, 0, tie.plot, vis::no_source);
    check(tie.sessions.HasPendingSessionStatements(0, 1, Diplomacy::incoming), "pending tied invitation");
    const auto& second = *tie.sessions.open.front().pending.front();
    check(second.type == 0x6c01793e && second.hospitality_city == PlotCoord{17,4} &&
          second.from == 1 && second.to == 0, "second player wins equal distance even as human");
}

void view_plot() {
    Fixture f;
    auto& c = f.contacts;
    Int owner = -1;
    c.owner = [&](const auto&) { return owner; };
    c.ViewPlot(1, f.plot, 7, false, vis::State::visible, scout);
    owner = 1;
    c.ViewPlot(1, f.plot, 7, false, vis::State::visible, scout);
    owner = 0;
    c.ViewPlot(1, nullptr, -1, false, vis::State::visible, scout);
    c.ViewPlot(1, f.plot, -1, false, vis::State::unknown, scout);
    c.ViewPlot(1, f.plot, 7, false, vis::State::visible, scout);
    check(f.signals.empty(), "null, unknown, unowned, self and unrevealed origin");
    f.visibility.EditVisibility(0).SetGroupRevealed(vis::combined, 7, true);
    c.ViewPlot(1, f.plot, 7, true, vis::State::revealed, scout);
    c.ViewPlot(2, f.plot, -1, false, vis::State::revealed, scout);
    owner = 3;
    c.ViewPlot(2, f.plot, 8, false, vis::State::visible, scout);
    check(f.signals == decltype(f.signals){{0,1},{0,2},{2,3}} && f.sources.at(2) == scout &&
          std::get<2>(f.notices.at(0)) == f.plot->location, "owner order, source and viewed location");
}

void view_unit() {
    Fixture f;
    auto& c = f.contacts;
    f.movement.owner = 0;
    c.ViewUnit(1, nullptr, f.plot, -1, false, scout);
    c.ViewUnit(1, &f.unit, f.plot, 8, true, scout);
    check(f.signals.empty(), "no unit or unrevealed origin");
    f.visibility.EditVisibility(0).SetGroupRevealed(vis::combined, 8, true);
    c.ViewUnit(1, &f.unit, f.plot, 8, false, scout);
    c.ViewUnit(2, &f.unit, f.plot, -1, true, scout);
    check(f.signals == decltype(f.signals){{0,1},{0,2}} && f.sources.at(0) == scout &&
          f.sources.at(2) == vis::no_source && std::get<2>(f.notices.at(0)) == PlotCoord{8,0} &&
          std::get<2>(f.notices.at(2)) == f.plot->location, "human owner changes location or discards source");
}

void unit_moved() {
    Fixture f;
    auto& c = f.contacts;
    f.movement.owner = 0;
    for (Int i : {0,1,2,3}) f.visibility.EditVisibility(i).SetGroupVisibilityCount(vis::combined, f.plot->index, 1);
    c.UnitMoved(f.unit, f.plot->location);
    f.unit.location = f.plot->location;
    c.UnitMoved(f.unit, init::invalid);
    check(f.events.empty(), "invalid current location and AI viewers of a human");
    f.config.slots[1].SetAsHuman();
    c.UnitMoved(f.unit, init::invalid);
    check(f.signals == decltype(f.signals){{1,0}} && f.sources.at(0) == vis::no_source, "human sees human");
    f.config.slots[1].SetAsAI();
    f.movement.owner = 3;
    f.movement.hidden_visibility = true;
    c.UnitMoved(f.unit, {2,1});
    c.UnitMoved(f.unit, {2,1});
    check(f.signals == decltype(f.signals){{1,0},{0,3},{2,3},{1,3}},
          "AI movement uses plot sight and living order, skips prior contacts");
}
} // namespace

int main() {
    try {
        visibility_row();
        visibility_history();
        visibility_names();
        record_visibility();
        queries();
        visibility_levels();
        source_activity();
        complete_movement();
        archived_contact();
        meeting_order();
        meeting_branches();
        hospitality();
        view_plot();
        view_unit();
        unit_moved();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

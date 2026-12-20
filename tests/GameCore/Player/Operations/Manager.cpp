#include "GameCore/AI/ValueManager.hpp"
#include "Serialization/Stream.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Processor.hpp"

#include <iostream>
#include <type_traits>
#include <sstream>
#include <stdexcept>
#include <string_view>

namespace {
using namespace Simulation::PlayerOperations;
using enum Operation;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct TestHandler : GameCore::Player::Operations::BaseHandler {
    using GameCore::Player::Operations::BaseHandler::BaseHandler;
    bool CanStart(bool visible, Parameters* results) const override {
        if (results) (*results)[5] = Hash(player);
        return visible;
    }
};

Factory make(Operation type) {
    return [type] { return std::make_unique<TestHandler>(type); };
}

void observer_factory() {
    using namespace GameCore::Player::Operations;
    std::unique_ptr<BaseHandler> owner(StartObserverMode::Create());
    auto* handler = dynamic_cast<StartObserverMode*>(owner.get());
    check(handler && handler->GetType() == start_observer_mode && handler->player == -1,
          "fresh observer factory");
    GameCore::AI::ValueManager defs{};
    std::stringstream bytes("unused");
    Serialization::IStream input{bytes, defs, {}};
    Serialization::OStream output{bytes, defs, {}};
    check(handler->Write(output) && handler->Read(input) && bytes.tellg() == 0 &&
          bytes.tellp() == 0 && bytes.str() == "unused", "no observer payload");
    bool rejected = false;
    try { handler->Start(); } catch (const std::logic_error&) { rejected = true; }
    check(rejected, "unbound factory cannot start");
    auto lifetime = std::make_shared<int>(1);
    handler->set_observer = [lifetime](Id) {};
    owner.reset();
    check(lifetime.use_count() == 1, "observer base deletion releases callback");
}

void registration() {
    GameCore::Player::Operations::Manager r;
    r.RegisterName(nullptr);
    r.RegisterHandler(nullptr, {});
    r.RegisterHandler("", {});
    check(r.names.empty() && r.handlers.empty(), "null and empty names");
    r.RegisterName("RESEARCH");
    const auto* first = r.GetKeyName(Hash(research));
    check(first && std::string_view(first) == "RESEARCH", "registered name");
    r.RegisterName("RESEARCH");
    check(r.GetKeyName(Hash(research)) == first, "name retained");
    r.RegisterHandler(Operation(33), make(research));
    check(!r.GetKeyName(33) && r.CreateHandler(Operation(33))->type == research, "hash only");
    r.RegisterHandler(Operation(33), make(progress_civic));
    check(r.CreateHandler(Operation(33))->type == progress_civic, "replace anonymous factory");
    r.RegisterHandler(start_observer_mode, make(research));
    r.RegisterHandler("BRIBE_CLAN", make(execute_script));
    check(r.CreateHandler(bribe_clan)->type == execute_script, "named factory");
    auto copied = r.handlers.at(bribe_clan);
    GameCore::Player::Operations::HandlerEntry assigned;
    check(assigned.name.empty() && !assigned.factory, "empty handler entry");
    check(&(assigned = copied) == &assigned, "assignment returns destination");
    r.Initialize({make(execute_script), make(start_observer_mode), make(hire_clan),
                  make(bribe_clan), make(ransom_clan), make(incite_clan)});
    check(copied.type == bribe_clan && copied.name == "BRIBE_CLAN" &&
          copied.factory()->type == execute_script, "copy retains original type, name and creator");
    copied.name.clear();
    check(assigned.type == bribe_clan && assigned.name == "BRIBE_CLAN" &&
          assigned.factory()->GetType() == execute_script, "independent name and creator after assignment");
    r.Uninitialize();
    check(r.handlers.at(start_observer_mode).name.empty() &&
          r.handlers.at(bribe_clan).name == "BRIBE_CLAN", "replacement retains original entry name");
    check(r.names.size() == 31 && r.handlers.size() == 7 && !r.GetKeyName(Hash(submit_turn)) &&
          r.GetKeyName(Hash(name_corporation)) && !r.CreateHandler(research), "stock registrations");
    check(std::string_view(r.GetSafeKeyName(Hash(name_corporation))) == "NAME_CORPORATION" &&
          std::string_view(r.GetSafeKeyName(0xdeadbeefu)) == "Unknown",
          "GetSafeKeyName returns registered name or Unknown");
    for (auto type : {execute_script, start_observer_mode, hire_clan, bribe_clan, ransom_clan, incite_clan}) {
        auto handler = r.CreateHandler(type);
        check(handler && handler->type == type && handler->player == -1, "stock factory binding");
    }
    r.Initialize();
    check(r.handlers.size() == 7 && r.CreateHandler(Operation(33)), "reinitialize preserves custom entries");
    bool missing = false;
    try { (void)r.CreateHandler(hire_clan); } catch (const std::logic_error&) { missing = true; }
    check(missing, "unbound factory cannot fall through");
}

void handler_creation() {
    GameCore::Player::Operations::Request q;
    check(Hash(q.type) == 0xffffffff && q.mode == 2 && q.parameters.empty(), "request defaults");
    TestHandler blank;
    check(Hash(blank.GetType()) == 0xffffffff && blank.player == -1 && blank.parameters.empty(),
          "base default sentinels and empty map");
    Parameters input{{7, Array{1, 2}, "units"}};
    blank.Initialize(4, input);
    input.clear();
    blank.Start();
    std::stringstream state("unchanged");
    check(blank.Write(state) && blank.Read(state) && state.str() == "unchanged" &&
          state.tellg() == 0 && state.tellp() == 0 && blank.player == 4 &&
          std::get<Array>(blank.parameters.at(7)) == Array{1, 2}, "copied map and empty base hooks");
    TestHandler handler(incite_clan);
    check(!handler.CanBeInterrupted() && handler.Deactivate(), "default lifecycle");
    q.parameters[1] = 2u;
    check(!handler.MakeRequest(1, {}, nullptr) && handler.MakeRequest(2, {}, &q) &&
          q.type == incite_clan && q.parameters.size() == 1, "base request only sets type");
    handler.Initialize(7, q);
    check(handler.player == 7 && handler.parameters == q.parameters, "initialize parameter copy");
    GameCore::Player::Operations::Manager r;
    check(!r.CreateHandler(3, q), "missing handler");
    r.RegisterHandler(incite_clan, make(incite_clan));
    auto second = r.CreateHandler(3, q);
    q.parameters.clear();
    check(second->player == 3 && second->parameters == handler.parameters, "independent copies");
}
struct Reports : Effects {
    std::string events;
    Id id = -1;
    Hash type = 0;
    void ReportOperation(Id player, Hash operation) override {
        events += "report ";
        id = player;
        type = operation;
    }
    void UpdateEndTurnBlockingState(Id player) override {
        check(id == player, "blocking after report for same player");
        events += "block ";
    }
};

void handler_gate() {
    TestHandler handler(incite_clan);
    handler.player = 14;
    Parameters output;
    check(!Manager::CanStart(nullptr, true, &output) && output.empty(), "null handler");
    check(!Manager::CanStart(&handler, false, &output) && std::get<Hash>(output.at(5)) == 14,
          "handler receives result map even on rejection");
    check(Manager::CanStart(&handler, true), "handler receives visibility flag");
}

void request_gate() {
    Reports reports;
    GameCore::Player::Operations::Manager registry;
    registry.Initialize();
    Manager manager{registry, reports, 7, true, false, true, false};
    GameCore::Player::Operations::Request request;
    for (const auto& [hash, name] : registry.names) {
        request.type = Operation(hash);
        const bool allowed = request.type == declare_war || request.type == make_peace ||
                             request.type == execute_script || request.type == start_observer_mode;
        check(manager.CanStart(request, false) == allowed && manager.CanStart(request, true),
              "strategic hash list");
    }
    for (auto type : {resolution_selection, discussion_vote, submit_turn, Operation(77)}) {
        request.type = type;
        check(manager.CanStart(request, false), "request gate does not validate parameters or registration");
    }
    manager.turn_active = false;
    check(!manager.CanStart(request, false) && manager.CanStart(request, true), "inactive turn");
    manager.turn_active = true;
    manager.paused = true;
    check(!manager.CanStart(request, false), "paused human");
    manager.human = false;
    check(manager.CanStart(request, false), "paused AI");
}

void builtins() {
    Reports reports;
    GameCore::Player::Operations::Manager registry;
    Manager manager{registry, reports, 0, true, true, false, false};
    const Hash districts[]{0xcdef, 0xaabb};
    manager.districts = districts;
    GameCore::Player::Operations::Request q;
    q.parameters[31] = 22u;
    check(!manager.MakeRequest(Operation(123), {}, q) && Hash(q.type) == 0xffffffff,
          "unrecognized type leaves request intact");
    const std::map<Operation, std::vector<Hash>> cases{
        {declare_war, {Key::player_one, Key::player_two}},
        {make_peace, {Key::player_one, Key::player_two}}, {unlock_policies, {}},
        {give_influence_token, {Key::player_one}}, {levy_military, {Key::player_one}},
        {return_levied_military, {Key::player_one}}, {choose_artifact_player, {Key::player_one}},
        {set_escape_route, {Key::district}}, {recruit_great_person, {Key::individual}},
        {reject_great_person, {Key::individual}}, {patronize_great_person, {Key::individual, Key::yield}},
        {appoint_governor, {Key::governor}}, {assign_governor, {Key::governor}},
        {promote_governor, {Key::governor}}, {commemorate, {Key::commemoration}},
        {compliment_pride_moment, {Key::moment}}, {accept_emergency, {Key::emergency, Key::other_player}},
        {reject_emergency, {Key::emergency, Key::other_player}},
        {move_great_work, {Key::player_one, Key::city_src, Key::city_dest, Key::great_work,
                           Key::building_dest, Key::slot}},
        {name_corporation, {Key::player_one, Key::resource, Key::corporation_name}},
        {resolution_selection, {Key::resolution, Key::selection, Key::option}},
        {resolution_vote, {Key::votes, Key::resolution, Key::selection, Key::option}},
        {discussion_selection, {Key::discussion, Key::other_player}},
        {discussion_vote, {Key::player_one, Key::player_two, Key::votes}},
        {indicate_desire, {Key::flags}}, {looked_at_available, {}}, {submit_turn, {}}
    };
    for (const auto& [type, keys] : cases) {
        Parameters params;
        for (auto key : keys) params[key] = 1u;
        for (auto key : keys) {
            auto missing = params;
            missing.erase(key);
            auto old = q.parameters;
            check(!manager.MakeRequest(type, missing, q) && q.type == type && q.parameters == old,
                  "required key and partial write");
        }
        check(manager.MakeRequest(type, params, q) && q.type == type && q.parameters == params, "keys");
        params[Key::insert_mode] = 99u;
        const bool bypass = type == declare_war || type == make_peace || type == unlock_policies;
        check(manager.MakeRequest(type, params, q) == bypass && q.mode == 2, "insert mode bypass list");
    }
    check(!manager.MakeRequest(set_escape_route, {{Key::district, 2u}}, q) &&
          manager.MakeRequest(set_escape_route, {{Key::district, districts[0]}}, q), "district lookup");
}

struct TraceHandler : GameCore::Player::Operations::BaseHandler {
    Reports& reports;
    bool& allow;

    TraceHandler(Reports& reports, bool& allow) : GameCore::Player::Operations::BaseHandler(bribe_clan), reports(reports), allow(allow) {
        reports.events += "create ";
    }
    ~TraceHandler() override { reports.events += "destroy "; }
    bool MakeRequest(Id id, const Parameters& params, GameCore::Player::Operations::Request* out) const override {
        check(player == -1 && id == 4, "raw factory used to make request");
        reports.events += "make ";
        if (!GameCore::Player::Operations::BaseHandler::MakeRequest(id, params, out) || params.empty()) return false;
        out->parameters = params;
        return true;
    }
    bool CanStart(bool visible_only, Parameters* results) const override {
        check(player == 4 && parameters.contains(Key::insert_mode), "initialized from owned request");
        reports.events += visible_only ? "preview " : "check ";
        if (results) (*results)[5] = 7u;
        return allow;
    }
    void Start() override { reports.events += "start "; }
};

void handler_dispatch() {
    static_assert(std::is_abstract_v<GameCore::Player::Operations::BaseHandler>);
    GameCore::Player::Operations::Manager registry;
    Reports reports;
    bool allow = true;
    auto factory = [&] { return std::make_unique<TraceHandler>(reports, allow); };
    registry.RegisterHandler(research, factory);
    registry.RegisterHandler(bribe_clan, factory);
    Manager manager{registry, reports, 4, false, false, true, true};
    Parameters params{{Key::insert_mode, 123u}}, output;
    check(!manager.CanStart(research, {}, false, &output) &&
          reports.events == "create make destroy " && output.empty(), "rejected request stops dispatch");
    reports.events.clear();
    check(manager.CanStart(research, params, true, &output) && std::get<Hash>(output.at(5)) == 7 &&
          reports.events == "create make destroy create preview destroy ", "new initialized preview handler");
    GameCore::Player::Operations::Request q;
    check(manager.MakeRequest(research, params, q) && q.type == bribe_clan && q.parameters == params &&
          manager.CanStart(research, params, false) && !manager.CanStart(q, false),
          "handler overrides builtin validation, mode parsing and turn restrictions");
    reports.events.clear();
    manager.Process(q);
    check(reports.events == "create check start report block destroy " && reports.id == 4 &&
          reports.type == Hash(bribe_clan), "factory overrides gates and lives through blocking");
    reports.events.clear();
    allow = false;
    manager.Process(q);
    check(reports.events == "create check destroy ", "failed check destroys without starting");
    reports.events.clear();
    manager.player = 64;
    manager.Process(q);
    check(reports.events.empty(), "bounds precede factory");
    manager.player = 63;
    manager.turn_active = manager.strategic_commands = true;
    manager.paused = false;
    registry.RegisterHandler(submit_turn, []() -> Handler { return {}; });
    check(manager.CanStart(submit_turn, {}, false), "factory returning null takes builtin path");
    q.type = accept_emergency;
    manager.Process(q);
    check(reports.id == 63 && reports.events == "report block ", "last valid player");
}

struct Fixture {
    GameCore::Player::Operations::Manager registry;
    Reports reports;
    Manager manager{registry, reports, 0, true, true, true, false};

    Fixture() { registry.Initialize(); }

    void process(Operation type, const Parameters& params = {}) {
        reports.events.clear();
        GameCore::Player::Operations::Request request;
        check(manager.MakeRequest(type, params, request), "build builtin request");
        manager.Process(request);
        check(reports.type == Hash(type) && reports.events.ends_with("report block "), "report and block");
    }
};

void choices() {
    Fixture f;
    auto& m = f.manager;
    GameCore::Game::Techs techs;
    techs.definitions = {{25}, {35}, {10}};
    Simulation::Test::SetResearchNodes(techs, {{0}, {1}, {2, false}});
    GameCore::Player::Techs science(techs);
    GameCore::Game::Culture civics;
    civics.definitions = {{20}, {30}, {40}};
    Simulation::Test::SetResearchNodes(civics, {{0}, {1}, {2, false}});
    GameCore::Player::Culture culture(civics);
    const Hash tech_hashes[]{0x91234567, 0xaabb, 0xcccc}, civic_hashes[]{0x789a, 0xfeed, 0xbeef};
    m.technologies.emplace(techs, science, tech_hashes);
    m.culture.emplace(civics, culture, civic_hashes);
    std::vector<Id> changed;
    m.technologies->report = [&](Simulation::Research::Report event, Id id) {
        changed.push_back(event == Simulation::Research::Report::queue_changed ? -1 : id);
    };
    m.culture->report = [&](Simulation::Civics::Report event, Id id) {
        changed.push_back(event == Simulation::Civics::Report::queue_changed ? -1 : id);
    };
    for (auto type : {research, progress_civic}) {
        changed.clear();
        const bool tech = type == research;
        const auto param = tech ? Key::tech : Key::civic;
        const auto* hashes = tech ? tech_hashes : civic_hashes;
        auto& queue = tech ? science.queue : culture.queue;
        GameCore::Player::Operations::Request q;
        check(!m.MakeRequest(type, {}, q) && q.type == type &&
              !m.MakeRequest(type, {{param, 3u}}, q) &&
              !m.MakeRequest(type, {{param, Array{1, 99, 2}}}, q) &&
              !m.MakeRequest(type, {{param, std::vector<std::uint8_t>{1}}}, q) &&
              !m.MakeRequest(type, {{param, hashes[0]}, {Key::insert_mode, 0u}}, q),
              "definition validation before queueing");
        Parameters params{{param, Array{1, hashes[0]}}};
        check(m.MakeRequest(type, params, q) && q.parameters == params && q.mode == 2,
              "mixed hash and index queue, default append");
        params.clear();
        m.strategic_commands = false;
        f.reports.events.clear();
        m.Process(q);
        check(f.reports.events.empty() && queue.empty(), "turn checked at execution");
        m.strategic_commands = true;
        m.Process(q);
        check(queue == std::vector<Id>{1, 0}, "owned queue");
        f.process(type, {{param, hashes[0]}, {Key::insert_mode, 0x39d9fbb1u}});
        check(queue == std::vector<Id>{0, 1}, "scalar prepend");
        f.process(type, {{param, 2u}, {Key::insert_mode, 0x97fea5c6u}});
        check(queue == std::vector<Id>{0, 1} && changed == std::vector<Id>{1, -1, 0, -1},
              "array and scalar queue reports, inactive scalar ignored after dispatch");
        f.process(type, {{param, Array{2, 2}}, {Key::insert_mode, 0x97fea5c6u}});
        check(queue == std::vector<Id>{2, 2}, "array setter keeps inactive duplicates");
        f.process(type, {{param, Array{}}, {Key::insert_mode, 0x97fea5c6u}});
        check(queue.empty(), "typed empty queue clears");
        f.process(type, {{param, hashes[1]}});
        q.parameters.clear();
        f.reports.events.clear();
        m.Process(q);
        q.parameters[param] = std::vector<std::uint8_t>{0};
        m.Process(q);
        check(queue == std::vector<Id>{1} && f.reports.events == "report block report block ",
              "missing or wrong-width raw parameter still reports");
    }
    science.DoResearch(techs, 3 * 256);
    culture.DoCulture(civics, 4 * 256);
    check(science.progress_q8[1] == 3 * 256 && culture.progress_q8[1] == 4 * 256,
          "research and culture consume the chosen targets");
    GameCore::Player::Treasury treasury(0);
    treasury.SetGoldBalance(25 * 256);
    Unlock unlock{12, false, &treasury, [&](Id player) {
        check(!player && culture.completed_this_turn && treasury.GetGoldBalance() == 13 * 256,
              "policy unlock paid before civic notification");
        f.reports.events += "unlock ";
    }};
    m.unlock = &unlock;
    f.process(unlock_policies);
    check(f.reports.events == "unlock report block ", "policy unlock order");
}

void congress_commands() {
    Fixture f;
    Simulation::World::Congress world;
    GameCore::Congress::Manager game;
    world.manager = &game;
    Id considered = -1, completed = -1;
    Congress state{world, 20, considered, completed};
    f.manager.congress = &state;
    f.manager.strategic_commands = false;
    game.players[0].id = 0;
    game.players[0].favor = 60;
    game.discussion_definitions = {{2, 10000}};
    f.process(discussion_selection, {{Key::other_player, 1u}, {Key::discussion, 2u}});
    check(game.discussions.size() == 1, "discussion proposal");
    game.segment = Simulation::World::Congress::regular;
    f.process(discussion_vote, {{Key::player_one, 0u}, {Key::player_two, 1u}, {Key::votes, Hash(-2)}});
    check(game.discussions[0].votes[0] == -2 && game.players[0].favor == 50, "signed discussion vote");
    f.process(discussion_vote, {{Key::player_one, 1u}, {Key::player_two, 0u}, {Key::votes, 2u}});
    check(game.players[0].favor == 50, "missing discussion");
    game.definitions = {{3, 0x81234567}};
    game.resolutions.emplace_back(3);
    Hash target = 0x971e421c;
    state.target_kind = [&](Id id) { check(id == 3, "resolution lookup"); return target; };
    state.decide = [&](Id id, Id resolution, Hash kind, Id selection, Id option) {
        check(id == 0 && resolution == 3 && kind == target && selection == 7 && option == 2 &&
              game.resolutions.front().votes[0] == 2 && game.players[0].favor == 40,
              "votes precede decision");
        f.reports.events += "decision ";
    };
    Parameters params{{Key::resolution, 3u}, {Key::selection, 7u}, {Key::option, 2u}, {Key::votes, 2u}};
    f.process(resolution_vote, params);
    check(f.reports.events == "decision report block ", "vote and selection");
    f.process(resolution_selection, params);
    check(f.reports.events == "decision report block ", "selection alone");
    target = 0;
    f.process(resolution_selection, params);
    check(f.reports.events == "report block ", "unknown target skips decision");
    bool desire = false;
    state.change_desire = [&](bool flag) { desire = flag; };
    f.process(indicate_desire, {{Key::flags, 1u}});
    f.process(looked_at_available);
    check(desire && considered == 20 && completed == -1, "desire and considered turn");
    state.current_turn = 21;
    f.process(submit_turn);
    check(completed == 21, "submitted turn");
}

void congress_messages() {
    Fixture f;
    Simulation::World::Congress world;
    GameCore::Congress::Manager game;
    world.manager = &game;
    game.segment = Simulation::World::Congress::regular;
    game.current_turn = 121;
    game.alive_majors = {0, 2};
    for (auto id : game.alive_majors) game.players[id].id = id;
    auto& p = game.players[0];
    p.favor = 60;
    Congress state{world, game.current_turn, p.last_considered, p.completed_turn};
    f.manager.congress = &state;
    f.manager.strategic_commands = false;
    constexpr Hash hash = 0x81234567;
    game.definitions = {{2, hash}};
    auto& r = game.resolutions.emplace_back(2);
    r.target->FindResolutionOptions(game);
    GameCore::Phase::Processor turns;
    GameCore::Cache::Player::Instance active{turns, 0, true};
    const GameCore::Cache::Player::Instance* players[]{&active};
    Simulation::Messages::Manager delivery;
    delivery.Initialize();
    delivery.BindPlayerOperations([&](Id owner) { return owner == 0 ? &f.manager : nullptr; });
    GameCore::Cache::Player::Manager cache{players, [&](const GameCore::Messages::PlayerOperation& message) {
        delivery.QueueMessage(0, Simulation::Messages::Encode(message));
    }};
    const auto send = [&](Operation operation, Hash position, Hash option, Hash count) {
        RequestPlayerOperation(cache, f.manager, operation, {
            {Key::resolution, hash}, {Key::selection, position}, {Key::option, option}, {Key::votes, count}
        });
    };
    const auto choice = [&] {
        GameCore::Congress::ResolutionTarget::Indices indices;
        r.target->GetChosenTargetIndices(indices, &game);
        return indices[0];
    };
    send(resolution_vote, 1, 2, 2);
    check(!r.votes[0] && r.options[0] == -1 && choice() == UINT32_MAX && p.favor == 60,
          "queuing does not vote");
    delivery.ProcessMessages();
    check(r.votes[0] == 2 && r.options[0] == 2 && choice() == 2 && p.favor == 50 &&
          f.reports.events == "report block ", "position one selects player two after favor charge");
    send(resolution_vote, 2, 1, 3);
    delivery.ProcessMessages();
    check(r.votes[0] == 3 && r.options[0] == 2 && choice() == 2 && p.favor == 20,
          "invalid position leaves the replacement vote and charge intact");
    game.segment = Simulation::World::Congress::special;
    send(resolution_vote, 0, 1, 2);
    delivery.ProcessMessages();
    check(r.votes[0] == 3 && r.options[0] == 1 && choice() == 0 && p.favor == 20,
          "rejected vote still submits the target and option");
    game.segment = Simulation::World::Congress::regular;
    send(resolution_selection, 1, 2, 0);
    delivery.ProcessMessages();
    check(r.votes[0] == 3 && r.options[0] == 2 && choice() == 2 && p.favor == 20,
          "selection alone replaces the decision without spending");
    f.process(resolution_selection, {{Key::resolution, 99u}, {Key::selection, 0u}, {Key::option, 1u}});
    check(r.options[0] == 2 && choice() == 2, "missing live definition skips selection");
    game.OnPhaseEnded();
    check(r.winner == 0 && r.target->GetFinalTargetIndex() == 2 && r.GetSelectedOption() == 2 &&
          r.votes[2] == 1 && r.options[2] == 1, "closing tallies submitted and defaulted choices");
}

void external_calls() {
    Fixture f;
    auto& c = f.manager.calls;
    c.valid_player = [](Id id) { return id == 1 || id == 2; };
    std::string events;
    c.declare_war = [&](Id a, Id b, Hash type, bool x, bool y, bool z) {
        check(a == 1 && b == 2 && type == 0x4396d725 && !x && !y && !z, "war arguments");
        events += "war ";
    };
    c.make_peace = [&](Id a, Id b, bool x) {
        check(a == 1 && b == 2 && !x, "peace arguments");
        events += "peace ";
    };
    for (auto type : {declare_war, make_peace}) {
        f.process(type, {{Key::player_one, 1u}, {Key::player_two, 1u}});
        f.process(type, {{Key::player_one, 0u}, {Key::player_two, 2u}});
        f.process(type, {{Key::player_one, 1u}, {Key::player_two, 2u}});
    }
    c.levy = [&](Id id) { if (id == 2) events += "levy "; };
    c.return_levied = [&](Id id) { if (id == 2) events += "return "; };
    c.give_token = [&](Id id) { if (id == 2) events += "give "; };
    for (auto type : {levy_military, return_levied_military, give_influence_token})
        f.process(type, {{Key::player_one, 2u}});
    c.name_corporation = [&](Id player, Id resource, std::string_view name) {
        check(player == 0 && resource == 6 && name == "Tea", "name belongs to acting player");
        events += "name ";
    };
    f.process(name_corporation, {{Key::player_one, 2u}, {Key::resource, 6u}, {Key::corporation_name, "Tea"}});
    check(events == "war peace levy return give name ", "external calls");
    for (auto type : {accept_emergency, reject_emergency})
        f.process(type, {{Key::emergency, 1u}, {Key::other_player, 7u}});
    const Hash districts[]{0x9876};
    f.manager.districts = districts;
    Id next = -1, known = -1;
    c.next_escape_route = [&] { return &next; };
    c.find_escape_route = [&](Hash id) { return id == 5 ? &known : nullptr; };
    c.resolve_escape = [&](Id& route) {
        check(route == 0, "route write precedes escape");
        ++route;
    };
    f.process(set_escape_route, {{Key::district, 0u}, {Key::unit, 6u}});
    check(next == -1 && known == -1, "missing explicit unit has no fallback");
    f.process(set_escape_route, {{Key::district, 0u}, {Key::unit, 5u}});
    f.process(set_escape_route, {{Key::district, 0u}});
    check(next == 1 && known == 1, "explicit and implicit escape routes");
    GameCore::Player::Operations::Request raw;
    f.reports.events.clear();
    f.manager.Process(raw);
    check(f.reports.events == "report block " && f.reports.type == Hash(-1), "raw unknown falls through");
}

void works_and_artifacts() {
    Fixture f;
    GameCore::Unit::Archaeology units[]{{3, 15, 5, 6, 19, true}, {4, 15, 7, -1, -1, false}, {5, 16, 5, -1, -1, false}};
    auto& trace = f.reports.events;
    Artifacts a{
        [&] { return &units[0]; },
        [&](Id work, Id owner) { check(work == 19 && owner == 2, "attribution"); trace += "owner "; },
        [&](GameCore::Unit::Archaeology& actor) {
            check(!actor.choosing && actor.artifact == 6 && actor.work == 19, "add before clearing");
            trace += "add ";
        },
        [&](Hash id) {
            check(id == 3 && units[0].artifact == -1 && units[0].work == -1, "clear before report");
            trace += "chosen ";
        },
        [](Hash city, Id type) { check(city == 15 && type == 5, "home"); return -1; },
        [&](const auto& visit) { for (const auto& unit : units) visit(unit); },
        [&](Hash unit, Id arg) { check(!arg, "removal argument"); trace += std::to_string(unit); },
        [&](Hash unit) { trace += "-" + std::to_string(unit) + " "; }
    };
    f.manager.artifacts = &a;
    f.process(choose_artifact_player, {{Key::player_one, 2u}});
    check(trace == "owner add chosen 3-3 4-4 report block ", "full building scans units in home city");
    WorkCity first{}, second{};
    first.remove = [&](Id work) { check(work == 5, "source"); trace += "remove5 "; return 1; };
    second.at = [&](Id building, Id slot) { check(building == 9 && slot == 4, "lookup"); return 7; };
    second.remove = [&](Id work) { check(work == 7, "swap"); trace += "remove7 "; return 4; };
    first.add = [&](Id work, Id building, Id slot) {
        check(work == 7 && building == 8 && slot == 1, "swap into vacated slot");
        trace += "add7 ";
    };
    second.add = [&](Id work, Id building, Id slot) {
        check(work == 5 && building == 9 && slot == 4, "destination");
        trace += "add5 ";
    };
    Works works{
        [&](Id owner, Hash city) {
            check(owner == 3, "city owner");
            return city == 11 ? &first : &second;
        },
        [](Id work) { return work + 10; },
        [&](WorkCity& city, Id type) {
            check(&city == &first, "source signal");
            trace += "src" + std::to_string(type) + " ";
        },
        [&](WorkCity& city, Id type) {
            check(&city == &second, "destination signal");
            trace += "dst" + std::to_string(type) + " ";
        },
        [&](WorkCity& from, WorkCity& to, Id work, Id building) {
            check((work == 7 && &from == &second && &to == &first && building == 8) ||
                  (work == 5 && &from == &first && &to == &second && building == 9), "move report");
            trace += "moved ";
        }
    };
    f.manager.works = &works;
    f.process(move_great_work, {{Key::player_one, 3u}, {Key::city_src, 11u}, {Key::city_dest, 12u},
                                {Key::great_work, 5u}, {Key::building_src, 8u},
                                {Key::building_dest, 9u}, {Key::slot, 4u}});
    check(trace == "remove5 src17 dst17 remove7 add7 moved src15 dst15 add5 moved report block ",
          "swap signals and reports");
}

void appointments() {
    Fixture f;
    GameCore::Player::CulturalIdentity player{0};
    Simulation::Identity::Context world{};
    Simulation::Governors::Rules rules;
    rules.governors.resize(1);
    rules.governors[0].promotions = {0, 1};
    rules.promotions.resize(2);
    rules.promotions[0].base = true;
    rules.promotions[1].prerequisites = {0};
    GameCore::Player::Governors governors{player, world, rules};
    f.manager.governors = &governors;
    governors.points = 2;
    f.process(appoint_governor, {{Key::governor, 0u}});
    f.process(appoint_governor, {{Key::governor, 0u}});
    check(governors.instances.size() == 1 && governors.GetGovernorPointsSpent() == 1, "single appointment");
    f.process(promote_governor, {{Key::governor, 0u}, {Key::promotion, 1u}});
    f.process(assign_governor, {{Key::governor, 0u}, {Key::player_one, 0u}, {Key::city_dest, 123u}});
    check(governors.GetGovernor(0)->HasPromotion(1) &&
          governors.GetGovernor(0)->assigned == Simulation::Governors::unassigned,
          "valid promotion and invalid city");
    GameCore::Game::GreatPeople people;
    people.classes.resize(1);
    people.present = {{0, 0, 0, 0, 10}};
    people.individuals = {{0, 0}};
    Simulation::GreatPeople::Player owner{.id = 0, .alive = true, .can_earn_great_people = true,
                                    .has_spawn_location = [](Id) { return true; }};
    GameCore::Player::GreatPeoplePoints points(people, &owner);
    f.manager.people = &people;
    f.manager.points = &points;
    points.SetPointsTotal(0, 10 * 256);
    people.grant_person = [&](auto&, Id id) { check(id == 0, "grant owner"); return true; };
    f.process(recruit_great_person, {{Key::individual, 0u}});
    check(points.GetPointsTotal(0) == 0, "recruitment debit");
    people.alive = {&points};
    points.SetPointsTotal(0, 10 * 256);
    f.process(reject_great_person, {{Key::individual, 0u}});
    check(people.rejections.size() == 1 && points.GetPointsTotal(0) == 8 * 256, "rejection debit");
}

} // namespace

int main() {
    try {
        observer_factory();
        registration();
        handler_creation();
        handler_gate();
        request_gate();
        builtins();
        handler_dispatch();
        choices();
        congress_commands();
        congress_messages();
        external_calls();
        works_and_artifacts();
        appointments();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}


// XP2 test 0x2b562f0 Manager::toString
// XP2 test 0x2b567e0 Manager::GetKeyNameOrNumber


// XP2 test 0x2c12520 Archaeology::toString

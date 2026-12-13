#include "c6/player_operations.hpp"
#include "c6/city_operation_requests.hpp"
#include "c6/civics.hpp"
#include "c6/congress.hpp"
#include "c6/governors.hpp"
#include "c6/great_people.hpp"
#include "c6/messages.hpp"
#include "c6/player_operation_requests.hpp"
#include "c6/treasury.hpp"
#include "c6/turn.hpp"

#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {
using namespace c6::player_operations;
using enum Operation;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct TestHandler : BaseHandler {
    using BaseHandler::BaseHandler;
    bool CanStart(bool visible, Parameters* results) const override {
        if (results) (*results)[5] = Hash(player);
        return visible;
    }
    void Start() override {}
};

Factory make(Operation type) {
    return [type] { return std::make_unique<TestHandler>(type); };
}

void registration() {
    Registry r;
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
    r.Initialize({make(execute_script), make(start_observer_mode), make(hire_clan),
                  make(bribe_clan), make(ransom_clan), make(incite_clan)});
    check(r.handlers.at(start_observer_mode).name.empty() &&
          r.handlers.at(bribe_clan).name == "BRIBE_CLAN", "replacement retains original entry name");
    check(r.names.size() == 31 && r.handlers.size() == 7 && !r.GetKeyName(Hash(submit_turn)) &&
          r.GetKeyName(Hash(name_corporation)) && !r.CreateHandler(research), "stock registrations");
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
    Request q;
    check(Hash(q.type) == 0xffffffff && q.mode == 2 && q.parameters.empty(), "request defaults");
    TestHandler handler(incite_clan);
    q.parameters[1] = 2u;
    check(!handler.MakeRequest(1, {}, nullptr) && handler.MakeRequest(2, {}, &q) &&
          q.type == incite_clan && q.parameters.size() == 1, "base request only sets type");
    handler.Initialize(7, q);
    check(handler.player == 7 && handler.parameters == q.parameters, "initialize parameter copy");
    Registry r;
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
    Registry registry;
    registry.Initialize();
    Manager manager{registry, reports, 7, true, false, true, false};
    Request request;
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
    Registry registry;
    Manager manager{registry, reports, 0, true, true, false, false};
    const Hash districts[]{0xcdef, 0xaabb};
    manager.districts = districts;
    Request q;
    q.parameters[31] = 22u;
    check(!manager.MakeRequest(Operation(123), {}, q) && Hash(q.type) == 0xffffffff,
          "unrecognized type leaves request intact");
    const std::map<Operation, std::vector<Hash>> cases{
        {declare_war, {key::player_one, key::player_two}},
        {make_peace, {key::player_one, key::player_two}}, {unlock_policies, {}},
        {give_influence_token, {key::player_one}}, {levy_military, {key::player_one}},
        {return_levied_military, {key::player_one}}, {choose_artifact_player, {key::player_one}},
        {set_escape_route, {key::district}}, {recruit_great_person, {key::individual}},
        {reject_great_person, {key::individual}}, {patronize_great_person, {key::individual, key::yield}},
        {appoint_governor, {key::governor}}, {assign_governor, {key::governor}},
        {promote_governor, {key::governor}}, {commemorate, {key::commemoration}},
        {compliment_pride_moment, {key::moment}}, {accept_emergency, {key::emergency, key::other_player}},
        {reject_emergency, {key::emergency, key::other_player}},
        {move_great_work, {key::player_one, key::city_src, key::city_dest, key::great_work,
                           key::building_dest, key::slot}},
        {name_corporation, {key::player_one, key::resource, key::corporation_name}},
        {resolution_selection, {key::resolution, key::selection, key::option}},
        {resolution_vote, {key::votes, key::resolution, key::selection, key::option}},
        {discussion_selection, {key::discussion, key::other_player}},
        {discussion_vote, {key::player_one, key::player_two, key::votes}},
        {indicate_desire, {key::flags}}, {looked_at_available, {}}, {submit_turn, {}}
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
        params[key::insert_mode] = 99u;
        const bool bypass = type == declare_war || type == make_peace || type == unlock_policies;
        check(manager.MakeRequest(type, params, q) == bypass && q.mode == 2, "insert mode bypass list");
    }
    check(!manager.MakeRequest(set_escape_route, {{key::district, 2u}}, q) &&
          manager.MakeRequest(set_escape_route, {{key::district, districts[0]}}, q), "district lookup");
}

struct TraceHandler : BaseHandler {
    Reports& reports;
    bool& allow;

    TraceHandler(Reports& reports, bool& allow) : BaseHandler(bribe_clan), reports(reports), allow(allow) {
        reports.events += "create ";
    }
    ~TraceHandler() override { reports.events += "destroy "; }
    bool MakeRequest(Id id, const Parameters& params, Request* out) const override {
        check(player == -1 && id == 4, "raw factory used to make request");
        reports.events += "make ";
        if (!BaseHandler::MakeRequest(id, params, out) || params.empty()) return false;
        out->parameters = params;
        return true;
    }
    bool CanStart(bool visible_only, Parameters* results) const override {
        check(player == 4 && parameters.contains(key::insert_mode), "initialized from owned request");
        reports.events += visible_only ? "preview " : "check ";
        if (results) (*results)[5] = 7u;
        return allow;
    }
    void Start() override { reports.events += "start "; }
};

void handler_dispatch() {
    Registry registry;
    Reports reports;
    bool allow = true;
    auto factory = [&] { return std::make_unique<TraceHandler>(reports, allow); };
    registry.RegisterHandler(research, factory);
    registry.RegisterHandler(bribe_clan, factory);
    Manager manager{registry, reports, 4, false, false, true, true};
    Parameters params{{key::insert_mode, 123u}}, output;
    check(!manager.CanStart(research, {}, false, &output) &&
          reports.events == "create make destroy " && output.empty(), "rejected request stops dispatch");
    reports.events.clear();
    check(manager.CanStart(research, params, true, &output) && std::get<Hash>(output.at(5)) == 7 &&
          reports.events == "create make destroy create preview destroy ", "new initialized preview handler");
    Request q;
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
    Registry registry;
    Reports reports;
    Manager manager{registry, reports, 0, true, true, true, false};

    Fixture() { registry.Initialize(); }

    void process(Operation type, const Parameters& params = {}) {
        reports.events.clear();
        Request request;
        check(manager.MakeRequest(type, params, request), "build builtin request");
        manager.Process(request);
        check(reports.type == Hash(type) && reports.events.ends_with("report block "), "report and block");
    }
};

void choices() {
    Fixture f;
    auto& m = f.manager;
    c6::research::GameTechs techs;
    techs.definitions = {{25}, {35}, {10}};
    techs.nodes = {{0}, {1}, {2, false}};
    c6::research::PlayerTechs science(techs);
    c6::civics::GameCulture civics;
    civics.definitions = {{20}, {30}, {40}};
    civics.nodes = {{0}, {1}, {2, false}};
    c6::civics::PlayerCulture culture(civics);
    const Hash tech_hashes[]{0x91234567, 0xaabb, 0xcccc}, civic_hashes[]{0x789a, 0xfeed, 0xbeef};
    m.technologies.emplace(techs, science, tech_hashes);
    m.culture.emplace(civics, culture, civic_hashes);
    std::vector<Id> changed;
    m.technologies->report = [&](c6::research::Report event, Id id) {
        changed.push_back(event == c6::research::Report::queue_changed ? -1 : id);
    };
    m.culture->report = [&](c6::civics::Report event, Id id) {
        changed.push_back(event == c6::civics::Report::queue_changed ? -1 : id);
    };
    for (auto type : {research, progress_civic}) {
        changed.clear();
        const bool tech = type == research;
        const auto param = tech ? key::tech : key::civic;
        const auto* hashes = tech ? tech_hashes : civic_hashes;
        auto& queue = tech ? science.queue : culture.queue;
        Request q;
        check(!m.MakeRequest(type, {}, q) && q.type == type &&
              !m.MakeRequest(type, {{param, 3u}}, q) &&
              !m.MakeRequest(type, {{param, Array{1, 99, 2}}}, q) &&
              !m.MakeRequest(type, {{param, std::vector<std::uint8_t>{1}}}, q) &&
              !m.MakeRequest(type, {{param, hashes[0]}, {key::insert_mode, 0u}}, q),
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
        f.process(type, {{param, hashes[0]}, {key::insert_mode, 0x39d9fbb1u}});
        check(queue == std::vector<Id>{0, 1}, "scalar prepend");
        f.process(type, {{param, 2u}, {key::insert_mode, 0x97fea5c6u}});
        check(queue == std::vector<Id>{0, 1} && changed == std::vector<Id>{1, -1, 0, -1},
              "array and scalar queue reports, inactive scalar ignored after dispatch");
        f.process(type, {{param, Array{2, 2}}, {key::insert_mode, 0x97fea5c6u}});
        check(queue == std::vector<Id>{2, 2}, "array setter keeps inactive duplicates");
        f.process(type, {{param, Array{}}, {key::insert_mode, 0x97fea5c6u}});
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
    c6::Treasury treasury(0);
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
    c6::world::Congress world;
    c6::congress::Manager game;
    world.manager = &game;
    Id considered = -1, completed = -1;
    Congress state{world, 20, considered, completed};
    f.manager.congress = &state;
    f.manager.strategic_commands = false;
    game.players[0].id = 0;
    game.players[0].favor = 60;
    game.discussion_definitions = {{2, 10000}};
    f.process(discussion_selection, {{key::other_player, 1u}, {key::discussion, 2u}});
    check(game.discussions.size() == 1, "discussion proposal");
    game.segment = c6::world::Congress::regular;
    f.process(discussion_vote, {{key::player_one, 0u}, {key::player_two, 1u}, {key::votes, Hash(-2)}});
    check(game.discussions[0].votes[0] == -2 && game.players[0].favor == 50, "signed discussion vote");
    f.process(discussion_vote, {{key::player_one, 1u}, {key::player_two, 0u}, {key::votes, 2u}});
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
    Parameters params{{key::resolution, 3u}, {key::selection, 7u}, {key::option, 2u}, {key::votes, 2u}};
    f.process(resolution_vote, params);
    check(f.reports.events == "decision report block ", "vote and selection");
    f.process(resolution_selection, params);
    check(f.reports.events == "decision report block ", "selection alone");
    target = 0;
    f.process(resolution_selection, params);
    check(f.reports.events == "report block ", "unknown target skips decision");
    bool desire = false;
    state.change_desire = [&](bool flag) { desire = flag; };
    f.process(indicate_desire, {{key::flags, 1u}});
    f.process(looked_at_available);
    check(desire && considered == 20 && completed == -1, "desire and considered turn");
    state.current_turn = 21;
    f.process(submit_turn);
    check(completed == 21, "submitted turn");
}

void congress_messages() {
    Fixture f;
    c6::world::Congress world;
    c6::congress::Manager game;
    world.manager = &game;
    game.segment = c6::world::Congress::regular;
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
    c6::Processor turns;
    c6::CachedTurn active{turns, 0, true};
    const c6::CachedTurn* players[]{&active};
    c6::messages::Manager delivery;
    delivery.Initialize();
    delivery.BindPlayerOperations([&](Id owner) { return owner == 0 ? &f.manager : nullptr; });
    Cache cache{players, [&](const Message& message) {
        delivery.QueueMessage(0, c6::messages::Encode(message));
    }};
    const auto send = [&](Operation operation, Hash position, Hash option, Hash count) {
        RequestPlayerOperation(cache, f.manager, operation, {
            {key::resolution, hash}, {key::selection, position}, {key::option, option}, {key::votes, count}
        });
    };
    send(resolution_vote, 1, 2, 2);
    check(!r.votes[0] && r.options[0] == -1 && r.target->chosen[0] == -1 && p.favor == 60,
          "queuing does not vote");
    delivery.ProcessMessages();
    check(r.votes[0] == 2 && r.options[0] == 2 && r.target->chosen[0] == 2 && p.favor == 50 &&
          f.reports.events == "report block ", "position one selects player two after favor charge");
    send(resolution_vote, 2, 1, 3);
    delivery.ProcessMessages();
    check(r.votes[0] == 3 && r.options[0] == 2 && r.target->chosen[0] == 2 && p.favor == 20,
          "invalid position leaves the replacement vote and charge intact");
    game.segment = c6::world::Congress::special;
    send(resolution_vote, 0, 1, 2);
    delivery.ProcessMessages();
    check(r.votes[0] == 3 && r.options[0] == 1 && r.target->chosen[0] == 0 && p.favor == 20,
          "rejected vote still submits the target and option");
    game.segment = c6::world::Congress::regular;
    send(resolution_selection, 1, 2, 0);
    delivery.ProcessMessages();
    check(r.votes[0] == 3 && r.options[0] == 2 && r.target->chosen[0] == 2 && p.favor == 20,
          "selection alone replaces the decision without spending");
    f.process(resolution_selection, {{key::resolution, 99u}, {key::selection, 0u}, {key::option, 1u}});
    check(r.options[0] == 2 && r.target->chosen[0] == 2, "missing live definition skips selection");
    game.OnPhaseEnded();
    check(r.winner == 0 && r.target->final_target == 2 && r.GetSelectedOption() == 2 &&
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
        f.process(type, {{key::player_one, 1u}, {key::player_two, 1u}});
        f.process(type, {{key::player_one, 0u}, {key::player_two, 2u}});
        f.process(type, {{key::player_one, 1u}, {key::player_two, 2u}});
    }
    c.levy = [&](Id id) { if (id == 2) events += "levy "; };
    c.return_levied = [&](Id id) { if (id == 2) events += "return "; };
    c.give_token = [&](Id id) { if (id == 2) events += "give "; };
    for (auto type : {levy_military, return_levied_military, give_influence_token})
        f.process(type, {{key::player_one, 2u}});
    c.name_corporation = [&](Id player, Id resource, std::string_view name) {
        check(player == 0 && resource == 6 && name == "Tea", "name belongs to acting player");
        events += "name ";
    };
    f.process(name_corporation, {{key::player_one, 2u}, {key::resource, 6u}, {key::corporation_name, "Tea"}});
    check(events == "war peace levy return give name ", "external calls");
    for (auto type : {accept_emergency, reject_emergency})
        f.process(type, {{key::emergency, 1u}, {key::other_player, 7u}});
    const Hash districts[]{0x9876};
    f.manager.districts = districts;
    Id next = -1, known = -1;
    c.next_escape_route = [&] { return &next; };
    c.find_escape_route = [&](Hash id) { return id == 5 ? &known : nullptr; };
    c.resolve_escape = [&](Id& route) {
        check(route == 0, "route write precedes escape");
        ++route;
    };
    f.process(set_escape_route, {{key::district, 0u}, {key::unit, 6u}});
    check(next == -1 && known == -1, "missing explicit unit has no fallback");
    f.process(set_escape_route, {{key::district, 0u}, {key::unit, 5u}});
    f.process(set_escape_route, {{key::district, 0u}});
    check(next == 1 && known == 1, "explicit and implicit escape routes");
    Request raw;
    f.reports.events.clear();
    f.manager.Process(raw);
    check(f.reports.events == "report block " && f.reports.type == Hash(-1), "raw unknown falls through");
}

void works_and_artifacts() {
    Fixture f;
    Archaeology units[]{{3, 15, 5, 6, 19, true}, {4, 15, 7, -1, -1, false}, {5, 16, 5, -1, -1, false}};
    auto& trace = f.reports.events;
    Artifacts a{
        [&] { return &units[0]; },
        [&](Id work, Id owner) { check(work == 19 && owner == 2, "attribution"); trace += "owner "; },
        [&](Archaeology& actor) {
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
    f.process(choose_artifact_player, {{key::player_one, 2u}});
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
    f.process(move_great_work, {{key::player_one, 3u}, {key::city_src, 11u}, {key::city_dest, 12u},
                                {key::great_work, 5u}, {key::building_src, 8u},
                                {key::building_dest, 9u}, {key::slot, 4u}});
    check(trace == "remove5 src17 dst17 remove7 add7 moved src15 dst15 add5 moved report block ",
          "swap signals and reports");
}

void appointments() {
    Fixture f;
    c6::identity::Player player{.id = 0};
    c6::identity::Context world{};
    c6::governors::Rules rules;
    rules.governors.resize(1);
    rules.governors[0].promotions = {0, 1};
    rules.promotions.resize(2);
    rules.promotions[0].base = true;
    rules.promotions[1].prerequisites = {0};
    c6::governors::Governors governors{player, world, rules};
    f.manager.governors = &governors;
    governors.points = 2;
    f.process(appoint_governor, {{key::governor, 0u}});
    f.process(appoint_governor, {{key::governor, 0u}});
    check(governors.instances.size() == 1 && governors.GetGovernorPointsSpent() == 1, "single appointment");
    f.process(promote_governor, {{key::governor, 0u}, {key::promotion, 1u}});
    f.process(assign_governor, {{key::governor, 0u}, {key::player_one, 0u}, {key::city_dest, 123u}});
    check(governors.GetGovernor(0)->HasPromotion(1) &&
          governors.GetGovernor(0)->assigned == c6::governors::unassigned,
          "valid promotion and invalid city");
    c6::great_people::GreatPeople people;
    people.classes.resize(1);
    people.present = {{0, 0, 0, 0, 10}};
    people.individuals = {{0, 0}};
    c6::great_people::Player owner{.id = 0, .alive = true, .can_earn_great_people = true,
                                    .has_spawn_location = [](Id) { return true; }};
    c6::great_people::GreatPeoplePoints points(people, &owner);
    f.manager.people = &people;
    f.manager.points = &points;
    points.SetPointsTotal(0, 10 * 256);
    people.grant_person = [&](auto&, Id id) { check(id == 0, "grant owner"); return true; };
    f.process(recruit_great_person, {{key::individual, 0u}});
    check(points.GetPointsTotal(0) == 0, "recruitment debit");
    people.alive = {&points};
    points.SetPointsTotal(0, 10 * 256);
    f.process(reject_great_person, {{key::individual, 0u}});
    check(people.rejections.size() == 1 && points.GetPointsTotal(0) == 8 * 256, "rejection debit");
}

} // namespace

int main() {
    try {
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

#if 0 // XP2 scaffold
// GameCore::Player::Operations::BaseHandler
// XP2 test 0x2b55fc0
void test_0x2b55fc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b55fc0";
}
// XP2 test 0x26a4d70
void test_0x26a4d70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a4d70";
}
// XP2 test 0x2b56080
void test_0x2b56080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b56080";
}
// XP2 test 0x2b55fe0
void test_0x2b55fe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b55fe0";
}
// XP2 test 0x2b56070
void test_0x2b56070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b56070";
}
// XP2 test 0x26a4db0
void test_0x26a4db0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a4db0";
}
// XP2 test 0x2b56090
void test_0x2b56090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b56090";
}
// XP2 test 0x2b56010
void test_0x2b56010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b56010";
}
// XP2 test 0x2b56040
void test_0x2b56040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b56040";
}
// XP2 test 0x2b56050
void test_0x2b56050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b56050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Operations::Manager
// XP2 test 0x2b56d50
void test_0x2b56d50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b56d50";
}
// XP2 test 0x2b562f0
void test_0x2b562f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b562f0";
}
// XP2 test 0x2b56970
void test_0x2b56970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b56970";
}
// XP2 test 0x2b567e0
void test_0x2b567e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b567e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Operations::Request
// XP2 test 0x203b620
void test_0x203b620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x203b620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Operations::StartObserverMode
// XP2 test 0x2b5a600
void test_0x2b5a600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b5a600";
}
// XP2 test 0x2b5a570
void test_0x2b5a570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b5a570";
}
// XP2 test 0x2b5a580
void test_0x2b5a580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b5a580";
}
// XP2 test 0x2b5a590
void test_0x2b5a590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b5a590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Archaeology
// XP2 test 0x2c12010
void test_0x2c12010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c12010";
}
// XP2 test 0x2c39e90
void test_0x2c39e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c39e90";
}
// XP2 test 0x2c120f0
void test_0x2c120f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c120f0";
}
// XP2 test 0x2c121d0
void test_0x2c121d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c121d0";
}
// XP2 test 0x2c12390
void test_0x2c12390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c12390";
}
// XP2 test 0x2c12520
void test_0x2c12520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c12520";
}
#endif // XP2 scaffold

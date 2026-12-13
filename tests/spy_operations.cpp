#include "c6/spy_operations.hpp"

#include "c6/contact.hpp"
#include "c6/fortify.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/unit_activation.hpp"
#include "construction_fixture.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::spy_operations;
namespace init = initialization;
constexpr Hash gain = 0xed72b77d, listen = 0xc70c4768, unit_id = 0x10001;
constexpr PlotCoord here{6, 6}, invalid{-9999, -9999};
constexpr NotificationTarget target{1, 1, unit_id};

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : test::ConstructionFixture, ops::Effects {
    init::GrantPlayer& player = grants.State(1);
    init::StartingUnit& record = player.units.try_emplace(unit_id, 1, 0, unit_id).first->second;
    ops::Operations& operations = record.operations;
    movement::Unit& mover = player.movement.units[unit_id];
    movement::Formation& formation = player.movement.formations[3];
    ops::Context ctx{1, unit_id, 1, -1, 10, -1, -1, true, true, true, false, false, true, true, 1, 1};
    ops::PathCache cache;
    ops::FormationState group{formation, here, [this](auto) { return &actor; }};
    ops::MoveServices moves{player.movement, *this};
    ops::Manager actor{mover, operations, &cache, ctx, *this, &group, &moves};
    TurnUnit turn{mover, record.health, operations};
    UnitStart start;
    UnitStartActor& live = start.actors.try_emplace(unit_id, turn, actor).first->second;
    PlayerPromotions promotions{gameplay, 5, {}, {}};
    UnitExperience xp{record, record.health, promotions, live.can_promote, live.notify_needed};
    SpyUnit spy{xp};
    PlayerEspionage spies{1};
    unit_operations::Definitions definitions{{{ops::skip_hash}, {gain}, {listen}}};
    Types types{definitions, {0, 9, 3}};
    Registry registry{definitions};
    TrainingDistricts training{map, {}};
    teleport_operations::World placement{world, training};
    movement::Placement rules{map, formation, player.movement.units, 1, 0};
    movement::Plot land;
    diplomacy::Manager sessions;
    diplomacy::DiplomaticRelations relations{2};
    diplomacy::PlayerDiplomacy diplomacy[2];
    contact::Manager contacts{game, relations, sessions, 0};
    World missions{placement, contacts, types, registry, 10, 3};
    UnitEspionage& state = missions.units[1].try_emplace(unit_id, spy, types).first->second;
    plot_yield::DistrictState center{0, true};
    DistrictWork district{center, p->index};
    ZoningDefinition zoning[1]{};
    PlayerDistrictProduction district_owner{zoning, {0}};
    DistrictProduction districts{district_owner, yields, {&district}};
    Id fallout = 0, jumps = 0;
    std::vector<Hash> log, kills;
    std::vector<ops::Event> events;
    std::vector<Notification> notices;
    std::vector<Id> reports;
    std::function<void(const Notification&)> at_notification{};

    Fixture() {
        gameplay.Initialize(917);
        grants.types.resize(2);
        grants.types[0].spy = true;
        record.citizen_name = 38;
        record.layer = 0;
        xp.level = 2;
        mover.type = 0;
        mover.owner = 1;
        mover.activity = ops::awake;
        mover.formation = 3;
        mover.base_moves = 2;
        mover.domain = 2;
        mover.remaining_q8 = formation.remaining_q8 = 512;
        formation.members.push_back(unit_id);
        turn.location = operations.location = here;
        ctx.map = &map;
        ctx.spy = true;
        ctx.visible_to_any_human = [](auto) { return false; };
        grants.occupants.AddUnit({1, unit_id}, here, 0, map);
        grants.layer_zero_counts[p->index] = 1;
        plot.district = &center;
        city.identity.location = here;
        city.queue.effects.districts = &districts;
        districts.fallout_turns = [&](Id index) {
            check(index == p->index, "fallout plot");
            return fallout;
        };
        for (int i = 0; i < 2; ++i) {
            config.slots[i].level = init::major;
            diplomacy[i].player = i;
            relations.players[i] = &diplomacy[i];
            yields.players.slots[i] = {i, &viewer};
        }
        contacts.sources = {{.index = 4, .spy = true}, {.index = 5, .spy = true, .level_required = 2}};
        relations.effects.report = [&](Hash type, Id, Id, Id) { log.push_back(type); };
        missions.players.emplace(1, spies);
        missions.BindVisibility();
        BindTurnStart(start);
        spies.notify = [&](Id owner, const Notification& note) {
            check(owner == 1, "notification owner");
            log.push_back(note.type);
            notices.push_back(note);
            if (at_notification) at_notification(note);
        };
        spies.report_mission = [&](Hash type, Hash sub, Id owner, Id index) {
            check(type == 0x19087a58 && sub == 0x81c5bd7e && owner == 1 &&
                  Hash(index) < spies.history.size(), "history published before report");
            log.push_back(type);
            reports.push_back(index);
        };
        missions.kill = [&](Hash operation, ops::Manager& manager) {
            check(&manager == &actor, "kill actor");
            kills.push_back(operation);
        };
        placement.placement = [&](auto&) -> const movement::Placement& { return rules; };
        rules.plot = [&](auto) -> const movement::Plot& { return land; };
        auto& effects = moves.ordinary;
        effects.report_move = [&](auto&, auto) { ++jumps; };
        effects.update_sight = [](auto&, auto) {};
        effects.improvement_moved = [](auto&, auto) {};
        effects.fortification_grants = [](auto) { return std::vector<Id>{}; };
        effects.aftermath = [](auto&, auto, auto) {};
        registry.Initialize();
        ops::SkipTurn::Register(registry);
        xp1::SpyGainSources::Register(registry, missions);
        xp1::SpyListeningPost::Register(registry, missions);
        registry.Bind(ctx);
    }

    std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
    void Send(Id owner, Hash id, ops::Event event) override {
        check(owner == 1 && id == unit_id, "event target");
        log.push_back(Hash(event.type));
        events.push_back(event);
    }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
    ops::Request order(Hash hash) {
        ops::Request request;
        check(registry.MakeRequest(hash, {}, request) && !request.parameters, "parameterless request");
        return request;
    }
};

void registration() {
    Fixture f;
    auto& w = f.missions;
    Registry empty{f.definitions};
    check(SpyGainSources::GetOperationType(empty) == -1 &&
          SpyListeningPost::GetOperationType(empty) == -1, "unregistered operations");
    SpyGainSources base_gain(w);
    SpyListeningPost base_post(w);
    xp1::SpyGainSources active_gain(w);
    xp1::SpyListeningPost active_post(w);
    const SpyBaseHandler& common = active_post;
    check(&common.world == &w && common.hash == listen && base_gain.hash == gain &&
          base_post.hash == listen && active_gain.hash == gain, "handler construction");
    check(SpyGainSources::GetOperationHash() == gain && xp1::SpyGainSources::GetOperationHash() == gain &&
          SpyListeningPost::GetOperationHash() == listen && xp1::SpyListeningPost::GetOperationHash() == listen,
          "shared hash across overrides");
    check(SpyGainSources::Create(w)->hash == gain && SpyListeningPost::Create(w)->hash == listen &&
          xp1::SpyGainSources::Create(w)->hash == gain && xp1::SpyListeningPost::Create(w)->hash == listen,
          "factories");
    check(SpyGainSources::Register(empty, w) && SpyListeningPost::Register(empty, w) &&
          SpyGainSources::GetOperationType(empty) == 1 && SpyListeningPost::GetOperationType(empty) == 2 &&
          xp1::SpyGainSources::Register(empty, w) && xp1::SpyListeningPost::Register(empty, w) &&
          xp1::SpyGainSources::GetOperationType(empty) == 1 && xp1::SpyListeningPost::GetOperationType(empty) == 2 &&
          dynamic_cast<xp1::SpyGainSources*>(empty.GetHandler(1)) &&
          dynamic_cast<xp1::SpyListeningPost*>(empty.GetHandler(2)), "runtime overrides");
    check(f.types.GetIndex(gain) == 1 && f.types.GetTypeIndex(2) == 2 &&
          f.types.GetTypeIndex(77) == -1 && f.types.GetIndex(0xdeadbeef) == -1 &&
          f.types.GetTurns(1) == 9, "definition lookup");
    std::vector<ops::Node> nodes{{f.order(listen)}, {f.order(gain)}};
    PopFront(nodes);
    check(nodes.size() == 1 && nodes.front().runtime_id == 1, "raw pop shifts");
    PopFront(nodes);
    PopFront(nodes);
    check(nodes.empty(), "raw pop clears");
}

void archived_registry() {
    // linux-operation-registry/native-1.json. Unrelated rows have synthetic hashes.
    Fixture f;
    std::vector<unit_operations::Definition> slots;
    for (Hash i = 0; i < 63; ++i) slots.push_back({0x10000000 + i});
    slots[41].hash = gain;
    slots[43].hash = listen;
    const unit_operations::Definitions rows{std::move(slots)};
    Types types{rows, std::vector<Id>(63)};
    Registry registry{rows};
    registry.Initialize();
    World world{f.placement, f.contacts, types, registry, 10, 3};
    xp1::SpyGainSources::Register(registry, world);
    xp1::SpyListeningPost::Register(registry, world);
    check(registry.SlotCount() == 63 && dynamic_cast<xp1::SpyGainSources*>(registry.GetHandler(41)) &&
          dynamic_cast<xp1::SpyListeningPost*>(registry.GetHandler(43)), "archive slot and vtable identities");
    for (auto [index, hash] : std::map<Id, Hash>{{41, gain}, {43, listen}}) {
        const auto* handler = registry.GetHandler(index);
        check(handler->GetType() == index && handler->GetHash() == hash && !handler->MakeParameters() &&
              registry.GetHandlerFromHash(hash) == handler && registry.GetHandlerIDFromHash(hash) == index,
              "archive handler mapping and parameter factory");
    }
}

void unit_state() {
    Fixture f;
    auto& state = f.state;
    state.SetOperation(listen);
    state.SetOperationEndTurn(18);
    state.SetOperationEndDestination(here);
    state.SetIsEscaping(true);
    state.SetEscapeRoute(4);
    state.SetStolenBoost(92);
    state.SetStolenGreatWork(1);
    state.ChangeSiphonedGold(100);
    state.ChangeSiphonedGold(-40);
    state.AddEspionageTimeReduction(listen, 10);
    check(f.operations.espionage_operation == 2 && state.GetOperationEndTurn() == 18 &&
          state.GetOperationEndDestination() == here && state.IsEscapingSpy() && state.GetEscapeRoute() == 4 &&
          state.GetStolenBoost() == 92 && state.GetStolenGreatWork() == 1 && state.GetSiphonedGold() == 60,
          "live operation and loot");
    f.missions.ResetSpyData(f.actor);
    check(f.operations.espionage_operation == -1 && !state.GetOperationEndTurn() &&
          state.GetOperationEndDestination() == invalid && !state.IsEscapingSpy() &&
          state.GetEscapeRoute() == -1 && state.GetStolenBoost() == -1 && state.GetStolenGreatWork() == -1 &&
          !state.GetSiphonedGold() && state.reductions == std::vector<Reduction>{{2, 10}},
          "reset leaves promotion modifiers");
}

void timing() {
    Fixture f;
    auto& state = f.state;
    SpyGainSources sources(f.missions);
    SpyListeningPost post(f.missions);
    check(!f.missions.GetTimeToComplete(66, f.actor) && sources.GetTimeToComplete(f.actor) == 9 &&
          post.GetTimeToComplete(f.actor) == 3, "missing and unmodified durations");
    state.AddEspionageTimeReduction(gain, 5);
    state.AddEspionageTimeReduction(1, 5);
    check(state.GetEspionageTimeReduction(1) == 0 && state.GetEspionageTimeReduction(listen) == 10,
          "equal operation skipped");
    state.AddEspionageTimeReduction(listen, 20);
    state.AddEspionageTimeReduction(0, 99);
    check(state.reductions == std::vector<Reduction>{{1,10},{2,20},{0,99}} &&
          state.GetEspionageTimeReduction(gain) == 20, "first different entry wins");
    f.grants.economic = Economic{150};
    f.player.culture.SetDominantOver(0, true);
    check(f.registry.GetTimeToComplete(1, f.actor) == 9 && f.registry.GetTimeToComplete(2, f.actor) == 3,
          "truncate percentage before applying speed");
    state.RemoveEspionageTimeReduction(2, 45);
    check(f.missions.GetTimeToComplete(gain, f.actor) == 13, "nonpositive net reduction ignored");
    state.RemoveEspionageTimeReduction(listen, -25);
    check(state.reductions == std::vector<Reduction>{{1,10},{0,99}} &&
          f.missions.GetTimeToComplete(gain, f.actor) == 0, "remove zero, no minimum turn");
    state.AddEspionageTimeReduction(0, 20);
    check(f.missions.GetTimeToComplete(gain, f.actor) == -3, "signed result above 100 percent");
}

void history() {
    Fixture f;
    auto& p = f.spies;
    MissionHistoryRecord row;
    check(row.name == -1 && row.operation == -1 && row.city == 0 && row.target == -1 &&
          row.plot == -1 && row.turn == -1 && row.result == -1 && row.escape_result == -1 &&
          row.level == 1 && row.extra == -1, "mission defaults");
    p.UpdateWithEscapeResult(7, 1, f.city.key, 1, 3);
    for (Id result : {2, 4, 5}) p.AddSpyMission(f.types, 31, result == 5 ? 8 : 7, gain,
                                               f.city.key, 6, result, 2, 11);
    const auto& rows = p.GetMissionHistories();
    check(rows.size() == 3 && rows[0].operation == 1 && rows[0].turn == 31 && rows[2].extra == 11 &&
          f.reports == std::vector<Id>{2}, "pending escape results suppress report");
    p.UpdateWithEscapeResult(7, 1, {1, 42}, 3, 8);
    p.UpdateWithEscapeResult(7, 2, f.city.key, 3, 8);
    p.UpdateWithEscapeResult(7, 1, f.city.key, 3, 5);
    p.UpdateWithEscapeResult(7, 1, f.city.key, 4, 1);
    check(rows[0].escape_result == -1 && rows[1].escape_result == 4 && rows[1].level == 5 &&
          rows[2].escape_result == -1 && f.reports == std::vector<Id>{2,1,1},
          "latest exact match and highest observed level");
}

void eligibility() {
    Fixture f;
    auto& w = f.missions;
    SpyGainSources shared_gain(w);
    SpyListeningPost shared_post(w);
    xp1::SpyGainSources sources(w);
    xp1::SpyListeningPost post(w);
    const auto a = f.order(gain);
    const auto b = f.order(listen);
    const auto allowed = [&](bool first, bool second) {
        for (bool visible : {false, true}) {
            check(sources.CanStart(f.actor, a, here, visible) == first &&
                  post.CanStart(f.actor, b, here, visible) == second, "active eligibility");
        }
    };
    check(sources.CanStart(nullptr, a, {}, false) && post.CanStart(nullptr, b, {}, true) &&
          shared_gain.CanStart(nullptr, a, {}, false) && shared_post.CanStart(nullptr, b, {}, false),
          "null unit queries");
    allowed(true, true);
    f.mover.type = 1;
    allowed(false, false);
    f.mover.type = 99;
    allowed(true, true);
    f.mover.type = 0;
    f.operations.location = invalid;
    allowed(false, false);
    f.operations.location = {4, 4};
    allowed(true, true);
    check(!sources.CanStart(f.actor, a, invalid, false) &&
          !post.CanStart(f.actor, b, PlotCoord{4, 4}, false), "invalid target and noncity");
    f.operations.location = here;
    f.plot.owner = 1;
    allowed(false, false);
    f.plot.owner = 0;
    f.relations.SetIsAllied(1, 0, 0, 10);
    allowed(false, false);
    f.relations.SetIsAllied(1, 0, -1, -1);
    f.config.slots[0].level = contact::minor;
    allowed(false, false);
    check(shared_gain.CanStart(f.actor, a, here, true) && shared_post.CanStart(f.actor, b, here, false),
          "shared handlers allow minors");
    f.config.slots[0].level = init::major;
    f.state.SetOperation(gain);
    allowed(false, false);
    check(shared_gain.CanStart(f.actor, a, here, false) && shared_post.CanStart(f.actor, b, here, false),
          "shared handlers omit active mission gate");
    f.state.SetOperation(UINT32_MAX);
    f.spies.sources.push_back({f.city.key, 11});
    allowed(false, true);
    check(!shared_gain.CanStart(f.actor, a, here, false), "source turns positive");
    f.spies.sources.front().expires = f.ctx.turn;
    allowed(true, true);
    f.fallout = 1;
    check(w.IsCityCenterContaminated(&f.city) && !w.IsCityCenterContaminated(nullptr) &&
          !shared_post.CanStart(f.actor, b, here, true), "live center contamination");
    allowed(false, false);
    const auto rows = f.defs.districts;
    f.defs.districts.clear();
    check(!w.IsCityCenterContaminated(&f.city), "missing center definition");
    f.defs.districts = rows;
    f.fallout = 0;
    auto& other = f.player.units.try_emplace(2u, 1, 0, 2u).first->second;
    other.operations.location = here;
    other.operations.espionage_operation = 1;
    check(w.DoesPlayerHaveMissionUnderwayAt(1, 1, here) &&
          !w.DoesPlayerHaveMissionUnderwayAt(1, 1, {1,1}), "operation and exact location");
    allowed(false, true);
    other.operations.espionage_operation = 2;
    allowed(true, false);
    other.operations.delayed_death = true;
    allowed(true, true);
    other.operations.delayed_death = false;
    other.type = 1;
    allowed(true, true);
    check(f.events.empty() && f.operations.queue.empty() && f.gameplay.GetCallCount() == 0,
          "queries consume no RNG or operations");
}

void spy_visibility() {
    Fixture f;
    auto& w = f.missions;
    f.state.SetOperation(listen);
    check(!w.GetSpyingOnLevel(1, 0) && w.GetSpyNameIndex(1, 0) == -1, "no pending operation");
    f.operations.queue = {{f.order(gain)}, {f.order(listen)}};
    check(!w.GetSpyingOnLevel(1, 0), "only front operation counts");
    f.state.SetOperation(UINT32_MAX);
    PopFront(f.operations.queue);
    check(w.GetSpyingOnLevel(1, 0) == 2 && w.GetSpyNameIndex(1, 0) == 38 &&
          !w.GetSpyingOnLevel(1, 1), "queue alone grants visibility");
    auto& second = f.player.units.try_emplace(2u, 1, 0, 2u).first->second;
    second.operations = f.operations;
    second.citizen_name = 12;
    bool ready = false, notify = false;
    UnitExperience xp{second, second.health, f.promotions, ready, notify};
    xp.level = 4;
    SpyUnit spy{xp};
    w.units.at(1).try_emplace(second.id, spy, f.types);
    check(w.GetSpyingOnLevel(1, 0) == 2 && w.GetSpyNameIndex(1, 0) == 38,
          "first roster slot wins over higher level");
    f.operations.delayed_death = true;
    check(w.GetSpyingOnLevel(1, 0) == 4 && w.GetSpyNameIndex(1, 0) == 12, "skip delayed death");
    second.operations.location = invalid;
    check(!w.GetSpyingOnLevel(1, 0) && w.GetSpyNameIndex(1, 0) == -1, "off map");
}

void gain_handler() {
    Fixture f;
    SpyGainSources handler(f.missions);
    const ops::Node node{f.order(gain)};
    f.operations.queue.push_back(node);
    ops::StartData start;
    handler.Start(f.actor, node, start);
    check(start.action && !start.remove && f.events.back() == ops::Event{ops::EventType::started, gain} &&
          f.operations.espionage_operation == 1 && f.state.end_turn == 19, "gain start event");
    ops::ProcessingData data{.done = true, .action = true};
    check(!handler.Update(f.actor, node, data) && !data.done && data.action &&
          !f.mover.remaining_q8 && !f.formation.remaining_q8, "gain finishes moves");
    data.done = true;
    check(handler.CheckComplete(f.actor, node, data) && !data.done, "gain remains queued");
    check(!handler.TurnStartCheck(nullptr) && !handler.TurnStartCheck(&f.actor), "early check");
    f.ctx.turn = 19;
    f.plot.city_id = 999;
    check(!handler.TurnStartCheck(&f.actor) && f.state.end_turn == 19, "missing city waits");
    handler.ResolveOperation(f.actor);
    check(f.spies.sources.empty() && !f.state.end_turn && f.operations.espionage_operation == -1,
          "missing city direct resolution");
    f.plot.city_id = 42;
    f.state.SetOperation(gain);
    f.state.SetOperationEndTurn(19);
    f.state.SetEscapeRoute(3);
    handler.ResolveOperation(f.actor);
    check(f.spies.sources == std::vector<CityWithSources>{{f.city.key, 46}} &&
          f.notices.back().location == here && f.notices.back().type == 0xb0314391 &&
          f.state.escape_route == 3 && f.operations.queue.size() == 1, "gain resolves before queue cleanup");
    check(!handler.Deactivate(f.actor, node) && f.jumps == 1 && f.state.escape_route == -1 &&
          f.operations.queue.size() == 1 && f.events.back().type == ops::EventType::deactivated,
          "gain delegates queue removal to manager");
}

void post_handler() {
    Fixture f;
    SpyListeningPost handler(f.missions);
    const ops::Node node{f.order(listen)};
    f.operations.queue.push_back(node);
    ops::StartData start;
    handler.Start(f.actor, node, start);
    check(start.action && !start.remove && f.events.back() == ops::Event{ops::EventType::started, listen} &&
          f.operations.espionage_operation == 2 && f.state.end_turn == 13 &&
          f.diplomacy[1].GetVisibilityOn(0) == 2, "post starts with visibility");
    ops::ProcessingData data{.done = true, .action = true};
    check(!handler.Update(f.actor, node, data) && !data.done && data.action &&
          !f.mover.remaining_q8 && !f.formation.remaining_q8, "post finishes moves");
    data.done = true;
    check(handler.CheckComplete(f.actor, node, data) && !data.done &&
          !handler.TurnStartCheck(&f.actor), "post remains queued");
    f.plot.city_id = 999;
    handler.ResolveOperation(f.actor);
    check(!f.state.end_turn && f.operations.espionage_operation == -1 && f.operations.queue.size() == 1 &&
          f.diplomacy[1].GetVisibilityOn(0) == 2 && f.notices.empty() && f.spies.history.empty(),
          "missing city leaves queue and visibility alone");
    f.plot.city_id = 42;
    f.state.SetIsEscaping(true);
    check(!handler.Deactivate(f.actor, node) && !f.state.escaping && f.jumps == 1 &&
          f.operations.queue.empty() && !f.diplomacy[1].GetVisibilityOn(0) &&
          f.events.back().type == ops::EventType::deactivated, "post pop before visibility");
    f.operations.queue.push_back(node);
    f.plot.city_id = 999;
    handler.Deactivate(f.actor, node);
    check(f.kills == std::vector<Hash>{UINT32_MAX}, "post uses no operation on lost city");
}

void abort_mission() {
    Fixture f;
    auto& w = f.missions;
    f.operations.location = invalid;
    f.state.SetOperation(gain);
    w.AbortMission(gain, f.actor);
    check(f.events.empty() && f.operations.espionage_operation == 1, "off-map abort ignored");
    f.operations.location = here;
    f.plot.city_id = 999;
    w.JumpToCityCenter(f.actor, gain);
    check(f.kills == std::vector<Hash>{gain}, "lost city calls kill");
    f.plot.city_id = 42;
    f.city.identity.location = {5,6};
    w.JumpToCityCenter(f.actor, gain);
    check(f.operations.location == PlotCoord{5,6} && f.group.location == PlotCoord{5,6} &&
          f.grants.occupants.IsUnitAt({1,unit_id}, 5, 6, 0), "return uses live map placement");
    auto& next = f.yields.plots.at(f.map.GetPlotIndex({5,6}));
    next.owner = 0;
    next.city_id = 42;
    f.mover.activity = ops::operation;
    f.log.clear();
    w.AbortMission(gain, f.actor);
    check(f.operations.espionage_operation == -1 && f.mover.activity == ops::awake &&
          f.log == std::vector<Hash>{Hash(ops::EventType::activity), 0xfa75d2aa, 0x3b38bbc1, 0xc50ce99b} &&
          f.notices.back().target == target && f.events.back().subtype == 0xeed2453f,
          "abort resets, reports twice and notifies");
}

void queued() {
    Fixture f;
    auto& m = f.actor;
    f.grants.economic = Economic{150};
    f.state.AddEspionageTimeReduction(listen, 20);
    f.player.culture.SetDominantOver(0, true);
    check(m.Execute(f.order(gain)) == ops::Result::continued && f.state.end_turn == 19 &&
          f.operations.queue.size() == 1 && f.mover.activity == ops::operation &&
          !f.mover.CanMove(), "start through message and continue");
    f.ctx.turn = 11;
    f.mover.remaining_q8 = f.formation.remaining_q8 = 512;
    f.actor.UpdateAutomation();
    check(!f.mover.CanMove() && f.state.end_turn == 19 && f.operations.queue.size() == 1,
          "continuation consumes the next turn without restarting");
    f.ctx.turn = 18;
    f.start.TurnStartCheck(unit_id);
    check(f.spies.sources.empty() && f.operations.queue.size() == 1, "not due yet");
    f.ctx.turn = 19;
    f.at_notification = [&](const Notification& note) {
        check(note.type == 0xb0314391 && f.mover.activity == ops::awake &&
              f.operations.espionage_operation == 1 && f.spies.IsCityWithSources(f.city.key),
              "sources and awake precede notification, reset follows");
    };
    f.start.TurnStartCheck(unit_id);
    check(f.operations.queue.empty() && f.jumps == 1 && f.state.end_turn == 0 &&
          f.spies.GetSourceTurnsRemaining(&f.city.key, 19) == 40 &&
          !m.CanStart(f.order(gain)) && m.CanStart(f.order(listen)),
          "base turns times multiplier, scaled once");
    f.mover.remaining_q8 = f.formation.remaining_q8 = 512;
    f.ctx.turn = 20;
    check(m.Execute(f.order(listen)) == ops::Result::continued && f.state.end_turn == 23 &&
          f.diplomacy[1].GetVisibilityOn(0) == 2 && f.diplomacy[1].GetVisibilitySource(0) == 5,
          "post reads level from queue at dispatch");
    f.relations.SetIsAllied(1, 0, 0, 21);
    f.ctx.turn = 22;
    f.start.TurnStartCheck(unit_id);
    check(f.state.end_turn == 23, "listening post has no alliance abort check");
    f.at_notification = [&](const Notification& note) {
        check(note.target == target && f.operations.queue.size() == 1 && f.state.end_turn == 23 &&
              f.diplomacy[1].GetVisibilityOn(0) == 2, "post notification before clearing");
    };
    f.log.clear();
    f.ctx.turn = 24;
    f.start.TurnStartCheck(unit_id);
    check(f.log == std::vector<Hash>{0xb391ca56, Hash(ops::EventType::activity), 0x3b09d4be, 0x19087a58} &&
          f.operations.queue.empty() && !f.diplomacy[1].GetVisibilityOn(0) && f.jumps == 1 &&
          f.spies.history.size() == 1, "post raw pop, wake, visibility and report");
    const auto& row = f.spies.history.front();
    check(row.name == 38 && row.operation == 2 && row.city == 42 && row.target == 0 &&
          row.plot == f.p->index && row.turn == 24 && row.result == 5 && row.level == 2 &&
          row.escape_result == -1 && row.extra == -1, "listening post history");
    f.spies.TurnStartExpireSources(59);
    check(f.spies.sources.empty() && f.gameplay.GetSeed() == 917 && !f.gameplay.GetCallCount(),
          "expiry and unchanged gameplay stream");
}

void interrupted() {
    Fixture f;
    f.actor.Execute(f.order(gain));
    f.relations.SetIsAllied(1, 0, 0, 11);
    f.ctx.turn = 11;
    f.start.TurnStartCheck(unit_id);
    check(f.spies.sources.empty() && f.operations.queue.empty() && f.jumps == 2 &&
          f.notices.size() == 1 && f.notices.front().type == PlayerEspionage::mission_aborted,
          "alliance abort, then queue deactivation also jumps");
    Fixture post;
    post.actor.Execute(post.order(listen));
    post.cache.location = here;
    post.actor.Clear();
    check(post.operations.queue.empty() && post.cache.location == invalid && !post.state.end_turn &&
          !post.diplomacy[1].GetVisibilityOn(0) && post.events.back().type == ops::EventType::emptied &&
          post.spies.history.empty(), "cancel deactivates after raw operation queue pop");
    Fixture tail;
    tail.actor.Execute(tail.order(listen));
    tail.actor.Add(tail.order(ops::skip_hash), ops::InsertMode::append);
    tail.ctx.turn = 13;
    tail.start.TurnStartCheck(unit_id);
    check(tail.operations.queue.empty() && tail.events.back().type == ops::EventType::emptied &&
          tail.events[tail.events.size()-2].first == Id(ops::skip_hash),
          "turn-start success also pops the shifted next order");
}
} // namespace

int main() {
    try {
        registration();
        archived_registry();
        unit_state();
        timing();
        history();
        eligibility();
        spy_visibility();
        gain_handler();
        post_handler();
        abort_mission();
        queued();
        interrupted();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

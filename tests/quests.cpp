#include "c6/quests.hpp"
#include "c6/decision_expiry.hpp"
#include "c6/civics.hpp"
#include "c6/starting_grants.hpp"
#include "c6/eras.hpp"
#include "c6/game_instance.hpp"
#include "c6/world_turn.hpp"
#include "c6/great_grants.hpp"
#include "c6/player_events.hpp"
#include "construction_fixture.hpp"

#include <array>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {
using namespace c6::quests;
using c6::influence::CivilizationLevel;

void Check(bool condition, const char* why) {
    if (!condition) throw std::runtime_error(why);
}

struct Envoys : c6::influence::EnvoyEffects {
    Id received = 0;
    std::string order;
    Id GetSuzerain(Id) const override { return none; }
    Id GetTokensReceived(Id, Id) const override { return received; }
    Id GetVirtualTokensReceived(Id, Id) const override { return 0; }
    Id GetCurrentGovernment(Id) const override { return none; }
    bool HasAnyRoute(Id, Id) const override { return false; }
    Id GetReligionInMajorityOfCities(Id) const override { return none; }
    void ChangeTokensReceived(Id to, Id from, Id delta) override {
        Check(to == 1 && from == 0, "free envoy direction");
        received += delta;
    }
    void LogTokenGiven(Id, Id, bool) override { order += 'E'; }
};

struct Game {
    c6::world::Quests records;
    c6::Random rng;
    Envoys envoys;
    Manager m{records, rng, envoys};
    c6::influence::Player owners[4]{};
    c6::influence::PlayerInfluence influence{};
    Player& actor = m.players[0];
    Player& client = m.players[1];

    Game() {
        for (Id i = 0; i < 4; ++i) {
            owners[i] = {i, true, CivilizationLevel{i % 2 == 0, i % 2 != 0}};
            auto& p = m.players[i];
            p.quests.Initialize(owners[i], true);
            p.influence = &influence;
            p.met.set();
            p.era = 1;
        }
        rng.Initialize(1);
        m.turn = 11;
        m.ever_alive = {3, 2, 1, 0};
    }
};

void TestPlayer() {
    PlayerQuests q;
    Check(!q.parent && q.archive_id == 0xffffffffu, "player quests start detached");
    c6::influence::Player p{7, true, CivilizationLevel{true, false}};
    q.Initialize(p, true);
    Check(&q.GetPlayer() == &p && q.archive_id == 0x1e0007, "participant archive");
    Check(!q.CanProposeQuests() && q.CanCompleteQuests(), "major role");
    p.level = CivilizationLevel{false, true};
    q.Reset();
    q.DoTurn();
    Check(q.archive_id == 0x1e0007 && q.CanProposeQuests() && !q.CanCompleteQuests(),
          "player quest turn and reset preserve binding");
    p.alive = false;
    Check(!q.CanProposeQuests(), "dead proposer");
    q.Uninitialize();
    Check(q.archive_id == 0xffffffffu && &q.GetPlayer() == &p, "only clears archive");
    p.id = 18;
    q.Initialize(p, false);
    Check(q.archive_id == 0xffffffffu && q.GetPlayer().id == 18, "nonparticipant");
}

void TestConstructors() {
    BaseQuest base;
    TrainUnitType unit;
    TriggerTechBoost tech;
    TriggerCivicBoost civic;
    auto empty = [](const Listeners& listeners, std::size_t count) {
        return listeners.handles.size() == count &&
            std::ranges::none_of(listeners.handles, [](const auto& handle) { return bool(handle); });
    };
    Check(empty(base, 2) && empty(unit, 5) && unit.kind == Kind::train_unit &&
          empty(tech, 4) && tech.kind == Kind::tech_boost && empty(civic, 4) &&
          civic.kind == Kind::civic_boost, "base and specific handles start disconnected");

    c6::world::Quests records{{NewQuest()}, {NewQuest()}};
    Envoys envoys;
    c6::Random rng;
    Manager manager{records, rng, envoys};
    Check(empty(manager.manager_listeners, 3) && !manager.assigned &&
          manager.archive_id == 0x8ffffu && !manager.EditParent() && manager.logic.empty() &&
          !manager.fallback && !manager.size() && !manager.GetCount() && records.current.empty() &&
          records.completed.empty() && !rng.calls, "manager archive, empty history and listeners");
    auto& current = manager.GetCurrentQuestData();
    current.push_back({1,1,0,0,0,4,-1,-1,-1});
    Check(&current == &records.current && manager.HasActiveQuestFromPlayer(0, 1, 0),
          "editable current quests alias the world");
}

void TestRegisteredGame() {
    namespace cc = c6::components;
    using c6::initialization::MakeHash;
    c6::test::ConstructionFixture fixture;
    cc::Context context;
    cc::Game owner{context, {}, fixture.config, fixture.map_rng, fixture};
    auto& state = *owner.state;
    state.game.signals = c6::initialization::make_signals();
    auto& live = state.game.GetSignals();
    live.build = &fixture.builder;
    Envoys envoys;
    Manager m{state.world.quests, state.gameplay, envoys};
    state.gameplay.Initialize(7);
    c6::influence::Player actor{0, true, CivilizationLevel{true, false}};
    c6::influence::Player client{1, true, CivilizationLevel{false, true}};
    c6::influence::PlayerInfluence influence;
    m.players[0].quests.Initialize(actor, true);
    m.players[0].influence = &influence;
    m.players[1].quests.Initialize(client, true);
    m.players[0].met.set(1);
    m.players[1].met.set(0);
    m.definitions = {MakeHash("QUEST_SEND_TRADE_ROUTE"), MakeHash("QUEST_TRAIN_UNIT_TYPE"),
                     MakeHash("QUEST_TRIGGER_TECH_BOOST"), MakeHash("QUEST_TRIGGER_CIVIC_BOOST"),
                     MakeHash("QUEST_ZONE_DISTRICT_TYPE"), MakeHash("QUEST_CLEAR_BARBARIAN_CAMP")};
    cc::QuestsComponent::RegisterComponent(owner, "GameQuests",
        [&] { return std::make_unique<cc::QuestsComponent>(m); });
    Check(!Manager::Get(owner), "factory alone is not a component");
    owner.AddComponent(owner.factories.at(owner.quests_index).create(), "GameQuests");
    state.game.InitializeBaseComponents();
    Check(Manager::Get(owner) == &m && m.EditParent() == &owner &&
          m.era_signal == EraSignal::player && !live.player_era_changed.Empty() &&
          live.game_era_changed.Empty(), "registered manager subscribes to player eras");
    Check(dynamic_cast<TrainUnitType*>(m.logic[1].get()) &&
          dynamic_cast<TriggerTechBoost*>(m.logic[2].get()) &&
          dynamic_cast<TriggerCivicBoost*>(m.logic[3].get()), "registered concrete quest types");
    auto& list = state.world.quests.current;
    state.game.SetCurrentGameTurn(9);
    live.players_met.Emit(1, 0);
    Check(list.size() == 1 && list[0].type == 0 && list[0].state == 1 &&
          state.gameplay.calls == 1, "contact selects the only eligible live quest");
    state.game.SetCurrentGameTurn(10);
    live.route_started.Emit({0, 9}, {1, 4});
    Check(list[0].state == 2 && envoys.received == 1 && list[0].started == 9 &&
          list[0].completed == 10, "live trade route gives one envoy on the current turn");
    state.world.quests.DoTurn();
    Check(list.empty() && state.world.quests.completed.size() == 1, "world archives the live result");
    for (Id type : {1, 2, 3}) list.push_back({1,1,0,type,type,4,-1,5,-1});
    c6::initialization::StartingUnit unit{0, 5, 9};
    live.unit_created.Emit(&unit, nullptr);
    live.tech_researched.Emit(0, 5);
    live.civic_culturevated.Emit(0, 5);
    Check(list[0].state == 2 && list[1].state == 3 && list[2].state == 3 &&
          envoys.received == 2 && state.gameplay.calls == 1, "unit reward then acquisition cancellations");
    list[1].state = 1;
    live.war_declared.Emit(0, 1, 0, false);
    Check(list[1].state == 3, "live war cancels");
    list[2].state = 1;
    live.player_destroyed.Emit(1);
    Check(list[2].state == 3, "live destruction cancels");
    list.push_back({1,1,0,4,4,4,-1,2,-1});
    c6::plot_yield::DistrictState district_state{2};
    c6::DistrictWork district{district_state, fixture.p->index};
    live.district_constructed.Emit(&district, false);
    Check(list.back().state == 2 && envoys.received == 3, "live district uses plot ownership");
    list.push_back({1,1,0,5,5,4,-1,-1,-1});
    m.map = &fixture.map;
    m.players[1].capital = Capital{{5,6}, none};
    m.camp = 2;
    unit.operations.location = fixture.p->location;
    live.improvement_destroyed_by_unit.Emit(2, &unit);
    Check(list.back().state == 2 && envoys.received == 4 && state.gameplay.calls == 1,
          "live unit clears camp near client");
    state.game.lists.ever_alive = {1, 0};
    state.world.quests.completed.clear();
    live.player_era_changed.Emit(0, 0, 1);
    Check(list.size() == 6 && list.back().state == 1 && state.gameplay.calls == 2,
          "player era event reads the current ever-alive list");
    owner.UninitializeComponents();
    Check(live.players_met.Empty() && live.player_era_changed.Empty() && live.unit_created.Empty() &&
          live.tech_researched.Empty() && live.civic_culturevated.Empty() && live.war_declared.Empty() &&
          live.player_destroyed.Empty() && live.route_started.Empty() && live.district_constructed.Empty() &&
          live.improvement_destroyed_by_unit.Empty(), "component teardown disconnects");
    owner.AddComponent(std::make_unique<cc::Component>(), "GameEras");
    state.game.InitializeBaseComponents();
    Check(!live.game_era_changed.Empty() && live.player_era_changed.Empty(), "world era component wins");
    live.game_era_changed.Emit(0, 1);
    Check(list.size() == 1 && list.front().actor == 0 && state.gameplay.calls == 3,
          "world era event reads the current roster");
    owner.quests_index = 1;
    Check(!Manager::Get(owner), "unrelated component rejected");
    owner.UninitializeComponents();
}

void TestRegistration() {
    using c6::initialization::MakeHash;
    Game g;
    auto& m = g.m;
    auto& list = g.records.current;
    const std::vector<Hash> collection{
        MakeHash("QUEST_RECRUIT_GREAT_PERSON_CLASS"), MakeHash("QUEST_TRIGGER_CIVIC_BOOST"),
        MakeHash("QUEST_TRIGGER_TECH_BOOST"), MakeHash("QUEST_ZONE_DISTRICT_TYPE"),
        MakeHash("QUEST_TRAIN_UNIT_TYPE"), MakeHash("QUEST_CLEAR_BARBARIAN_CAMP"),
        MakeHash("QUEST_SEND_TRADE_ROUTE"), MakeHash("QUEST_CONVERT_CAPITAL_TO_RELIGION")};
    m.Initialize(collection, true);
    Check(m.size() == 8 && m.GetCount() == 8, "quest catalog includes all definitions");
    Check(m.GetIndex(0) == 0 && m.GetTypeIndex(7) == 7 && m.GetTypeIndex(8) == none &&
          m.GetIndex(collection[6]) == 6 && m.GetTypeIndex(0xffff1234) == none,
          "collection index, reserved range and hash lookup");
    Check(m.Find(3) == &m.definitions[3] && m.Find(collection[6]) == &m.definitions[6] &&
          !m.Find(0xffff1234), "quest lookup by index or hash");
    Check(m.MatchesType(6, m.logic[6]) && !m.MatchesType(6, m.logic[5]) &&
          !m.MatchesType(6, m.fallback), "find the selected logic by type");
    Check(m.logic.size() == 8 && !m.fallback && m.archive_id == 0x8ffffu,
          "one slot per definition");
    std::vector<Id> reports;
    m.report = [&](const Quest& q) { reports.push_back(q.type); };
    for (Id i = 0; i < 8; ++i) {
        Check(m.logic[i] && static_cast<Id>(m.logic[i]->kind) == 7 - i, "assignment by index");
        list.push_back({1,1,0,i,i,0,-1,0,-1});
    }
    m.signals.war.Emit(0, 1);
    Check(reports == std::vector<Id>{7,6,5,4,3,2,1,0}, "war callbacks in registration order");
    m.ResetLogic();
    for (auto& q : list) q.state = 1;
    m.signals.destroyed.Emit(1);
    Check(reports.size() == 8 && !m.logic[0] && !m.logic[7], "reset removes base listeners");
    m.AllocateAndRegisterConversion(none);
    m.AllocateAndRegisterConversion(9);
    Check(!m.fallback, "negative and beyond default ignored");
    m.AllocateAndRegisterConversion(8);
    Check(m.fallback && m.fallback->kind == Kind::conversion, "size selects default slot");
    m.ResetLogic();
    m.AllocateAndRegisterConversion(7);
    m.AllocateAndRegisterTradeRoute(6);
    m.AllocateAndRegisterCamp(5);
    m.AllocateAndRegisterUnit(4);
    m.AllocateAndRegisterDistrict(3);
    m.AllocateAndRegisterTechBoost(2);
    m.AllocateAndRegisterCivicBoost(1);
    m.AllocateAndRegisterGreatPerson(0);
    m.AllocateAndRegisterConversion(7);
    reports.clear();
    m.signals.destroyed.Emit(0);
    Check(!m.fallback && reports == std::vector<Id>{6,5,4,3,2,1,0,7},
          "replacement drops earlier callback, destruction follows new order");
    const Unit units[] = {{true,5,0,0,1,none,none,{1}}, {true,8,0,0,1}};
    m.units = units;
    g.actor.trainable = {true,true};
    reports.clear();
    for (auto& q : list) q.state = 1;
    m.signals.technology.Emit(0, 0);
    list[4].state = 1;
    m.signals.civic.Emit(0, 0);
    Check(reports == std::vector<Id>{4,2,4,1}, "unit cancellation precedes each boost cancellation");

    m.UnsubscribeFromSignals();
    Check(!m.meeting_signal && m.era_signal == EraSignal::disabled, "manager disconnected");
    m.signals.met.Emit(1, 2);
    Check(!g.rng.calls && list.size() == 8, "meeting listener removed");
    m.SubscribeToSignals();
    m.world_builder = true;
    m.UnsubscribeFromSignals();
    Check(m.meeting_signal, "world builder unsubscribe returns early");
    m.world_builder = false;
    m.assigned = 10;
    g.records.completed = list;
    m.Uninitialize();
    Check(!m.meeting_signal && m.logic.empty() && m.archive_id == 0xffffffffu &&
          !m.assigned && list.empty() && g.records.completed.empty(), "full uninitialization");
    m.Initialize({collection[6], MakeHash("QUEST_UNKNOWN")}, false);
    Check(!m.game_present && !m.meeting_signal && m.logic[0] && !m.logic[1] &&
          m.GetType(Kind::conversion) == none, "missing definition leaves null slot");
    bool rejected = false;
    try { m.AttemptNewQuests(1, 0); } catch (const std::logic_error&) { rejected = true; }
    Check(rejected && !g.rng.calls && list.empty(), "unknown quest fails before selection");
}

void TestQuestListeners() {
    Game g;
    auto& m = g.m;
    auto& list = g.records.current;
    m.world_builder = true;
    m.Initialize({Kind::conversion, Kind::trade_route, Kind::clear_camp, Kind::train_unit,
                  Kind::district, Kind::tech_boost, Kind::civic_boost, Kind::great_person});
    m.signals.met.Emit(1, 0);
    Check(list.empty() && !m.meeting_signal && m.logic[1], "world builder keeps quest listeners");
    for (Id i = 0; i < 8; ++i) list.push_back({1,1,0,i,i,0,-1,3,-1});
    m.signals.trade_route.Emit(0, 1);
    Check(list[1].state == 2, "quest listeners independent of manager subscriptions");
    for (auto& q : m.logic) q->Clear();
    list[1].state = 1;
    m.signals.trade_route.Emit(0, 1);
    Check(list[1].state == 1, "specific listener released");
    m.SubscribeConversion(*m.logic[0]);
    m.SubscribeTradeRoute(*m.logic[1]);
    m.SubscribeCamp(*m.logic[2]);
    m.SubscribeUnit(*m.logic[3]);
    m.SubscribeDistrict(*m.logic[4]);
    m.SubscribeTechBoost(*m.logic[5]);
    m.SubscribeCivicBoost(*m.logic[6]);
    m.SubscribeGreatPerson(*m.logic[7]);
    c6::Map map{16, 12, true, false};
    m.map = &map;
    g.client.capital = Capital{{2,2}, 1};
    m.camp = 4;
    c6::great_people::GreatPeople people;
    m.people = &people;
    std::vector<Id> reports;
    m.report = [&](const Quest& q) { reports.push_back(q.type); };
    m.signals.religion.Emit(1, true, 3);
    m.signals.trade_route.Emit(0, 1);
    m.signals.improvement.Emit(4, 0, {1,2});
    m.signals.unit.Emit(0, 3);
    m.signals.district.Emit(0, 3);
    m.signals.tech_boost.Emit(0, 3);
    m.signals.civic_boost.Emit(0, 3);
    m.signals.great_person.Emit(0, true, 3);
    Check(reports == std::vector<Id>{0,1,2,3,4,5,6,7} && g.envoys.received == 9 &&
          !g.rng.calls, "each specific listener completes its own quest without a draw");
    m.SubscribeQuest(*m.logic[3]);
    list[3].state = 1;
    m.signals.war.Emit(1, 0);
    Check(list[3].state == 3, "base registration restores war listener");
    list[3].state = 1;
    m.signals.unit.Emit(0, 3);
    Check(list[3].state == 2, "base registration also restores unit listener");
}

struct EraGame : c6::test::ConstructionFixture {
    c6::great_people::GreatPeople people;
    c6::score::Eras scores;
    c6::eras::GameEras eras{game, people, techs, culture, scores};

    EraGame() {
        eras.Reset();
        eras.commemorations.resize(2);
        eras.choices[2].remaining = 1;
        game.players[2].id = 2;
    }
};

void TestCommemorationRequirement() {
    using namespace c6::requirements;
    EraGame f;
    auto& world = f.eras;
    auto& turns = f.processor;
    CommemorationAvailable notice{2};
    c6::DecisionSources sources{.eras = &world};
    c6::PlayerDecisions owner{.player = 2, .sources = &sources};
    c6::NotificationManager notifications;
    const c6::AutoDecision definition{c6::DecisionType::CommemorationAvailable, 1, false};
    auto first = notifications.Create(definition, owner, {});
    auto active = notifications.Create(definition, owner, {});
    auto pool = first->pool;
    first->Release();
    Check(pool->available.size() == 1 && active->pool == pool, "released commemoration in pool");
    CommemorationAvailable::Unregister(*pool);
    CommemorationAvailable::Unregister(*pool);
    Check(pool->available.empty() && active->pool == pool && active->GetEndTurnBlocking(owner) == 0x31782ea7,
          "unregister clears only unused records");
    c6::Notification record;
    record.InitializeDecision(c6::DecisionType::CommemorationAvailable, owner);
    Check(record.GetEndTurnBlocking(owner) == 0x31782ea7, "remaining commemoration blocker");
    Check(!notice.IsExpired(world) && notice.IsValidForPhase(turns), "one choice, no phase");
    turns.phase = 0;
    turns.phases[0].segment->tactical = false;
    Check(!notice.IsValidForPhase(turns), "commemoration requires tactical phase");
    turns.phases[0].segment->tactical = true;
    turns.phases[0].segment->strategic = false;
    Check(notice.IsValidForPhase(turns), "strategic commands irrelevant");

    PlayerSignals signals;
    PlayerAlwaysAllowedCommemorationQuest::Begun begun;
    PlayerView context{f.game.players[2]};
    Parameters params{std::make_shared<Definition>(), std::make_shared<ModifierObject>(100),
                      std::make_shared<ModifierObject>(101)};
    bool player_present = true, game_interface = true;
    Id tests = 0;
    PlayerQueries queries{signals,
        [&](const Object& o) { return o == params.context ? 2 : 1; },
        [&](Id id) { return id == 2 && player_present ? &context : nullptr; },
        nullptr, nullptr, nullptr,
        [&](const Object& o) {
            ++tests;
            return game_interface && o == params.context ? &world : nullptr;
        }};
    AdjustPlayerAlwaysAllowCommemorationQuestCount effect;
    Check(effect.Initialize(-257) && effect.amount == -2 && effect.Initialize() && !effect.amount &&
          effect.Initialize(511) && effect.amount == 1, "signed Q8 count and zero default");
    f.game.game_attached = false;
    Check(!effect.Apply(world, 2) && !effect.Remove(world, 2) && !world.always_allowed[2] &&
          notice.IsExpired(world), "missing game guard");
    f.game.game_attached = true;
    {
        PlayerAlwaysAllowedCommemorationQuest requirement(queries, begun);
        Check(begun.Empty() && !requirement.IsActive() && !requirement.GetDefinition(),
              "requirement constructor leaves the signal detached");
        Check(requirement.Initialize(params) && requirement.OnInitialize(params) &&
              requirement.Test() == NotMet, "zero count and replacement subscription");
        Check(effect.Apply(world, 2) && requirement.Test() == Met && !requirement.IsMet(),
              "permission change awaits signal");
        game_interface = false;
        Check(requirement.Test() == NotMet, "missing game interface");
        game_interface = true;
        f.game.game_attached = false;
        Check(requirement.Test() == NotMet, "detached game");
        f.game.game_attached = true;
        player_present = false;
        Check(requirement.Test() == NotMet, "unresolved context player");
        tests = 0;
        requirement.OnCommemorationBegun(0, 2);
        player_present = true;
        begun.Emit(2, 1);
        Check(tests == 0 && !requirement.IsMet(), "missing and unrelated player events ignored");
        world.effects.commemorated = [&](Id type, Id player) { begun.Emit(type, player); };
        world.Commemorate(2, 0);
        Check(tests == 1 && requirement.IsMet() && notice.IsExpired(world) &&
              record.GetEndTurnBlocking(owner) == 0,
              "matching event forwards player once after remaining choices change");
        Check(effect.Remove(world, 2) && world.always_allowed[2] == 0, "count removed");
        requirement.OnCommemorationBegun(none, 2);
        Check(!requirement.IsMet() && tests == 2, "matching player invalidates for any type");
    }
    begun.Emit(0, 2);
    Check(tests == 2 && !f.gameplay.calls, "destruction disconnects listener without RNG");
}

void TestCommemorationEffects() {
    namespace mods = c6::modifiers;
    EraGame f;
    mods::ModifierSystem system;
    auto owner = std::make_shared<mods::ModifierObject>(100);
    Id requests = 0;
    constexpr Hash hash = 0x98123456u;
    const CommemorationDefinition rows[] = {{hash, {"second", "missing", "", "first"}},
                                            {0x8123, {"missing"}}};
    CommemorationEffects effects{system, rows, [&](Id player, Id subtype, Id value) {
        ++requests;
        Check(player == 2 && subtype == 5 && static_cast<Hash>(value) == hash,
              "commemoration owner uses player subtype and hash");
        return owner;
    }};
    Check(effects.At(0) == rows && effects.At(1) == rows + 1 && !effects.At(2) &&
          !effects.At(UINT32_MAX) && !effects.At(hash), "At accepts indices only");
    Check(effects.Find(1) == &rows[1] && effects.Find(hash) == rows && !effects.Find(42) &&
          !effects.MakeObject(2, 42) && effects.MakeObject(2, static_cast<Id>(hash)) == owner,
          "commemoration index and hash resolution");
    effects.OnCommemorationBegun_AttachGameEffects(none, 2);
    effects.OnCommemorationBegun_AttachGameEffects(0, none);
    effects.OnCommemorationBegun_AttachGameEffects(42, 2);
    effects.OnCommemorationBegun_AttachGameEffects(1, 2);
    effects.OnCommemorationEnded_DetachGameEffects(0, none);
    effects.OnCommemorationEnded_DetachGameEffects(none, 2);
    Check(requests == 1, "rejected or empty joins skip object creation");

    auto factory = std::make_shared<mods::EffectFactory>();
    AdjustPlayerAlwaysAllowCommemorationQuestCount adjustment;
    adjustment.Initialize(256);
    std::vector<std::string> attached;
    factory->create = [&](const mods::Definition& definition, const mods::Object& object) {
        Check(object == owner, "same owner for each definition");
        attached.push_back(definition->id);
        mods::Effect effect;
        effect.apply = [&](const mods::Object&, Id) {
            system.ClearAllModifierDefinitions();
            return adjustment.Apply(f.eras, 2);
        };
        effect.remove = [&](const mods::Object&, Id) { return adjustment.Remove(f.eras, 2); };
        return effect;
    };
    system.GetLibrary().factories.emplace(0,
        std::make_shared<mods::DynamicModifierFactory>(mods::Resolve{}, nullptr, factory));
    for (const auto* name : {"second", "first"}) {
        auto definition = std::make_shared<mods::SimpleModifierDefinition>();
        definition->id = name;
        system.AddModifierDefinition(definition);
    }
    f.eras.effects.commemorated = [&](Id type, Id player) {
        effects.OnCommemorationBegun_AttachGameEffects(type, player);
    };
    f.eras.effects.uncommemorated = [&](Id type, Id player) {
        effects.OnCommemorationEnded_DetachGameEffects(type, player);
    };
    f.eras.Commemorate(2, 0);
    Check(requests == 2 && attached == std::vector<std::string>{"first","second"} &&
          f.eras.always_allowed[2] == 2 && owner->GetOwnedModifiers().size() == 2,
          "collect definitions before activation and attach by modifier ID");
    bool destroyed = false;
    owner->GetOnDestroyed().Subscribe([&](const mods::Object& obj) {
        destroyed = obj == owner && !f.eras.always_allowed[2];
    });
    f.eras.UncommemorateAll(2);
    Check(requests == 3 && destroyed && system.GetAllModifiers().empty() && !f.gameplay.calls,
          "commemoration end destroys the same owner after removing both effects");
}

void TestSelection() {
    Game g;
    auto& m = g.m;
    auto& list = g.records.current;
    auto& history = g.records.completed;
    Check(NewQuest() == Quest{0,-1,-1,-1,-1,-1,-1,-1,-1}, "blank record");
    std::vector<Id> choices{2, 3, 4};
    c6::Random r;
    r.Initialize(17);
    Check(RemoveAtRandom(choices, r) == 3 && choices == std::vector<Id>{2, 4} &&
          r.seed == 0x5e2b6576 && r.calls == 1, "uniform removal");
    m.Initialize({Kind::conversion, Kind::trade_route});
    Check(m.meeting_signal && m.era_signal == EraSignal::game && m.GetType(Kind::trade_route) == 1 &&
          m.GetType(Kind::great_person) == none, "definition order and game era signal");
    g.actor.created_religion = true;
    g.actor.religion = 5;
    g.client.capital = Capital{{2, 2}, 2};
    const auto legal = [&](Id a, Id b) { return m.IsValidToStartQuest(Kind::trade_route, a, b); };
    Check(legal(1, 0) && !legal(0, 1) && !legal(1, 1) && !legal(none, 0) && !legal(1, none) &&
          !legal(1, 3) && !m.IsValidToStartQuest(Kind::district, 1, 0), "base guards");
    g.owners[0].alive = false;
    Check(!legal(1, 0), "actor dead");
    g.owners[0].alive = true;
    g.client.met.reset(0);
    Check(!legal(1, 0), "proposer must have met actor");
    g.client.met.set(0);
    g.client.at_war.set(0);
    m.AttemptNewQuests(1, 0);
    Check(list.empty() && g.rng.calls == 0, "war prevents all candidates");
    g.client.at_war.reset(0);

    history = {{2, 1, 0, 1, 7, 2, 3, -1, -1}, {2, 1, 0, 0, 5, 4, 8, 5, -1},
               {2, 1, 0, 1, 6, 1, 8, -1, -1}, {2, 3, 0, 1, 4, 2, 9, -1, -1}};
    m.assigned = 8;
    m.report = [&](const Quest& q) {
        Check(list.empty() && m.assigned == 9 && q.id == 8, "id before start, insert after report");
    };
    m.AttemptNewQuests(1, 0);
    m.report = {};
    Check(list == std::vector<Quest>{{1, 1, 0, 1, 8, 11, -1, -1, -1}} &&
          g.rng.seed == 0x41c67ea6 && g.rng.calls == 1,
          "first latest tie excludes conversion and singleton still consumes RNG");
    Check(m.CountActiveQuestsFromPlayer(0, 1) == 1 && m.CountActiveQuestsFromPlayer(1, 0) == 0 &&
          m.HasActiveQuestFromPlayer(0, 1, 1) && !m.HasActiveQuestFromPlayer(0, 1, 0),
          "active query order");
    m.AttemptNewQuests(1, 0);
    Check(list.size() == 1 && g.rng.calls == 1, "one concurrent quest per directed pair");
    m.Reset();
    Check(!m.assigned && list.empty() && history.empty() && m.logic.size() == 2 && !m.logic[0] && !m.logic[1], "manager reset");
    m.Initialize({Kind::trade_route});
    Id count = 0;
    m.outgoing_routes = [&](Id from, Id to) {
        Check(from == 0 && to == 1, "trade direction");
        return count++;
    };
    m.AttemptNewQuests(1, 0);
    Check(list == std::vector<Quest>{NewQuest()} && m.assigned == 1 && count == 2 &&
          g.rng.calls == 2, "revalidation failure appends blank record");
    m.outgoing_routes = {};
    m.Initialize({Kind::trade_route, Kind::conversion});
    m.assigned = std::numeric_limits<Id>::max();
    g.rng.Initialize(3);
    m.AttemptNewQuests(1, 0);
    Check(list.front().type == 1 && list.front().primary == 5 && g.rng.seed == 0xc5531b80 &&
          m.assigned == std::numeric_limits<Id>::min(), "collection order and id wrap");
}

void TestSignals() {
    Game g;
    auto& m = g.m;
    auto& list = g.records.current;
    m.world_builder = true;
    m.SubscribeToSignals();
    Check(!m.meeting_signal && m.era_signal == EraSignal::disabled, "world builder skips signal subscription");
    m.world_builder = false;
    m.game_present = false;
    m.SubscribeToSignals();
    Check(!m.meeting_signal && m.era_signal == EraSignal::disabled && !m.IsTradeRouteValid(1, 0), "missing game");
    m.game_present = true;
    m.game_eras = false;
    m.Initialize({Kind::trade_route});
    Check(m.meeting_signal && m.era_signal == EraSignal::player, "fallback era signal");
    m.OnPlayersMet(none, 1);
    m.OnPlayersMet(0, 2);
    Check(list.empty() && !g.rng.calls, "missing endpoint and major-major meeting");
    g.owners[0].level = g.owners[1].level = CivilizationLevel{true, true};
    m.signals.met.Emit(0, 1);
    Check(list.size() == 2 && list[0].client == 0 && list[1].client == 1 &&
          list[1].id == 1 && g.rng.calls == 2, "meeting attempts in both directions");
    g.owners[0].level = CivilizationLevel{true, false};
    g.owners[1].level = CivilizationLevel{false, true};
    m.Initialize({Kind::trade_route});
    m.signals.game_era.Emit(2, 2);
    Check(list.empty(), "game era disconnected in player mode");
    m.signals.player_era.Emit(0, 2, 2);
    Check(list.size() == 2 && list[0].client == 3 && list[1].client == 1 &&
          list[0].actor == 0 && list[1].actor == 0, "only changing actor receives attempts");
    m.game_eras = true;
    m.Initialize({Kind::trade_route});
    m.signals.player_era.Emit(0, 2, 3);
    Check(list.empty(), "previous player era listener released");
    m.signals.game_era.Emit(3, 3);
    Check(list.size() == 4 && list[0].client == 3 && list[0].actor == 2 &&
          list[1].client == 3 && list[1].actor == 0 && list[2].client == 1 &&
          list[2].actor == 2 && list[3].client == 1 && list[3].actor == 0 &&
          g.rng.calls == 8, "ever alive order, client outer loop");
    m.OnGameEraChanged(2, 3);
    m.OnPlayerChangeEra(0, 2, 3);
    Check(g.rng.calls == 8, "existing assignments block direct era callbacks");
    m.OnWarDeclared(Kind::trade_route, 0, 1);
    m.OnWarDeclared(Kind::trade_route, 3, 2);
    Check(list[0].state == 3 && list[1].state == 1 && list[2].state == 1 &&
          list[3].state == 3, "either war direction");
    m.OnPlayerDestroyed(Kind::trade_route, 3);
    m.OnPlayerDestroyed(Kind::trade_route, 2);
    Check(list[1].state == 3 && list[2].state == 3, "either role destroyed");
    g.records.DoTurn();
    Check(list.empty() && g.records.completed.empty(), "cancelled records never enter history");
}

void TestLifecycle() {
    Game g;
    auto& m = g.m;
    m.Initialize({Kind::trade_route});
    auto q = NewQuest();
    m.outgoing_routes = [](Id, Id) { return 1; };
    Check(!m.IsTradeRouteValid(1, 0), "existing route");
    m.StartQuest(Kind::trade_route, q, 1, 0, 3);
    Check(q == NewQuest(), "invalid start leaves data intact");
    m.outgoing_routes = {};
    m.report = [&](const Quest& row) { g.envoys.order += char('0' + row.state); };
    m.notify = [&](const Quest&) { g.envoys.order += 'N'; };
    m.StartQuest(Kind::trade_route, q, 1, 0, 3);
    m.StartQuest(Kind::trade_route, q, 1, 0, 4);
    Check(q.id == 3 && q.state == 1 && g.envoys.order == "1N", "start once");
    g.influence.duplicate_first_tokens = 1;
    m.turn = 23;
    Check(m.CompleteQuest(q) && !m.CompleteQuest(q) && q.state == 2 && q.completed == 23 &&
          g.envoys.received == 2 && g.envoys.order == "1N2NE" &&
          g.influence.tokens_to_give == 0, "report, notify, free envoy with first-token bonus");
    m.CancelQuest(q);
    Check(q.state == 2, "finished quests cannot be cancelled");
    g.client.blocked_from.set(0);
    m.GiveQuestReward(q);
    Check(g.envoys.received == 2, "blocked free token rejected");
    g.client.blocked_from.reset(0);
    m.GiveQuestReward(q);
    Check(g.envoys.received == 3, "recipient receives free token");
    q.state = 1;
    q.completed = none;
    m.CancelQuest(q);
    Check(q.state == 3 && q.completed == none && !m.CompleteQuest(q) &&
          g.envoys.order == "1N2NEE3", "cancel only reports");
    m.signals.met.Emit(0, 1);
    m.OnTradeRouteStarted(1, 0);
    m.OnTradeRouteStarted(0, none);
    Check(g.records.current.front().state == 1, "wrong destination");
    m.OnTradeRouteStarted(0, 1);
    Check(g.records.current.front().state == 2 && g.records.completed.empty() &&
          g.envoys.received == 4, "reward before cleanup");
    g.records.DoTurn();
    m.OnPlayersMet(1, 0);
    Check(g.records.current.empty() && g.records.completed.size() == 1 && g.rng.calls == 1,
          "no fallback when last completed is sole valid candidate");
}

void TestConversionAndCamp() {
    Game g;
    auto& m = g.m;
    auto& list = g.records.current;
    m.Initialize({Kind::conversion, Kind::clear_camp});
    auto q = NewQuest();
    m.StartConversion(q, 0);
    Check(q.primary == none && !m.IsConversionValid(1, 0), "no religion");
    g.actor.created_religion = true;
    g.actor.religion = 4;
    Check(!m.IsConversionValid(1, 0) && !m.GetClientLocation(1).IsValid(), "no capital");
    g.client.capital = Capital{{1, 7}, 4};
    Check(!m.IsConversionValid(1, 0), "already converted");
    g.client.capital->majority = 5;
    m.StartConversion(q, 0);
    Check(m.IsConversionValid(1, 0) && q.primary == 4, "target is actor religion");
    m.AttemptNewQuests(1, 0);
    m.OnCityChangesReligion(1, false, 4);
    m.OnCityChangesReligion(1, true, 3);
    Check(list.front().state == 1, "need matching capital and religion");
    m.OnCityChangesReligion(1, true, 4);
    Check(list.front().state == 2 && g.envoys.received == 1, "capital conversion");

    m.Initialize({Kind::clear_camp});
    const c6::Map map{20, 16, true, false};
    m.map = &map;
    std::vector<Id> plots(map.GetPlotCount(), none);
    m.improvements = plots;
    const c6::PlotCoord near{16, 7}, far{15, 7};
    Check(m.GetMaximumCampDistance() == 5 && m.GetClientLocation(1) == c6::PlotCoord{1, 7} &&
          !m.IsCampNearClient(1, near), "no camp type");
    m.camp = 9;
    plots[map.GetPlotIndex(far)] = 9;
    Check(m.IsCampNearClient(1, near) && !m.IsCampNearClient(1, far) &&
          !m.IsAnyCampNearClient(1), "wrapped radius five");
    plots[map.GetPlotIndex(near)] = 9;
    Check(m.IsAnyCampNearClient(1), "nearby camp");
    m.AttemptNewQuests(1, 0);
    m.OnImprovementDestroyedByUnit(9, 2, near);
    m.OnImprovementDestroyedByUnit(8, 0, near);
    m.OnImprovementDestroyedByUnit(9, 0, far);
    Check(list.front().state == 1, "other camp remains");
    plots[map.GetPlotIndex(near)] = none;
    m.OnImprovementDestroyedByUnit(9, 2, near);
    Check(list.front().state == 3, "rival cleared last nearby camp");
    plots[map.GetPlotIndex(near)] = 9;
    m.AttemptNewQuests(1, 0);
    plots[map.GetPlotIndex(near)] = none;
    m.OnImprovementDestroyedByUnit(9, 0, near);
    Check(list.back().state == 2 && g.envoys.received == 2, "actor completion precedes rescan");
}

void TestBoosts() {
    Game g;
    auto& m = g.m;
    auto& list = g.records.current;
    m.Initialize({Kind::tech_boost, Kind::civic_boost});
    c6::research::GameTechs techs;
    c6::civics::GameCulture civics;
    for (Id i = 0; i < 7; ++i) {
        const Id era = i == 5 ? 0 : i == 6 ? none : 1;
        techs.definitions.push_back({50, era});
        techs.nodes.push_back({i});
        civics.definitions.push_back({50, era});
        civics.nodes.push_back({i});
        if (i != 2) {
            techs.boosts.push_back({i, 40});
            civics.boosts.push_back({i, 40});
        }
    }
    techs.iteration = civics.iteration = {3, 0};
    c6::research::PlayerTechs research{techs};
    c6::civics::PlayerCulture culture{civics};
    m.techs = &techs;
    m.culture = &civics;
    g.actor.techs = &research;
    g.actor.culture = &culture;
    research.acquired[1] = culture.acquired[1] = true;
    research.boost_triggered[4] = culture.boost_triggered[4] = true;
    Check(m.IsTechBoostValid(0, 3) && !m.IsTechBoostValid(0, 2) &&
          m.IsAnyTechBoostValid(0) && m.FindValidTechBoosts(0) == std::vector<Id>{0, 3},
          "Eureka definition order, excludes known, triggered, missing, wrong era");
    Check(m.IsCivicBoostValid(0, 3) && !m.IsCivicBoostValid(0, 4) &&
          m.IsAnyCivicBoostValid(0) && m.FindValidCivicBoosts(0) == std::vector<Id>{0, 3},
          "inspiration uses same era rule");
    auto q = NewQuest();
    m.StartTechBoost(q, 0);
    Check(q.primary == 0 && g.rng.calls == 1, "direct tech roll");
    m.StartCivicBoost(q, 0);
    Check(q.primary == 3 && g.rng.calls == 2, "direct civic roll");
    g.rng.Initialize(1);
    m.AttemptNewQuests(1, 0);
    Check(list.front() == Quest{1,1,0,0,0,11,-1,3,-1} &&
          g.rng.seed == 0x967eb0e7 && g.rng.calls == 2, "type then target RNG");
    m.OnTechnologyBoosted(2, 3);
    m.OnTechnologyResearched(0, 0);
    Check(list.front().state == 1, "match actor and tech");
    // A successful tech subscriber starts its scan over. Make a previously
    // skipped record match during the first award, without resizing the vector.
    list.insert(list.begin(), Quest{1,1,0,0,91,10,-1,2,-1});
    m.report = [&](const Quest& row) {
        if (row.id == 0 && row.state == 2) list[0].primary = 3;
    };
    c6::research::ResearchEffects effects;
    effects.dispatch = [&](c6::research::ResearchStep step, Id id) {
        if (step == c6::research::ResearchStep::game_boosted) m.signals.tech_boost.Emit(0, id);
    };
    research.TriggerBoost(techs, 3, 0, effects);
    Check(list.front().state == 2 && list.back().state == 2 && g.envoys.received == 2 &&
          g.rng.calls == 2 && !m.IsTechBoostValid(0, 3), "Eureka subscriber restarts");
    m.report = {};
    list.push_back({1,1,0,0,92,10,-1,0,-1});
    m.OnTechnologyResearched(0, 0);
    Check(list.back().state == 3, "acquisition without Eureka cancels");
    g.records.DoTurn();
    m.AttemptNewQuests(1, 0);
    Check(list.front().type == 1 && list.front().primary == 3 && g.rng.calls == 4 &&
          g.rng.seed == 0xc46b9b3d, "history excludes tech, inspiration target rolled");
    m.OnCivicBoosted(0, 0);
    m.OnCivicCulturevated(2, 3);
    Check(list.front().state == 1, "unrelated civic signals");
    culture.TriggerBoost(civics, 3);
    m.OnCivicBoosted(0, 3);
    Check(list.front().state == 2 && g.envoys.received == 3 &&
          !m.IsCivicBoostValid(0, 3), "inspiration completes");
    list.push_back({1,1,0,1,93,10,-1,0,-1});
    m.OnCivicCulturevated(0, 0);
    Check(list.back().state == 3, "acquisition without inspiration cancels");
    g.actor.era = none;
    m.StartTechBoost(q, 0);
    Check(!m.IsAnyTechBoostValid(0) && q.primary == none, "missing era no tech");
    m.StartCivicBoost(q, 0);
    Check(!m.IsAnyCivicBoostValid(0) && q.primary == none && g.rng.calls == 4,
          "missing era no civic, no additional draws");
}

void TestUnits() {
    Game g;
    auto& m = g.m;
    auto& list = g.records.current;
    m.Initialize({Kind::train_unit});
    c6::research::GameTechs techs;
    c6::civics::GameCulture civics;
    techs.definitions = {{25}};
    techs.nodes = {{0}};
    civics.definitions = {{25}};
    civics.nodes = {{0}};
    c6::research::PlayerTechs research{techs};
    c6::civics::PlayerCulture culture{civics};
    m.techs = &techs;
    m.culture = &civics;
    g.actor.techs = &research;
    g.actor.culture = &culture;
    const Unit units[] = {{true,0,0,5,1,none,none,{none,1}}, {true,6,0,0,2,0,0},
                          {true,0,0,0,1}, {false,1,0,0,1}, {true,0,2,0,1}};
    m.units = units;
    g.actor.trainable = {true,true,true,true,false};
    Check(m.IsAnyUnitValid(0) && m.IsUnitValid(0, 0) &&
          m.FindValidUnits(0) == std::vector<Id>{0} && !m.IsUnitUpgradeAvailable(0, 0),
          "actor trainability, combat, era and upgrade gates");
    auto q = NewQuest();
    m.StartTrainUnit(q, 0);
    Check(q.primary == 0 && g.rng.calls == 1, "single unit draw");
    m.AttemptNewQuests(1, 0);
    research.acquired[0] = true;
    m.OnTrainUnitTechnologyResearched(0, 0);
    Check(list.front().state == 1, "upgrade needs both prerequisites");
    culture.acquired[0] = true;
    m.OnTrainUnitCivicCulturevated(0, 7);
    Check(m.IsUnitUpgradeAvailable(0, 0) && list.front().state == 3 &&
          !m.IsAnyUnitValid(0), "any civic rechecks upgrades");
    research.acquired[0] = false;
    m.AttemptNewQuests(1, 0);
    research.acquired[0] = true;
    m.OnTrainUnitTechnologyResearched(0, 8);
    Check(list.back().state == 3, "any technology rechecks upgrades");
    g.actor.trainable[1] = false;
    m.AttemptNewQuests(1, 0);
    m.OnUnitCreated(2, 0);
    Check(list.back().state == 1, "wrong owner");
    m.OnUnitCreated(0, 0);
    Check(list.back().state == 2 && g.envoys.received == 1, "matching unit");
}

void TestLiveGreatPerson() {
    Game g;
    EraGame f;
    f.people.classes = {{.unit = 0}};
    f.people.individuals = {{0, 0}};
    f.people.Initialize(&f.game, true);
    c6::great_people::GreatGrants grants{f.grants, f.eras, f.defs};
    f.people.grants = &grants;
    f.grants.types = {{.hash = 0x3000}};
    f.grants.plot = [](const auto&, const auto&) { return c6::initialization::PlacementPlot{}; };
    g.m.people = &f.people;
    g.m.Initialize({Kind::great_person});
    auto& signal = f.game.GetSignals().great_person_created;
    g.records.current.push_back({1, 1, 0, 0, 1, 4, -1, 0, -1});
    c6::initialization::StartingUnit ordinary{0, 0, 11};
    signal.Emit(nullptr, 0, -1, 0);
    signal.Emit(&ordinary, 0, -1, 0);
    Check(g.records.current.front().state == 1, "only a live Great Person completes the quest");
    Check(f.people.CreatePerson(0, 0, f.p->location) && g.records.current.front().state == 2 &&
          g.envoys.received == 1 && !g.rng.calls && !f.gameplay.calls, "direct award completes a class quest");
    g.m.Uninitialize();
    Check(signal.Empty(), "teardown releases the live subscription");
}

void TestDistrictsAndPeople() {
    Game g;
    auto& m = g.m;
    auto& list = g.records.current;
    m.Initialize({Kind::district});
    c6::great_people::GreatPeople people;
    people.eras = {{3, 0}, {1, 0}, {0, 0}, {2, 0}};
    m.eras = people.eras;
    const District districts[] = {{true,2,1.5f}, {true,1,-1}, {false,1,2}, {true,0,3},
                                  {true,1,1}, {true,none,1}, {true,2,3}};
    m.districts = districts;
    g.actor.zoneable = {true,true,true,true,true,true,false};
    g.actor.district_counts = {1,4,0,0,1,0,0};
    Check(m.IsDistrictValid(0, 0) && !m.IsDistrictValid(0, 4) && m.IsAnyDistrictValid(0) &&
          m.FindValidDistricts(0) == std::vector<Id>{0,1}, "specialty, era, fractional cap");
    auto q = NewQuest();
    m.StartDistrict(q, 0);
    Check(q.primary == 0 && g.rng.calls == 1, "district choice");
    m.AttemptNewQuests(1, 0);
    m.OnDistrictConstructed(0, 4);
    Check(list.front().state == 1, "wrong district");
    m.OnDistrictConstructed(0, 0);
    Check(list.front().state == 2 && g.envoys.received == 1, "matching district");

    m.Initialize({Kind::great_person});
    people.classes.resize(4);
    people.present = {{0,none,0,2,20}, {1,none,1,3,20}, {2,none,2,0,20}, {3,none,3,1,20}};
    c6::great_people::Player player;
    player.id = 0;
    player.alive = true;
    player.can_earn_great_people = true;
    player.has_spawn_location = [](Id type) { return type != 3; };
    c6::great_people::GreatPeoplePoints points{people, &player};
    g.actor.points = &points;
    m.people = &people;
    Check(m.IsClassValid(0, 1) && !m.IsClassValid(0, 2) && m.IsAnyClassValid(0) &&
          m.FindValidClasses(0) == std::vector<Id>{0,1}, "through next era, spawn required");
    m.StartGreatPerson(q, 0);
    Check(q.primary == 1 && g.rng.calls == 4, "person class choice");
    m.AttemptNewQuests(1, 0);
    const auto target = list.front().primary;
    m.OnGreatPersonCreated(2, true, target);
    Check(list.front().state == 1, "rival and class still available");
    people.present[target] = {};
    m.OnGreatPersonCreated(0, false, target);
    Check(list.front().state == 1, "ordinary unit ignored");
    m.OnGreatPersonCreated(2, true, 3);
    Check(list.front().state == 3, "any class triggers availability check");
    m.AttemptNewQuests(1, 0);
    const auto remaining = list.back().primary;
    people.present[remaining] = {};
    m.OnGreatPersonCreated(0, true, remaining);
    Check(list.back().state == 2 && g.envoys.received == 2, "match precedes availability");
}
} // namespace

int main() {
    try {
        TestPlayer();
        TestConstructors();
        TestRegisteredGame();
        TestCommemorationRequirement();
        TestCommemorationEffects();
        TestRegistration();
        TestQuestListeners();
        TestSelection();
        TestSignals();
        TestLifecycle();
        TestConversionAndCamp();
        TestBoosts();
        TestUnits();
        TestDistrictsAndPeople();
        TestLiveGreatPerson();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CommemorationType>
// XP2 test 0x2246780
void test_0x2246780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2246780";
}
// XP2 test 0x2249910
void test_0x2249910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2249910";
}
// XP2 test 0x229f410
void test_0x229f410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x229f410";
}
// XP2 test 0x22b9940
void test_0x22b9940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22b9940";
}
// XP2 test 0x22b9980
void test_0x22b9980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22b9980";
}
// XP2 test 0x228b370
void test_0x228b370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x228b370";
}
// XP2 test 0x21042e0
void test_0x21042e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21042e0";
}
// XP2 test 0x228b380
void test_0x228b380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x228b380";
}
// XP2 test 0x21042f0
void test_0x21042f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21042f0";
}
// XP2 test 0x2112800
void test_0x2112800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2112800";
}
// XP2 test 0x21127f0
void test_0x21127f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21127f0";
}
// XP2 test 0x21042d0
void test_0x21042d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21042d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>
// XP2 test 0x22471a0
void test_0x22471a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22471a0";
}
// XP2 test 0x22484d0
void test_0x22484d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22484d0";
}
// XP2 test 0x22a3af0
void test_0x22a3af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22a3af0";
}
// XP2 test 0x22f5910
void test_0x22f5910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22f5910";
}
// XP2 test 0x22f5960
void test_0x22f5960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22f5960";
}
// XP2 test 0x231d820
void test_0x231d820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231d820";
}
// XP2 test 0x231d830
void test_0x231d830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231d830";
}
// XP2 test 0x295cd80
void test_0x295cd80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x295cd80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>
// XP2 test 0x26a8430
void test_0x26a8430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a8430";
}
// XP2 test 0x26a8410
void test_0x26a8410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a8410";
}
// XP2 test 0x26a8bf0
void test_0x26a8bf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a8bf0";
}
// XP2 test 0x26a8c00
void test_0x26a8c00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a8c00";
}
// XP2 test 0x26a8bc0
void test_0x26a8bc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a8bc0";
}
// XP2 test 0x26a8240
void test_0x26a8240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a8240";
}
// XP2 test 0x26a8320
void test_0x26a8320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a8320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Quests
// XP2 test 0x2b341c0
void test_0x2b341c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b341c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::BaseQuest
// XP2 test 0x2c94c80
void test_0x2c94c80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c94c80";
}
// XP2 test 0x2c94cf0
void test_0x2c94cf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c94cf0";
}
// XP2 test 0x2c94d50
void test_0x2c94d50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c94d50";
}
// XP2 test 0x2c94df0
void test_0x2c94df0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c94df0";
}
// XP2 test 0x2c94e90
void test_0x2c94e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c94e90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::ClearBarbarianCamp
// XP2 test 0x26ab1e0
void test_0x26ab1e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ab1e0";
}
// XP2 test 0x2c95dd0
void test_0x2c95dd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c95dd0";
}
// XP2 test 0x2c95e30
void test_0x2c95e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c95e30";
}
// XP2 test 0x2c96350
void test_0x2c96350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96350";
}
// XP2 test 0x2c96360
void test_0x2c96360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96360";
}
// XP2 test 0x2c96370
void test_0x2c96370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96370";
}
// XP2 test 0x2c96020
void test_0x2c96020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96020";
}
// XP2 test 0x2c960f0
void test_0x2c960f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c960f0";
}
// XP2 test 0x2c96100
void test_0x2c96100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96100";
}
// XP2 test 0x2c96120
void test_0x2c96120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::ConvertCapitalToReligion
// XP2 test 0x26ab160
void test_0x26ab160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ab160";
}
// XP2 test 0x2c964a0
void test_0x2c964a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c964a0";
}
// XP2 test 0x2c96500
void test_0x2c96500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96500";
}
// XP2 test 0x2c96810
void test_0x2c96810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96810";
}
// XP2 test 0x2c96520
void test_0x2c96520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96520";
}
// XP2 test 0x2c96560
void test_0x2c96560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96560";
}
// XP2 test 0x2c967a0
void test_0x2c967a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c967a0";
}
// XP2 test 0x2c967c0
void test_0x2c967c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c967c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::RecruitGreatPersonClass
// XP2 test 0x26ab3a0
void test_0x26ab3a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ab3a0";
}
// XP2 test 0x2c96940
void test_0x2c96940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96940";
}
// XP2 test 0x2c969a0
void test_0x2c969a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c969a0";
}
// XP2 test 0x2c97060
void test_0x2c97060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c97060";
}
// XP2 test 0x2c96a50
void test_0x2c96a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96a50";
}
// XP2 test 0x2c96b40
void test_0x2c96b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96b40";
}
// XP2 test 0x2c969c0
void test_0x2c969c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c969c0";
}
// XP2 test 0x2c96a10
void test_0x2c96a10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96a10";
}
// XP2 test 0x2c96dc0
void test_0x2c96dc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96dc0";
}
// XP2 test 0x2c96f70
void test_0x2c96f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96f70";
}
// XP2 test 0x2c96f90
void test_0x2c96f90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c96f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::SendTradeRoute
// XP2 test 0x26ab1a0
void test_0x26ab1a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ab1a0";
}
// XP2 test 0x2c97820
void test_0x2c97820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c97820";
}
// XP2 test 0x2c97880
void test_0x2c97880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c97880";
}
// XP2 test 0x2c97ae0
void test_0x2c97ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c97ae0";
}
// XP2 test 0x2c97af0
void test_0x2c97af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c97af0";
}
// XP2 test 0x2c97b00
void test_0x2c97b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c97b00";
}
// XP2 test 0x2c97a60
void test_0x2c97a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c97a60";
}
// XP2 test 0x2c97a90
void test_0x2c97a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c97a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::TrainUnitType
// XP2 test 0x2c97c30
void test_0x2c97c30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c97c30";
}
// XP2 test 0x2c97cd0
void test_0x2c97cd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c97cd0";
}
// XP2 test 0x2c986e0
void test_0x2c986e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c986e0";
}
// XP2 test 0x2c97d80
void test_0x2c97d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c97d80";
}
// XP2 test 0x2c97e70
void test_0x2c97e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c97e70";
}
// XP2 test 0x2c97cf0
void test_0x2c97cf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c97cf0";
}
// XP2 test 0x2c97d40
void test_0x2c97d40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c97d40";
}
// XP2 test 0x2c982e0
void test_0x2c982e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c982e0";
}
// XP2 test 0x2c98480
void test_0x2c98480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c98480";
}
// XP2 test 0x2c984a0
void test_0x2c984a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c984a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::TriggerCivicBoost
// XP2 test 0x2c98cc0
void test_0x2c98cc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c98cc0";
}
// XP2 test 0x2c98d30
void test_0x2c98d30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c98d30";
}
// XP2 test 0x2c99440
void test_0x2c99440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c99440";
}
// XP2 test 0x2c98de0
void test_0x2c98de0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c98de0";
}
// XP2 test 0x2c98ed0
void test_0x2c98ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c98ed0";
}
// XP2 test 0x2c98d50
void test_0x2c98d50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c98d50";
}
// XP2 test 0x2c98da0
void test_0x2c98da0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c98da0";
}
// XP2 test 0x2c991e0
void test_0x2c991e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c991e0";
}
// XP2 test 0x2c99380
void test_0x2c99380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c99380";
}
// XP2 test 0x2c993a0
void test_0x2c993a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c993a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::TriggerTechBoost
// XP2 test 0x2c995f0
void test_0x2c995f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c995f0";
}
// XP2 test 0x2c99660
void test_0x2c99660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c99660";
}
// XP2 test 0x2c99da0
void test_0x2c99da0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c99da0";
}
// XP2 test 0x2c99710
void test_0x2c99710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c99710";
}
// XP2 test 0x2c99800
void test_0x2c99800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c99800";
}
// XP2 test 0x2c99680
void test_0x2c99680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c99680";
}
// XP2 test 0x2c996d0
void test_0x2c996d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c996d0";
}
// XP2 test 0x2c99b40
void test_0x2c99b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c99b40";
}
// XP2 test 0x2c99ce0
void test_0x2c99ce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c99ce0";
}
// XP2 test 0x2c99d00
void test_0x2c99d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c99d00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Logic::ZoneDistrictType
// XP2 test 0x26ab2a0
void test_0x26ab2a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ab2a0";
}
// XP2 test 0x2c99f50
void test_0x2c99f50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c99f50";
}
// XP2 test 0x2c99fb0
void test_0x2c99fb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c99fb0";
}
// XP2 test 0x2c9a640
void test_0x2c9a640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c9a640";
}
// XP2 test 0x2c9a060
void test_0x2c9a060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c9a060";
}
// XP2 test 0x2c9a150
void test_0x2c9a150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c9a150";
}
// XP2 test 0x2c99fd0
void test_0x2c99fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c99fd0";
}
// XP2 test 0x2c9a020
void test_0x2c9a020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c9a020";
}
// XP2 test 0x2c9a380
void test_0x2c9a380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c9a380";
}
// XP2 test 0x2c9a520
void test_0x2c9a520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c9a520";
}
// XP2 test 0x2c9a540
void test_0x2c9a540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c9a540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::Manager
// XP2 test 0x26a6f10
void test_0x26a6f10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a6f10";
}
// XP2 test 0x26a71e0
void test_0x26a71e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a71e0";
}
// XP2 test 0x26a7260
void test_0x26a7260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a7260";
}
// XP2 test 0x26a78c0
void test_0x26a78c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a78c0";
}
// XP2 test 0x26a7a10
void test_0x26a7a10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a7a10";
}
// XP2 test 0x26a7b60
void test_0x26a7b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a7b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Quests::QuestData
// XP2 test 0x2c9aa80
void test_0x2c9aa80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c9aa80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CommemorationAvailable
// XP2 test 0x2d2ad80
void test_0x2d2ad80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d2ad80";
}
// XP2 test 0x2d2abf0
void test_0x2d2abf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d2abf0";
}
// XP2 test 0x2d2acc0
void test_0x2d2acc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d2acc0";
}
// XP2 test 0x2d2aca0
void test_0x2d2aca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d2aca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::WeightedElement
// XP2 test 0x26ab970
void test_0x26ab970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ab970";
}
// XP2 test 0x26abaf0
void test_0x26abaf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26abaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount
// XP2 test 0x2435f90
void test_0x2435f90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435f90";
}
// XP2 test 0x2586010
void test_0x2586010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2586010";
}
// XP2 test 0x23a5a70
void test_0x23a5a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5a70";
}
// XP2 test 0x23a5a80
void test_0x23a5a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest
// XP2 test 0x23b7240
void test_0x23b7240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b7240";
}
// XP2 test 0x23b72a0
void test_0x23b72a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b72a0";
}
// XP2 test 0x23b7170
void test_0x23b7170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b7170";
}
// XP2 test 0x23b7180
void test_0x23b7180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b7180";
}
#endif // XP2 scaffold

#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "Simulation/QuestText.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Instance.hpp"
#include "Simulation/Modifiers/EffectFactory.hpp"
#include "GameComponentFixture.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "Simulation/PlayerDecisions.hpp"
#include "GameEffects/Effects/Quests.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Quests/Logic/ClearBarbarianCamp.hpp"
#include "GameCore/Quests/Logic/ConvertCapitalToReligion.hpp"
#include "GameCore/Quests/Logic/RecruitGreatPersonClass.hpp"
#include "GameCore/Quests/Logic/SendTradeRoute.hpp"
#include "GameCore/Quests/Logic/TrainUnitType.hpp"
#include "GameCore/Quests/Logic/TriggerCivicBoost.hpp"
#include "GameCore/Quests/Logic/TriggerTechBoost.hpp"
#include "GameCore/Quests/Logic/ZoneDistrictType.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Reporting/Notification/DecisionExpiry.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Game/GreatPeople/Grants.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "ConstructionFixture.hpp"

#include <array>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace GameCore::Definition {

struct RepositoryTest {
    template<class T>
    static T& Target(DefinitionCollectionWithTypeIndex<T>& rows, const char* name) {
        rows.push_back(std::make_unique<T>());
        auto target = std::make_unique<T>();
        target->SetName(name);
        target->SetCollectionIndex(1);
        rows.push_back(std::move(target));
        return *rows.m_Definitions.back();
    }

    static QuestCollection& Populate(Repository& repo) {
        Target(repo.m_GreatPersonClassDefinitions, "person").SetIconString("[ICON]");
        Target(repo.m_CivicDefinitions, "civic");
        Target(repo.m_TechnologyDefinitions, "tech");
        Target(repo.m_DistrictDefinitions, "district");
        Target(repo.m_UnitDefinitions, "unit");
        auto& rows = repo.m_QuestDefinitions;
        for (auto type : {"QUEST_UNKNOWN", "QUEST_SEND_TRADE_ROUTE", "QUEST_RECRUIT_GREAT_PERSON_CLASS",
                          "QUEST_TRIGGER_CIVIC_BOOST", "QUEST_TRIGGER_TECH_BOOST",
                          "QUEST_ZONE_DISTRICT_TYPE", "QUEST_TRAIN_UNIT_TYPE"}) {
            auto row = std::make_unique<Quest>();
            row->SetQuestType(type);
            row->SetCollectionIndex(rows.GetCount());
            row->SetName("base name");
            row->SetDescription("base description");
            row->SetReward("base reward");
            row->SetInstanceName("name");
            row->SetInstanceDescription("description");
            rows.push_back(std::move(row));
        }
        return rows;
    }
};

} // namespace GameCore::Definition

namespace GameCore::Quests::Logic {

struct QuestCallbackTest {
    static bool Valid(const BaseQuest& logic, int client, int actor) {
        return logic.IsValidToStartQuest_Impl(PlayerTypes(client), PlayerTypes(actor));
    }

    static void Start(BaseQuest& logic, QuestData& data) {
        logic.StartQuest_Impl(data, PlayerTypes(1), PlayerTypes(0));
    }

    static void Complete(BaseQuest& logic, QuestData& data) {
        logic.CompleteQuest_Impl(data);
    }
};

struct QuestLifetimeTest {
    // Decline each unsubscribe so the subsequent Handle destructor remains observable.
    struct Recorder final : Message::ISignal {
        std::vector<std::size_t> order;
        bool Unsubscribe(Message::Handle& handle) override {
            order.push_back(handle.get());
            return false;
        }
    };

    template<class T, class... Others>
    static void check(Message::Handle T::*first, Others... others) {
        Recorder recorder;
        auto quest = std::make_unique<T>();
        std::size_t next = 0;
        auto attach = [&](Message::Handle& handle) {
            if (handle.get() || handle.Unsubscribe()) throw std::runtime_error("quest handle starts connected");
            handle = Message::Handle(++next, &recorder);
        };
        attach(quest->m_OnWarDeclaredHandle);
        attach(quest->m_OnPlayerDestroyedHandle);
        attach(quest.get()->*first);
        (attach(quest.get()->*others), ...);
        std::unique_ptr<BaseQuest> owner = std::move(quest);
        owner.reset();
        std::vector<std::size_t> expected;
        for (std::size_t i = 3; i <= next; ++i) expected.push_back(i);
        for (std::size_t i = next; i >= 3; --i) expected.push_back(i);
        expected.insert(expected.end(), {1, 2, 2, 1});
        if (recorder.order != expected) throw std::runtime_error("quest handle release order");
    }

    static void run() {
        static_assert(std::is_abstract_v<BaseQuest>);
        static_assert(sizeof(BaseQuest) == 0x28 && sizeof(QuestData) == 0x24);
        check(&ClearBarbarianCamp::m_OnImprovementDestroyedByUnit);
        check(&ConvertCapitalToReligion::m_OnCityChangesReligionHandle);
        check(&RecruitGreatPersonClass::m_OnGreatPersonCreated);
        check(&SendTradeRoute::m_OnTradeRouteStartedHandle);
        check(&TrainUnitType::m_OnUnitCreated, &TrainUnitType::m_OnTechnologyResearched, &TrainUnitType::m_OnCivicCulturevated);
        check(&TriggerCivicBoost::m_OnCivicCulturevated, &TriggerCivicBoost::m_OnCivicBoosted);
        check(&TriggerTechBoost::m_OnTechnologyResearched, &TriggerTechBoost::m_OnTechnologyBoosted);
        check(&ZoneDistrictType::m_OnDistrictConstructed);
    }
};

} // namespace GameCore::Quests::Logic

namespace {
using namespace Simulation::Quests;
using GameCore::PlayerTypes;
using GameCore::QuestTypes;
using GameCore::Quests::QuestData;
using enum GameCore::Quests::QuestStates;
using namespace GameCore::Quests::Logic;
using Simulation::Influence::CivilizationLevel;

void Check(bool condition, const char* why) {
    if (!condition) throw std::runtime_error(why);
}

struct Envoys : Simulation::Influence::EnvoyEffects {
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

struct ActiveGame {
    GameCore::Game::Instance* previous;
    explicit ActiveGame(Simulation::Components::Game& owner)
        : previous(std::exchange(GameCore::Context::Globals::ms_pkCurrentGame, &owner)) {}
    ~ActiveGame() { GameCore::Context::Globals::ms_pkCurrentGame = previous; }
};

struct Game {
    GameCore::Random rng;
    Envoys envoys;
    Simulation::Components::Context context;
    Simulation::Test::ConstructionFixture fixture;
    Simulation::Components::Game registry{context, {}, fixture.config, fixture.map_rng, fixture};
    ActiveGame active{registry};
    GameCore::Quests::Manager& m;
    Simulation::Influence::Player owners[4]{};
    GameCore::Player::Influence influence{};
    Player& actor = m.players[0];
    Player& client = m.players[1];

    GameCore::Quests::Manager& Register() {
        using GameCore::Quests::Manager;
        registry.quests_index = registry.GetComponentCount();
        registry.AddComponent(Manager::CreateComponent(rng, envoys), "GameQuests");
        return *Manager::Edit(registry);
    }

    Game() : m(Register()) {
        registry.state->game.InitializePlayerManager();
        for (Id i = 0; i < 4; ++i) {
            registry.state->game.AllocateInstance(i);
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
    struct Observer final : Simulation::ArchiveSync {
        unsigned detached = 0;
        void Detach(FAutoArchive& archive) noexcept override {
            if (archive.variables.empty() && archive.GetID() == 0x1e0007) ++detached;
        }
    } observer;
    GameCore::Player::Instance owner;
    owner.id = 7;
    owner.ever_alive = true;
    {
        GameCore::Player::Quests owned(&observer);
        owned.Initialize(&owner);
        Check(&owned.GetPlayer() == &owner, "native quest parent");
    }
    Check(observer.detached == 1 && owner.id == 7 && owner.ever_alive, "archive detached without resetting parent");
    GameCore::Player::Quests q;
    Check(q.m_pPlayer.IsNULL() && q.m_syncArchive.GetID() == 0xffffffffu, "player quests start detached");
    Simulation::Influence::Player p{7, true, CivilizationLevel{true, false}};
    q.Initialize(p, true);
    Check(q.influence == &p && q.m_syncArchive.GetID() == 0x1e0007, "participant archive");
    Check(!q.CanProposeQuests() && q.CanCompleteQuests(), "major role");
    p.level = CivilizationLevel{false, true};
    q.Reset();
    q.DoTurn();
    Check(q.m_syncArchive.GetID() == 0x1e0007 && q.CanProposeQuests() && !q.CanCompleteQuests(),
          "player quest turn and reset preserve binding");
    p.alive = false;
    Check(!q.CanProposeQuests(), "dead proposer");
    q.Uninitialize();
    Check(q.m_syncArchive.GetID() == 0xffffffffu && q.influence == &p, "only clears archive");
    p.id = 18;
    q.Initialize(p, false);
    Check(q.m_syncArchive.GetID() == 0xffffffffu && q.influence->id == 18, "nonparticipant");
}

void TestConstructors() {
    QuestLifetimeTest::run();
    auto empty = [](const Listeners& listeners, std::size_t count) {
        return listeners.handles.size() == count &&
            std::ranges::none_of(listeners.handles, [](const auto& handle) { return bool(handle); });
    };
    Envoys envoys;
    GameCore::Random rng;
    GameCore::Quests::Manager manager{rng, envoys};
    Check(empty(manager.manager_listeners, 3) && !manager.assigned &&
          manager.archive_id == 0x8ffffu && !manager.EditParent() && manager.logic.empty() &&
          !manager.fallback && !manager.size() && !manager.GetCount() && manager.current.empty() &&
          manager.completed.empty() && !rng.calls, "manager archive, empty history and listeners");
    auto& current = manager.GetCurrentQuestData();
    current.push_back({1,1,0,0,0,4,-1,-1,-1});
    Check(&current == &manager.current && manager.HasActiveQuestFromPlayer(0, 1, 0),
          "editable current quests alias the manager");
}

void TestRegisteredGame() {
    namespace cc = Simulation::Components;
    using GameCore::Utilities::MakeHash;
    Simulation::Test::ConstructionFixture fixture;
    cc::Context context;
    cc::Game owner{context, {}, fixture.config, fixture.map_rng, fixture};
    ActiveGame active{owner};
    auto& state = *owner.state;
    state.game.signals = Simulation::Initialization::make_signals();
    auto& live = state.game.GetSignals();
    live.build = &fixture.builder;
    Envoys envoys;
    GameCore::Quests::Manager::RegisterComponent(owner, "GameQuests", [&] {
        return GameCore::Quests::Manager::CreateComponent(state.gameplay, envoys).release();
    });
    Check(!GameCore::Quests::Manager::Get(owner), "factory alone is not a component");
    owner.AddComponent(owner.m_kComponentRegistry.at(owner.quests_index).m_kCreator(), "GameQuests");
    auto& m = *GameCore::Quests::Manager::Edit(owner);
    Check(!m.EditParent(), "new manager is detached");
    state.gameplay.Initialize(7);
    Simulation::Influence::Player actor{0, true, CivilizationLevel{true, false}};
    Simulation::Influence::Player client{1, true, CivilizationLevel{false, true}};
    GameCore::Player::Influence influence;
    m.players[0].quests.Initialize(actor, true);
    state.game.InitializePlayerManager();
    auto* player = state.game.AllocateInstance(0);
    state.game.AllocateInstance(1);
    GameCore::Player::Techs research{fixture.techs};
    GameCore::Player::Culture culture{fixture.culture};
    GameCore::Player::Treasury treasury{0};
    GameCore::Player::Resources resources{Simulation::Economic{100}, {}};
    Simulation::PlayerUpkeep upkeep{fixture.techs, research, treasury, fixture.culture, culture,
                                    influence, resources};
    player->upkeep = &upkeep;
    Check(&GameCore::Context::Globals::GetPlayer(PlayerTypes(0)) == player &&
          &GameCore::Context::Globals::EditPlayer(PlayerTypes(0)) == player, "active roster lookup");
    m.players[1].quests.Initialize(client, true);
    m.players[0].met.set(1);
    m.players[1].met.set(0);
    m.definitions = {MakeHash("QUEST_SEND_TRADE_ROUTE"), MakeHash("QUEST_TRAIN_UNIT_TYPE"),
                     MakeHash("QUEST_TRIGGER_TECH_BOOST"), MakeHash("QUEST_TRIGGER_CIVIC_BOOST"),
                     MakeHash("QUEST_ZONE_DISTRICT_TYPE"), MakeHash("QUEST_CLEAR_BARBARIAN_CAMP")};
    state.game.InitializeBaseComponents();
    Check(GameCore::Quests::Manager::Get(owner) == &m && m.EditParent() == &owner &&
          m.era_signal == EraSignal::player && !live.player_era_changed.Empty() &&
          live.game_era_changed.Empty(), "registered manager subscribes to player eras");
    Check(dynamic_cast<TrainUnitType*>(m.logic[1].get()) &&
          dynamic_cast<TriggerTechBoost*>(m.logic[2].get()) &&
          dynamic_cast<TriggerCivicBoost*>(m.logic[3].get()), "registered concrete quest types");
    auto& list = m.current;
    std::vector<QuestData> reports;
    m.report = [&](const QuestData& row) { reports.push_back(row); };
    m.notify = [&](const QuestData& row) {
        Check(!reports.empty() && reports.back() == row && !envoys.received,
              "notification sees the reported record before reward");
    };
    GameCore::Player::Quests liveQuests;
    liveQuests.Initialize(client, true);
    upkeep.quests = &liveQuests;
    state.game.SetCurrentGameTurn(9);
    live.players_met.Emit(1, 0);
    Check(list.empty() && reports.empty() && !state.gameplay.calls,
          "the actor's live quest component rejects a non-completing role before selection");
    liveQuests.Initialize(actor, true);
    live.players_met.Emit(1, 0);
    Check(list.size() == 1 && list[0].m_eType == QuestTypes(0) && list[0].m_eState == ACTIVE &&
          state.gameplay.calls == 1, "contact selects the only eligible live quest");
    state.game.SetCurrentGameTurn(10);
    live.route_started.Emit({0, 9}, {1, 4});
    Check(list[0].m_eState == COMPLETED && envoys.received == 1 && list[0].m_iTurnStarted == 9 &&
          list[0].m_iTurnCompleted == 10 && influence.parent == player, "live trade route gives one envoy on the current turn");
    Check(reports == std::vector<QuestData>{{1,1,0,0,0,9,-1,-1,-1}, {2,1,0,0,0,9,10,-1,-1}},
          "start and completion report the live actor, client, ID and turn");
    m.report = {};
    m.notify = {};
    m.DoTurn();
    Check(list.empty() && m.completed.size() == 1, "world archives the live result");
    for (Id type : {1, 2, 3}) list.push_back({1,1,0,type,type,4,-1,5,-1});
    GameCore::Unit::Instance unit{0, 5, 9};
    live.unit_created.Emit(&unit, nullptr);
    live.tech_researched.Emit(0, 5);
    live.civic_culturevated.Emit(0, 5);
    Check(list[0].m_eState == COMPLETED && list[1].m_eState == CANCELLED && list[2].m_eState == CANCELLED &&
          envoys.received == 2 && state.gameplay.calls == 1, "unit reward then acquisition cancellations");
    list[1].m_eState = ACTIVE;
    live.war_declared.Emit(0, 1, 0, false);
    Check(list[1].m_eState == CANCELLED, "live war cancels");
    list[2].m_eState = ACTIVE;
    live.player_destroyed.Emit(1);
    Check(list[2].m_eState == CANCELLED, "live destruction cancels");
    list.push_back({1,1,0,4,4,4,-1,2,-1});
    Simulation::PlotYield::DistrictState district_state{2};
    Simulation::DistrictWork district{district_state, fixture.p->index};
    live.district_constructed.Emit(&district, false);
    Check(list.back().m_eState == COMPLETED && envoys.received == 3, "live district uses plot ownership");
    list.push_back({1,1,0,5,5,4,-1,-1,-1});
    m.map = &fixture.map;
    m.players[1].capital = Capital{{5,6}, none};
    m.camp = 2;
    unit.operations.location = fixture.p->location;
    live.improvement_destroyed_by_unit.Emit(2, &unit);
    Check(list.back().m_eState == COMPLETED && envoys.received == 4 && state.gameplay.calls == 1,
          "live unit clears camp near client");
    state.game.lists.ever_alive = {1, 0};
    m.completed.clear();
    live.player_era_changed.Emit(0, 0, 1);
    Check(list.size() == 6 && list.back().m_eState == ACTIVE && state.gameplay.calls == 2,
          "player era event reads the current ever-alive list");
    owner.UninitializeComponents();
    Check(live.players_met.Empty() && live.player_era_changed.Empty() && live.unit_created.Empty() &&
          live.tech_researched.Empty() && live.civic_culturevated.Empty() && live.war_declared.Empty() &&
          live.player_destroyed.Empty() && live.route_started.Empty() && live.district_constructed.Empty() &&
          live.improvement_destroyed_by_unit.Empty(), "component teardown disconnects");
    owner.AddComponent(std::make_unique<Simulation::Test::GameComponent>(), "GameEras");
    state.game.InitializeBaseComponents();
    Check(!live.game_era_changed.Empty() && live.player_era_changed.Empty(), "world era component wins");
    live.game_era_changed.Emit(0, 1);
    Check(list.size() == 1 && list.front().m_eActor == PlayerTypes(0) && state.gameplay.calls == 3,
          "world era event reads the current roster");
    {
        auto temporary = GameCore::Quests::Manager::CreateComponent(state.gameplay, envoys);
        temporary->Initialize(&owner);
        Check(temporary->meeting_signal, "temporary manager connects to the game");
    }
    player->upkeep = nullptr;
    owner.quests_index = 1;
    Check(!GameCore::Quests::Manager::Get(owner), "unrelated component rejected");
    owner.UninitializeComponents();
    Check(live.players_met.Empty() && live.game_era_changed.Empty(), "manager destructors release live signals");
}

void TestLiveTargets() {
    Game g;
    g.registry.state->game.signals = Simulation::Initialization::make_signals();
    auto& live = g.registry.state->game.GetSignals();
    g.m.parent = &g.registry;
    g.m.Initialize({Kind::conversion, Kind::tech_boost, Kind::civic_boost});
    auto& list = g.m.current;
    for (Id i = 0; i < 3; ++i) list.push_back({1,1,0,i,i,0,-1,3,-1});
    auto& actor = GameCore::Context::Globals::GetPlayer(PlayerTypes(0));
    GameCore::Player::Religion religion{1};
    GameCore::City::Instance city{{1, 65536}, religion};
    live.city_changes_religion.Emit(&city, 0, 3);
    city.identity.capital = true;
    live.city_changes_religion.Emit(&city, 3, 0);
    live.technology_boost_triggered.Emit(&actor, 4);
    live.civic_boost_triggered.Emit(&actor, 4);
    Check(!g.envoys.received, "capital and current religion or matching boost required");
    live.city_changes_religion.Emit(&city, 0, 3);
    live.technology_boost_triggered.Emit(&actor, 3);
    live.civic_boost_triggered.Emit(&actor, 3);
    Check(g.envoys.received == 3 && !g.rng.calls, "game events deliver all three rewards");
    g.m.Uninitialize();
    Check(live.city_changes_religion.Empty() && live.technology_boost_triggered.Empty() &&
          live.civic_boost_triggered.Empty(), "live target subscriptions released");
}

void TestQuestText() {
    Game g;
    auto& m = g.m;
    using GameCore::Context::Globals;
    auto* previous = Globals::ms_pkCurrentContext;
    Simulation::Test::DefinitionContext fixture(g.registry.state->game);
    fixture.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& rows = GameCore::Definition::RepositoryTest::Populate(*fixture.context.m_pkDefinitions);
    m.Initialize(&g.registry);
    Check(!m.logic[0] && m.logic.size() == 7, "catalog includes unregistered slot");
    QuestData data{1,1,0,0,1,0,-1,1,0};
    String::Basic output("stale");
    auto& route = *m.logic[1];
    route.GetName(data, output);
    Check(output == "base name" && questText.message->arguments.empty(), "base name by logic hash");
    route.GetDescription(data, output);
    Check(output == "base description" && questText.message->arguments.empty(), "base description");
    route.GetReward(data, output);
    Check(output == "base reward" && questText.message->arguments.empty(), "reward without instance");
    ClearBarbarianCamp missing;
    Check(missing.GetType() == QuestTypes(-1), "quest absent from live catalog");
    for (auto method : {&BaseQuest::GetName, &BaseQuest::GetDescription, &BaseQuest::GetReward}) {
        output = "stale";
        (missing.*method)(data, output);
        Check(output == "" && !questText.message, "missing definition clears output");
    }

    const char* targets[] = {"person", "civic", "tech", "district", "unit"};
    for (unsigned i = 2; i < rows.GetCount(); ++i) {
        auto& logic = *m.logic[i];
        auto& row = *rows.m_Definitions[i];
        auto checkTarget = [&](const char* key, bool icon) {
            Check(output == key && questText.message.has_value(), "instance key");
            const auto& args = questText.message->arguments;
            Check(args.size() == (icon ? 2u : 1u), "argument count");
            auto text = [](const Localization::ParameterArgument& arg) {
                Check(arg.kind == 5 && arg.text && arg.text->base.buffer, "nested string argument");
                return std::string_view(arg.text->base.buffer.get());
            };
            if (icon) Check(text(args.front()) == "[ICON]", "icon precedes class name");
            Check(text(args.back()) == targets[i-2], "primary target from correct catalog");
        };
        logic.GetName(data, output);
        checkTarget("name", false);
        logic.GetDescription(data, output);
        checkTarget("description", i == 2);
        auto invalid = data;
        invalid.m_iPrimaryParameter = -1;
        for (auto method : {&BaseQuest::GetName, &BaseQuest::GetDescription}) {
            output = "stale";
            (logic.*method)(invalid, output);
            Check(output == "" && !questText.message, "invalid unsigned target");
        }
        row.SetInstanceName(nullptr);
        logic.GetName(data, output);
        Check(output == "" && !questText.message, "no generic name fallback");
        row.SetInstanceName("name");
        row.SetInstanceDescription(nullptr);
        logic.GetDescription(data, output);
        Check(output == "" && !questText.message, "no generic description fallback");
    }

    m.current = {{2,1,0,6,1,0,-1,0,-1}, {1,1,0,6,2,0,-1,1,-1}, {1,1,0,6,3,0,-1,0,-1}};
    rows.m_Definitions[6]->SetInstanceReward("reward");
    questText.render = [&](const Localization::String& message) {
        Check(output == "", "clear before host conversion");
        const std::string_view key(message.base.buffer.get());
        Check(message.arguments.size() == 1, "host gets one argument");
        const auto& arg = message.arguments.front();
        if (key == "name") {
            Check(arg.kind == 5 && std::string_view(arg.text->base.buffer.get()) == "unit", "first active target");
            return "unit name";
        }
        Check(key == "reward" && arg.kind == 1 && arg.integer == 1, "one integer reward");
        return "one envoy";
    };
    m.GetActiveQuestName(PlayerTypes(0), PlayerTypes(1), QuestTypes(6), output);
    Check(output == "unit name", "manager dispatches concrete name across sparse slots");
    m.GetActiveQuestReward(PlayerTypes(0), PlayerTypes(1), QuestTypes(6), output);
    Check(output == "one envoy", "manager dispatches inherited reward");
    questText.render = {};
    rows.m_Definitions[6]->SetInstanceReward("");
    m.logic[6]->GetReward(data, output);
    Check(output == "" && questText.message && questText.message->arguments.size() == 1,
          "present empty instance reward still takes argument");
    rows.clear();
    m.GetActiveQuestName(PlayerTypes(0), PlayerTypes(1), QuestTypes(6), output);
    Check(output == "" && !questText.message, "live catalog takes precedence over cached hashes");
    Globals::ms_pkCurrentContext = previous;
}

void TestRegistration() {
    using GameCore::Utilities::MakeHash;
    Game g;
    auto& m = g.m;
    auto& list = g.m.current;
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
    {
        struct TextQuest final : SendTradeRoute {
            void GetName(const QuestData& q, String::Basic& out) const override {
                out = q.m_iID == 3 ? "route" : "wrong quest";
            }
            void GetReward(const QuestData&, String::Basic& out) const override { out = "token"; }
        };
        auto saved = std::move(m.logic[6]);
        m.logic[6] = std::make_unique<TextQuest>();
        list = {{2,1,0,6,1,0,-1,0,-1}, {1,0,1,6,2,0,-1,0,-1},
                {1,1,0,6,3,0,-1,0,-1}, {1,1,0,6,4,0,-1,0,-1}};
        String::Basic text("stale");
        m.GetActiveQuestName(PlayerTypes(0), PlayerTypes(1), GameCore::QuestTypes(6), text);
        Check(text == "route", "first active actor-client match");
        m.GetActiveQuestReward(PlayerTypes(0), PlayerTypes(1), GameCore::QuestTypes(6), text);
        Check(text == "token", "active quest reward dispatch");
        m.logic[6].reset();
        m.GetActiveQuestReward(PlayerTypes(0), PlayerTypes(1), GameCore::QuestTypes(6), text);
        Check(text == "", "missing quest logic clears reward");
        list.clear();
        m.logic[6] = std::move(saved);
        text = "stale";
        m.GetActiveQuestName(PlayerTypes(0), PlayerTypes(1), GameCore::QuestTypes(6), text);
        Check(text == "", "missing quest clears name");
    }
    Check(m.logic.size() == 8 && !m.fallback && m.archive_id == 0x8ffffu,
          "one slot per definition");
    std::vector<Id> reports;
    m.report = [&](const QuestData& q) { reports.push_back(int(q.m_eType)); };
    for (Id i = 0; i < 8; ++i) {
        Check(m.logic[i] && MakeHash(m.logic[i]->GetTypeName()) == collection[i], "assignment by index");
        list.push_back({1,1,0,i,i,0,-1,0,-1});
    }
    m.signals.war.Emit(0, 1);
    Check(reports == std::vector<Id>{7,6,5,4,3,2,1,0}, "war callbacks in registration order");
    m.ResetLogic();
    for (auto& q : list) q.m_eState = ACTIVE;
    m.signals.destroyed.Emit(1);
    Check(reports.size() == 8 && !m.logic[0] && !m.logic[7], "reset removes base listeners");
    m.AllocateAndRegisterQuest<ConvertCapitalToReligion>(GameCore::QuestTypes(none));
    m.AllocateAndRegisterQuest<ConvertCapitalToReligion>(GameCore::QuestTypes(9));
    Check(!m.fallback, "negative and beyond default ignored");
    m.AllocateAndRegisterQuest<ConvertCapitalToReligion>(GameCore::QuestTypes(8));
    Check(dynamic_cast<ConvertCapitalToReligion*>(m.fallback.get()), "size selects default slot");
    m.ResetLogic();
    m.AllocateAndRegisterQuest<ConvertCapitalToReligion>(GameCore::QuestTypes(7));
    m.AllocateAndRegisterQuest<SendTradeRoute>(GameCore::QuestTypes(6));
    m.AllocateAndRegisterQuest<ClearBarbarianCamp>(GameCore::QuestTypes(5));
    m.AllocateAndRegisterQuest<TrainUnitType>(GameCore::QuestTypes(4));
    m.AllocateAndRegisterQuest<ZoneDistrictType>(GameCore::QuestTypes(3));
    m.AllocateAndRegisterQuest<TriggerTechBoost>(GameCore::QuestTypes(2));
    m.AllocateAndRegisterQuest<TriggerCivicBoost>(GameCore::QuestTypes(1));
    m.AllocateAndRegisterQuest<RecruitGreatPersonClass>(GameCore::QuestTypes(0));
    m.AllocateAndRegisterQuest<ConvertCapitalToReligion>(GameCore::QuestTypes(7));
    reports.clear();
    m.signals.destroyed.Emit(0);
    Check(!m.fallback && reports == std::vector<Id>{6,5,4,3,2,1,0,7},
          "replacement drops earlier callback, destruction follows new order");
    const Unit units[] = {{true,5,0,0,1,none,none,{1}}, {true,8,0,0,1}};
    m.units = units;
    g.actor.trainable = {true,true};
    reports.clear();
    for (auto& q : list) q.m_eState = ACTIVE;
    m.signals.technology.Emit(0, 0);
    list[4].m_eState = ACTIVE;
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
    g.m.completed = list;
    m.Uninitialize();
    Check(!m.meeting_signal && m.logic.empty() && m.archive_id == 0xffffffffu &&
          !m.assigned && list.empty() && g.m.completed.empty(), "full uninitialization");
    m.Initialize({collection[6], MakeHash("QUEST_UNKNOWN")}, false);
    Check(!m.game_present && !m.meeting_signal && m.logic[0] && !m.logic[1] &&
          m.GetType(Kind::conversion) == none, "missing definition leaves null slot");
    bool rejected = false;
    try { m.AttemptNewQuests(1, 0); } catch (const std::logic_error&) { rejected = true; }
    Check(rejected && !g.rng.calls && list.empty(), "unknown quest fails before selection");
}

void TestCallbacks() {
    Game g;
    auto& m = g.m;
    m.Initialize({Kind::district, Kind::trade_route, Kind::conversion, Kind::tech_boost,
                  Kind::train_unit, Kind::civic_boost, Kind::clear_camp, Kind::great_person});
    g.client.influence = nullptr;
    for (int i = 0; i < 8; ++i) {
        auto& logic = *m.logic[i];
        Check(logic.GetType() == QuestTypes(i), "callback follows collection order");
        const QuestData original{2, 1, 0, i, 8, 9, 10, 11, 12};
        auto q = original;
        if (i == 1 || i == 6) {
            QuestCallbackTest::Start(logic, q);
            Check(q == original, "camp and trade leave both parameters untouched");
        } else {
            Check(!QuestCallbackTest::Valid(logic, 1, 0), "no eligible target");
        }
        g.client.blocked_from.set(0);
        QuestCallbackTest::Complete(logic, q);
        Check(g.envoys.received == i, "each reward checks recipient blocking");
        g.client.blocked_from.reset(0);
        QuestCallbackTest::Complete(logic, q);
        Check(q == original && g.envoys.received == i + 1 && !g.rng.calls,
              "each callback gives one envoy through actor influence without changing the record");
    }
    g.client.blocked_from.set(0);
    m.current.push_back({1,1,0,4,9,10,-1,7,-1});
    m.signals.unit.Emit(0, 7);
    Check(m.current.front().m_eState == COMPLETED && m.current.front().m_iTurnCompleted == 11 &&
          g.envoys.received == 8 && !g.rng.calls, "blocked envoy leaves completion intact");
}

void TestQuestListeners() {
    Game g;
    auto& m = g.m;
    auto& list = g.m.current;
    m.world_builder = true;
    m.Initialize({Kind::conversion, Kind::trade_route, Kind::clear_camp, Kind::train_unit,
                  Kind::district, Kind::tech_boost, Kind::civic_boost, Kind::great_person});
    m.signals.met.Emit(1, 0);
    Check(list.empty() && !m.meeting_signal && m.logic[1], "world builder keeps quest listeners");
    for (Id i = 0; i < 8; ++i) list.push_back({1,1,0,i,i,0,-1,3,-1});
    m.signals.trade_route.Emit(0, 1);
    Check(list[1].m_eState == COMPLETED, "quest listeners independent of manager subscriptions");
    m.ResetLogic();
    const auto& signals = m.signals;
    Check(signals.war.Empty() && signals.destroyed.Empty() && signals.trade_route.Empty() &&
          signals.unit.Empty() && signals.technology.Empty() && signals.civic.Empty() &&
          signals.tech_boost.Empty() && signals.civic_boost.Empty() && signals.religion.Empty() &&
          signals.great_person.Empty() && signals.improvement.Empty() && signals.district.Empty(),
          "reset releases every quest subscription");
    list[1].m_eState = ACTIVE;
    m.signals.trade_route.Emit(0, 1);
    Check(list[1].m_eState == ACTIVE, "specific listener released");
    m.AllocateAndRegisterQuest<ConvertCapitalToReligion>(GameCore::QuestTypes(0));
    m.AllocateAndRegisterQuest<SendTradeRoute>(GameCore::QuestTypes(1));
    m.AllocateAndRegisterQuest<ClearBarbarianCamp>(GameCore::QuestTypes(2));
    m.AllocateAndRegisterQuest<TrainUnitType>(GameCore::QuestTypes(3));
    m.AllocateAndRegisterQuest<ZoneDistrictType>(GameCore::QuestTypes(4));
    m.AllocateAndRegisterQuest<TriggerTechBoost>(GameCore::QuestTypes(5));
    m.AllocateAndRegisterQuest<TriggerCivicBoost>(GameCore::QuestTypes(6));
    m.AllocateAndRegisterQuest<RecruitGreatPersonClass>(GameCore::QuestTypes(7));
    Simulation::Map::LiveCityMap map{16, 12, true, false};
    m.map = &map;
    g.client.capital = Capital{{2,2}, 1};
    m.camp = 4;
    GameCore::Game::GreatPeople people;
    m.people = &people;
    std::vector<Id> reports;
    m.report = [&](const QuestData& q) { reports.push_back(int(q.m_eType)); };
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
    m.AllocateAndRegisterQuest<TrainUnitType>(GameCore::QuestTypes(3));
    list[3].m_eState = ACTIVE;
    m.signals.war.Emit(1, 0);
    Check(list[3].m_eState == CANCELLED, "base registration restores war listener");
    list[3].m_eState = ACTIVE;
    m.signals.unit.Emit(0, 3);
    Check(list[3].m_eState == COMPLETED, "base registration also restores unit listener");
}

struct EraGame : Simulation::Test::ConstructionFixture {
    GameCore::Game::GreatPeople people;
    Simulation::Score::Eras scores;
    Simulation::Components::Context context;
    Simulation::Components::Game registry{context, {}};
    Simulation::Modifiers::Events::Objects objects{cities, yields};
    GameEffects::Instance effects{objects.pool};
    GameCore::Game::Eras& eras = InstallEras();

    GameCore::Game::Eras& InstallEras() {
        registry.eras_index = 0;
        registry.AddComponent(std::make_unique<GameCore::Game::Eras>(game, people, techs, culture, scores), "Eras");
        game.components = &registry;
        return *GameCore::Game::Eras::Edit(registry);
    }

    ~EraGame() {
        game.components = nullptr;
    }

    EraGame() {
        eras.Reset();
        eras.commemorations.resize(2);
        eras.choices[2].iNumAllowedCommemorations = 1;
        game.players[2].id = game.player_to_id[2] = game.player_to_index[2] = 2;
        processor.players[2].valid = true;
    }
};

void TestCommemorationRequirement() {
    using namespace Simulation::Requirements;
    EraGame f;
    ActiveGame active_game{f.registry};
    auto& world = f.eras;
    auto& turns = f.processor;
    GameCore::Reporting::Notification::CommemorationAvailable notice{2};
    Simulation::DecisionSources sources{.eras = &world};
    Simulation::PlayerDecisions owner{.player = 2, .sources = &sources};
    GameCore::XP2::Reporting::Notification::Manager notifications;
    notifications.Initialize(nullptr);
    const Simulation::AutoDecision definition{Simulation::DecisionType::CommemorationAvailable, 1, false};
    auto first = notifications.Create(definition, owner, {});
    auto active = notifications.Create(definition, owner, {});
    auto pool = first->pool;
    first->Release();
    Check(pool->available.size() == 1 && active->pool == pool, "released commemoration in pool");
    GameCore::Reporting::Notification::CommemorationAvailable::Unregister(*pool);
    GameCore::Reporting::Notification::CommemorationAvailable::Unregister(*pool);
    Check(pool->available.empty() && active->pool == pool && active->GetEndTurnBlocking(owner) == 0x31782ea7,
          "unregister clears only unused records");
    GameCore::Reporting::Notification::Instance record;
    record.InitializeDecision(Simulation::DecisionType::CommemorationAvailable, owner);
    Check(record.GetEndTurnBlocking(owner) == 0x31782ea7, "remaining commemoration blocker");
    Check(!notice.IsExpired(world) && notice.IsValidForPhase(turns), "one choice, no phase");
    turns.phase = 0;
    turns.phases[0].segment->tactical = false;
    Check(!notice.IsValidForPhase(turns), "commemoration requires tactical phase");
    turns.phases[0].segment->tactical = true;
    turns.phases[0].segment->strategic = false;
    Check(notice.IsValidForPhase(turns), "strategic commands irrelevant");

    PlayerSignals signals;
    GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest::Begun begun;
    PlayerView context{f.game.players[2]};
    Parameters params{std::make_shared<GameEffects::SimpleRequirementDefinition>(), std::make_shared<ModifierObject>(100),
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
    auto subject = f.objects.MakeObject(&f.game.players[2]);
    auto values = std::make_shared<GameEffects::SimpleModifierDefinition>();
    values->arguments = {{"Amount", "-1.00390625"}};
    GameEffects::EffectParameters arguments{f.effects, std::make_shared<Simulation::Modifiers::DefinitionRef>(values), subject};
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount> factory;
    auto effect = factory.Create(arguments);
    Check(effect && !effect->Apply({}, 1) && effect->Apply(subject, 1) && world.always_allowed[2] == -2 &&
          effect->Remove(subject, 1) && !world.always_allowed[2], "signed Q8 count");
    values->arguments.clear();
    Check(effect->Initialize(arguments) && effect->Apply(subject, 1) && !world.always_allowed[2], "zero default");
    values->arguments = {{"Amount", "1.99609375"}};
    Check(effect->Initialize(arguments), "positive amount");
    f.game.game_attached = false;
    GameCore::Context::Globals::ms_pkCurrentGame = nullptr;
    Check(!effect->Apply(subject, 1) && !effect->Remove(subject, 1) && !world.always_allowed[2] &&
          notice.IsExpired(world), "missing game guard");
    GameCore::Context::Globals::ms_pkCurrentGame = &f.registry;
    f.game.game_attached = true;
    {
        GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest requirement(queries, begun);
        Check(begun.Empty() && !requirement.IsActive() && !requirement.GetDefinition(),
              "requirement constructor leaves the signal detached");
        Check(requirement.Initialize(params) && requirement.OnInitialize(params) &&
              requirement.Test() == GameEffects::RequirementState::NotMet, "zero count and replacement subscription");
        Check(effect->Apply(subject, 1) && requirement.Test() == GameEffects::RequirementState::Met && !requirement.IsMet(),
              "permission change awaits signal");
        game_interface = false;
        Check(requirement.Test() == GameEffects::RequirementState::NotMet, "missing game interface");
        game_interface = true;
        f.game.game_attached = false;
        Check(requirement.Test() == GameEffects::RequirementState::NotMet, "detached game");
        f.game.game_attached = true;
        player_present = false;
        Check(requirement.Test() == GameEffects::RequirementState::NotMet, "unresolved context player");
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
        Check(effect->Remove(subject, 1) && world.always_allowed[2] == 0, "count removed");
        requirement.OnCommemorationBegun(none, 2);
        Check(!requirement.IsMet() && tests == 2, "matching player invalidates for any type");
    }
    begun.Emit(0, 2);
    Check(tests == 2 && !f.gameplay.calls, "destruction disconnects listener without RNG");
}

void TestCommemorationEffects() {
    namespace mods = Simulation::Modifiers;
    EraGame f;
    ActiveGame active_game{f.registry};
    GameEffects::ModifierSystem system;
    Id requests = 0;
    constexpr Hash hash = 0x98123456u;
    auto owner = f.objects.MakeObject(&f.game.players[2], 5, hash);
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

    using Product = GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount;
    auto factory = std::make_shared<mods::EffectFactory>(mods::BindEffectFactory(
        f.effects, std::make_shared<GameEffects::Factories::EffectFactory<Product>>()));
    std::vector<std::string> attached;
    auto primary = owner->GetPrimaryObject();
    factory->create = [&, create = factory->create](const mods::Definition& definition, const mods::Object& object) {
        Check(object == primary, "same primary player for each definition");
        attached.push_back(definition->id);
        auto effect = create(definition, object);
        Check(effect.has_value(), "commemoration effect factory");
        effect->apply = [&, apply = effect->apply](const mods::Object& subject, Id id) {
            system.ClearAllModifierDefinitions();
            return apply(subject, id);
        };
        return effect;
    };
    system.GetLibrary().factories.emplace(0,
        std::make_shared<GameEffects::Factories::DynamicModifierFactory>(mods::Resolve{}, nullptr, factory));
    for (const auto* name : {"second", "first"}) {
        auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
        definition->id = name;
        definition->arguments = {{"Amount", "1"}};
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
    auto& list = g.m.current;
    auto& history = g.m.completed;
    Check(QuestData{} == QuestData{0,-1,-1,-1,-1,-1,-1,-1,-1}, "blank record");
    std::vector<Id> choices{2, 3, 4};
    GameCore::Random r;
    r.Initialize(17);
    Check(RemoveAtRandom(choices, r) == 3 && choices == std::vector<Id>{2, 4} &&
          r.seed == 0x5e2b6576 && r.calls == 1, "uniform removal");
    m.Initialize({Kind::conversion, Kind::trade_route});
    Check(m.meeting_signal && m.era_signal == EraSignal::game && m.GetType(Kind::trade_route) == 1 &&
          m.GetType(Kind::great_person) == none, "definition order and game era signal");
    g.actor.created_religion = true;
    g.actor.religion = 5;
    g.client.capital = Capital{{2, 2}, 2};
    const auto legal = [&](Id a, Id b) { return m.logic[1]->IsValidToStartQuest(PlayerTypes(a), PlayerTypes(b)); };
    Check(legal(1, 0) && !legal(0, 1) && !legal(1, 1) && !legal(none, 0) && !legal(1, none) &&
          !legal(1, 3) && m.GetType(Kind::district) == none, "base guards");
    const auto trade = m.definitions.back();
    m.definitions.pop_back();
    Check(!legal(1, 0), "missing definition rejects a registered quest");
    m.definitions.push_back(trade);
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
    m.report = [&](const QuestData& q) {
        Check(list.empty() && m.assigned == 9 && q.m_iID == 8, "id before start, insert after report");
    };
    m.AttemptNewQuests(1, 0);
    m.report = {};
    Check(list == std::vector<QuestData>{{1, 1, 0, 1, 8, 11, -1, -1, -1}} &&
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
    Check(list == std::vector<QuestData>{QuestData{}} && m.assigned == 1 && count == 2 &&
          g.rng.calls == 2, "revalidation failure appends blank record");
    m.outgoing_routes = {};
    m.Initialize({Kind::trade_route, Kind::conversion});
    m.assigned = std::numeric_limits<Id>::max();
    g.rng.Initialize(3);
    m.AttemptNewQuests(1, 0);
    Check(list.front().m_eType == QuestTypes(1) && list.front().m_iPrimaryParameter == 5 && g.rng.seed == 0xc5531b80 &&
          m.assigned == std::numeric_limits<Id>::min(), "collection order and id wrap");
}

void TestSignals() {
    Game g;
    auto& m = g.m;
    auto& list = g.m.current;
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
    Check(list.size() == 2 && list[0].m_eClient == PlayerTypes(0) && list[1].m_eClient == PlayerTypes(1) &&
          list[1].m_iID == 1 && g.rng.calls == 2, "meeting attempts in both directions");
    g.owners[0].level = CivilizationLevel{true, false};
    g.owners[1].level = CivilizationLevel{false, true};
    m.Initialize({Kind::trade_route});
    m.signals.game_era.Emit(2, 2);
    Check(list.empty(), "game era disconnected in player mode");
    m.signals.player_era.Emit(0, 2, 2);
    Check(list.size() == 2 && list[0].m_eClient == PlayerTypes(3) && list[1].m_eClient == PlayerTypes(1) &&
          list[0].m_eActor == PlayerTypes(0) && list[1].m_eActor == PlayerTypes(0), "only changing actor receives attempts");
    m.game_eras = true;
    m.Initialize({Kind::trade_route});
    m.signals.player_era.Emit(0, 2, 3);
    Check(list.empty(), "previous player era listener released");
    m.signals.game_era.Emit(3, 3);
    Check(list.size() == 4 && list[0].m_eClient == PlayerTypes(3) && list[0].m_eActor == PlayerTypes(2) &&
          list[1].m_eClient == PlayerTypes(3) && list[1].m_eActor == PlayerTypes(0) && list[2].m_eClient == PlayerTypes(1) &&
          list[2].m_eActor == PlayerTypes(2) && list[3].m_eClient == PlayerTypes(1) && list[3].m_eActor == PlayerTypes(0) &&
          g.rng.calls == 8, "ever alive order, client outer loop");
    m.OnGameEraChanged(2, 3);
    m.OnPlayerChangeEra(0, 2, 3);
    Check(g.rng.calls == 8, "existing assignments block direct era callbacks");
    m.OnWarDeclared(Kind::trade_route, 0, 1);
    m.OnWarDeclared(Kind::trade_route, 3, 2);
    Check(list[0].m_eState == CANCELLED && list[1].m_eState == ACTIVE && list[2].m_eState == ACTIVE &&
          list[3].m_eState == CANCELLED, "either war direction");
    m.OnPlayerDestroyed(Kind::trade_route, 3);
    m.OnPlayerDestroyed(Kind::trade_route, 2);
    Check(list[1].m_eState == CANCELLED && list[2].m_eState == CANCELLED, "either role destroyed");
    g.m.DoTurn();
    Check(list.empty() && g.m.completed.empty(), "cancelled records never enter history");
}

void TestLifecycle() {
    Game g;
    auto& m = g.m;
    m.Initialize({Kind::trade_route});
    QuestData q;
    m.outgoing_routes = [](Id, Id) { return 1; };
    Check(!QuestCallbackTest::Valid(*m.logic[0], 1, 0), "existing route");
    m.logic[0]->StartQuest(q, PlayerTypes(1), PlayerTypes(0), 3);
    Check(q == QuestData{}, "invalid start leaves data intact");
    m.outgoing_routes = {};
    m.report = [&](const QuestData& row) { g.envoys.order += char('0' + int(row.m_eState)); };
    m.notify = [&](const QuestData&) { g.envoys.order += 'N'; };
    m.logic[0]->StartQuest(q, PlayerTypes(1), PlayerTypes(0), 3);
    m.logic[0]->StartQuest(q, PlayerTypes(1), PlayerTypes(0), 4);
    Check(q.m_iID == 3 && q.m_eState == ACTIVE && g.envoys.order == "1N", "start once");
    g.influence.duplicate_first_tokens = 1;
    m.turn = 23;
    Check(m.logic[0]->CompleteQuest(q) && !m.logic[0]->CompleteQuest(q) && q.m_eState == COMPLETED && q.m_iTurnCompleted == 23 &&
          g.envoys.received == 2 && g.envoys.order == "1N2NE" &&
          g.influence.tokens_to_give == 0, "report, notify, free envoy with first-token bonus");
    m.logic[0]->CancelQuest(q);
    Check(q.m_eState == COMPLETED, "finished quests cannot be cancelled");
    g.client.blocked_from.set(0);
    QuestCallbackTest::Complete(*m.logic[0], q);
    Check(g.envoys.received == 2, "blocked free token rejected");
    g.client.blocked_from.reset(0);
    QuestCallbackTest::Complete(*m.logic[0], q);
    Check(g.envoys.received == 3, "recipient receives free token");
    q.m_eState = ACTIVE;
    q.m_iTurnCompleted = none;
    m.logic[0]->CancelQuest(q);
    Check(q.m_eState == CANCELLED && q.m_iTurnCompleted == none && !m.logic[0]->CompleteQuest(q) &&
          g.envoys.order == "1N2NEE3", "cancel only reports");
    m.signals.met.Emit(0, 1);
    m.OnTradeRouteStarted(1, 0);
    m.OnTradeRouteStarted(0, none);
    Check(g.m.current.front().m_eState == ACTIVE, "wrong destination");
    m.OnTradeRouteStarted(0, 1);
    Check(g.m.current.front().m_eState == COMPLETED && g.m.completed.empty() &&
          g.envoys.received == 4, "reward before cleanup");
    g.m.DoTurn();
    m.OnPlayersMet(1, 0);
    Check(g.m.current.empty() && g.m.completed.size() == 1 && g.rng.calls == 1,
          "no fallback when last completed is sole valid candidate");
}

void TestConversionAndCamp() {
    Game g;
    auto& m = g.m;
    auto& list = g.m.current;
    m.Initialize({Kind::conversion, Kind::clear_camp});
    QuestData q;
    QuestCallbackTest::Start(*m.logic[0], q);
    Check(q.m_iPrimaryParameter == none && !QuestCallbackTest::Valid(*m.logic[0], 1, 0), "no religion");
    g.actor.created_religion = true;
    g.actor.religion = 4;
    Check(!QuestCallbackTest::Valid(*m.logic[0], 1, 0) && !m.GetClientLocation(1).IsValid(), "no capital");
    g.client.capital = Capital{{1, 7}, 4};
    Check(!QuestCallbackTest::Valid(*m.logic[0], 1, 0), "already converted");
    g.client.capital->majority = 5;
    QuestCallbackTest::Start(*m.logic[0], q);
    Check(QuestCallbackTest::Valid(*m.logic[0], 1, 0) && q.m_iPrimaryParameter == 4, "target is actor religion");
    m.AttemptNewQuests(1, 0);
    m.OnCityChangesReligion(1, false, 4);
    m.OnCityChangesReligion(1, true, 3);
    Check(list.front().m_eState == ACTIVE, "need matching capital and religion");
    m.OnCityChangesReligion(1, true, 4);
    Check(list.front().m_eState == COMPLETED && g.envoys.received == 1, "capital conversion");

    m.Initialize({Kind::clear_camp});
    const Simulation::Map::LiveCityMap map{20, 16, true, false};
    m.map = &map;
    std::vector<Id> plots(map.GetPlotCount(), none);
    m.improvements = plots;
    const Simulation::PlotCoord near{16, 7}, far{15, 7};
    Check(m.GetMaximumCampDistance() == 5 && m.GetClientLocation(1) == Simulation::PlotCoord{1, 7} &&
          !m.IsCampNearClient(1, near), "no camp type");
    m.camp = 9;
    plots[map.GetPlotIndex(far)] = 9;
    Check(m.IsCampNearClient(1, near) && !m.IsCampNearClient(1, far) &&
          !m.IsAnyCampNearClient(1), "wrapped radius five");
    plots[map.GetPlotIndex(near)] = 9;
    Check(QuestCallbackTest::Valid(*m.logic[0], 1, 0) &&
          !QuestCallbackTest::Valid(*m.logic[0], 0, 1), "camp depends on the client capital");
    Check(m.IsAnyCampNearClient(1), "nearby camp");
    m.AttemptNewQuests(1, 0);
    m.OnImprovementDestroyedByUnit(9, 2, near);
    m.OnImprovementDestroyedByUnit(8, 0, near);
    m.OnImprovementDestroyedByUnit(9, 0, far);
    Check(list.front().m_eState == ACTIVE, "other camp remains");
    plots[map.GetPlotIndex(near)] = none;
    m.OnImprovementDestroyedByUnit(9, 2, near);
    Check(list.front().m_eState == CANCELLED, "rival cleared last nearby camp");
    plots[map.GetPlotIndex(near)] = 9;
    m.AttemptNewQuests(1, 0);
    plots[map.GetPlotIndex(near)] = none;
    m.OnImprovementDestroyedByUnit(9, 0, near);
    Check(list.back().m_eState == COMPLETED && g.envoys.received == 2, "actor completion precedes rescan");
}

void TestBoosts() {
    Game g;
    auto& m = g.m;
    auto& list = g.m.current;
    m.Initialize({Kind::tech_boost, Kind::civic_boost});
    GameCore::Game::Techs techs;
    GameCore::Game::Culture civics;
    for (Id i = 0; i < 7; ++i) {
        const Id era = i == 5 ? 0 : i == 6 ? none : 1;
        techs.definitions.push_back({50, era});
        techs.nodes.emplace_back(GameCore::TechTypes{i}, true, -1);
        civics.definitions.push_back({50, era});
        civics.nodes.emplace_back(GameCore::CivicTypes{i}, true, -1);
        if (i != 2) {
            techs.boosts.push_back({i, 40});
            civics.boosts.push_back({i, 40});
        }
    }
    techs.iteration = {GameCore::TechTypes{3}, GameCore::TechTypes{0}};
    civics.iteration = {GameCore::CivicTypes{3}, GameCore::CivicTypes{0}};
    GameCore::Player::Techs research{techs};
    GameCore::Player::Culture culture{civics};
    m.techs = &techs;
    m.culture = &civics;
    g.actor.techs = &research;
    g.actor.culture = &culture;
    research.acquired[1] = culture.acquired[1] = true;
    research.boost_triggered[4] = culture.boost_triggered[4] = true;
    Check(QuestCallbackTest::Valid(*m.logic[0], 1, 0) &&
          !QuestCallbackTest::Valid(*m.logic[0], 0, 1), "tech eligibility uses the actor");
    Check(m.IsTechBoostValid(0, 3) && !m.IsTechBoostValid(0, 2) &&
          m.IsAnyTechBoostValid(0) && m.FindValidTechBoosts(0) == std::vector<Id>{0, 3},
          "Eureka definition order, excludes known, triggered, missing, wrong era");
    Check(QuestCallbackTest::Valid(*m.logic[1], 1, 0) &&
          !QuestCallbackTest::Valid(*m.logic[1], 0, 1), "civic eligibility uses the actor");
    Check(m.IsCivicBoostValid(0, 3) && !m.IsCivicBoostValid(0, 4) &&
          m.IsAnyCivicBoostValid(0) && m.FindValidCivicBoosts(0) == std::vector<Id>{0, 3},
          "inspiration uses same era rule");
    QuestData q;
    QuestCallbackTest::Start(*m.logic[0], q);
    Check(q.m_iPrimaryParameter == 0 && g.rng.calls == 1, "direct tech roll");
    QuestCallbackTest::Start(*m.logic[1], q);
    Check(q.m_iPrimaryParameter == 3 && g.rng.calls == 2, "direct civic roll");
    g.rng.Initialize(1);
    m.AttemptNewQuests(1, 0);
    Check(list.front() == QuestData{1,1,0,0,0,11,-1,3,-1} &&
          g.rng.seed == 0x967eb0e7 && g.rng.calls == 2, "type then target RNG");
    m.OnTechnologyBoosted(2, 3);
    m.OnTechnologyResearched(0, 0);
    Check(list.front().m_eState == ACTIVE, "match actor and tech");
    // A successful tech subscriber starts its scan over. Make a previously
    // skipped record match during the first award, without resizing the vector.
    list.insert(list.begin(), QuestData{1,1,0,0,91,10,-1,2,-1});
    m.report = [&](const QuestData& row) {
        if (row.m_iID == 0 && row.m_eState == COMPLETED) list[0].m_iPrimaryParameter = 3;
    };
    Simulation::Research::ResearchEffects effects;
    effects.dispatch = [&](Simulation::Research::ResearchStep step, Id id) {
        if (step == Simulation::Research::ResearchStep::game_boosted) m.signals.tech_boost.Emit(0, id);
    };
    research.TriggerBoost(techs, 3, 0, effects);
    Check(list.front().m_eState == COMPLETED && list.back().m_eState == COMPLETED && g.envoys.received == 2 &&
          g.rng.calls == 2 && !m.IsTechBoostValid(0, 3), "Eureka subscriber restarts");
    m.report = {};
    list.push_back({1,1,0,0,92,10,-1,0,-1});
    m.OnTechnologyResearched(0, 0);
    Check(list.back().m_eState == CANCELLED, "acquisition without Eureka cancels");
    g.m.DoTurn();
    m.AttemptNewQuests(1, 0);
    Check(list.front().m_eType == QuestTypes(1) && list.front().m_iPrimaryParameter == 3 && g.rng.calls == 4 &&
          g.rng.seed == 0xc46b9b3d, "history excludes tech, inspiration target rolled");
    m.OnCivicBoosted(0, 0);
    m.OnCivicCulturevated(2, 3);
    Check(list.front().m_eState == ACTIVE, "unrelated civic signals");
    culture.TriggerBoost(civics, 3);
    m.OnCivicBoosted(0, 3);
    Check(list.front().m_eState == COMPLETED && g.envoys.received == 3 &&
          !m.IsCivicBoostValid(0, 3), "inspiration completes");
    list.push_back({1,1,0,1,93,10,-1,0,-1});
    m.OnCivicCulturevated(0, 0);
    Check(list.back().m_eState == CANCELLED, "acquisition without inspiration cancels");
    g.actor.era = none;
    QuestCallbackTest::Start(*m.logic[0], q);
    Check(!m.IsAnyTechBoostValid(0) && q.m_iPrimaryParameter == none, "missing era no tech");
    QuestCallbackTest::Start(*m.logic[1], q);
    Check(!m.IsAnyCivicBoostValid(0) && q.m_iPrimaryParameter == none && g.rng.calls == 4,
          "missing era no civic, no additional draws");
}

void TestUnits() {
    Game g;
    auto& m = g.m;
    auto& list = g.m.current;
    m.Initialize({Kind::train_unit});
    GameCore::Game::Techs techs;
    GameCore::Game::Culture civics;
    techs.definitions = {{25}};
    Simulation::Test::SetResearchNodes(techs, {{0}});
    civics.definitions = {{25}};
    Simulation::Test::SetResearchNodes(civics, {{0}});
    GameCore::Player::Techs research{techs};
    GameCore::Player::Culture culture{civics};
    m.techs = &techs;
    m.culture = &civics;
    g.actor.techs = &research;
    g.actor.culture = &culture;
    const Unit units[] = {{true,0,0,5,1,none,none,{none,1}}, {true,6,0,0,2,0,0},
                          {true,0,0,0,1}, {false,1,0,0,1}, {true,0,2,0,1}};
    m.units = units;
    g.actor.trainable = {true,true,true,true,false};
    Check(QuestCallbackTest::Valid(*m.logic[0], 1, 0) &&
          !QuestCallbackTest::Valid(*m.logic[0], 0, 1), "unit eligibility uses the actor");
    Check(m.IsAnyUnitValid(0) && m.IsUnitValid(0, 0) &&
          m.FindValidUnits(0) == std::vector<Id>{0} && !m.IsUnitUpgradeAvailable(0, 0),
          "actor trainability, combat, era and upgrade gates");
    QuestData q;
    QuestCallbackTest::Start(*m.logic[0], q);
    Check(q.m_iPrimaryParameter == 0 && g.rng.calls == 1, "single unit draw");
    m.AttemptNewQuests(1, 0);
    research.acquired[0] = true;
    m.OnTrainUnitTechnologyResearched(0, 0);
    Check(list.front().m_eState == ACTIVE, "upgrade needs both prerequisites");
    culture.acquired[0] = true;
    m.OnTrainUnitCivicCulturevated(0, 7);
    Check(m.IsUnitUpgradeAvailable(0, 0) && list.front().m_eState == CANCELLED &&
          !m.IsAnyUnitValid(0), "any civic rechecks upgrades");
    research.acquired[0] = false;
    m.AttemptNewQuests(1, 0);
    research.acquired[0] = true;
    m.OnTrainUnitTechnologyResearched(0, 8);
    Check(list.back().m_eState == CANCELLED, "any technology rechecks upgrades");
    g.actor.trainable[1] = false;
    m.AttemptNewQuests(1, 0);
    m.OnUnitCreated(2, 0);
    Check(list.back().m_eState == ACTIVE, "wrong owner");
    m.OnUnitCreated(0, 0);
    Check(list.back().m_eState == COMPLETED && g.envoys.received == 1, "matching unit");
}

void TestLiveGreatPerson() {
    Game g;
    EraGame f;
    f.people.classes = {{.unit = 0}};
    f.people.individuals = {{0, 0}};
    f.people.Initialize(&f.game, true);
    Simulation::GreatPeople::GreatGrants grants{f.grants, f.eras, f.defs};
    f.people.grants = &grants;
    f.grants.types = {{.hash = 0x3000}};
    f.grants.plot = [](const auto&, const auto&) { return Simulation::Initialization::PlacementPlot{}; };
    g.m.people = &f.people;
    g.m.Initialize({Kind::great_person});
    auto& signal = f.game.GetSignals().great_person_created;
    g.m.current.push_back({1, 1, 0, 0, 1, 4, -1, 0, -1});
    GameCore::Unit::Instance ordinary{0, 0, 11};
    signal.Emit(nullptr, 0, -1, 0);
    signal.Emit(&ordinary, 0, -1, 0);
    Check(g.m.current.front().m_eState == ACTIVE, "only a live Great Person completes the quest");
    Check(f.people.CreatePerson(0, 0, f.p->location) && g.m.current.front().m_eState == COMPLETED &&
          g.envoys.received == 1 && !g.rng.calls && !f.gameplay.calls, "direct award completes a class quest");
    g.m.Uninitialize();
    Check(signal.Empty(), "teardown releases the live subscription");
}

void TestDistrictsAndPeople() {
    Game g;
    auto& m = g.m;
    auto& list = g.m.current;
    m.Initialize({Kind::district});
    GameCore::Game::GreatPeople people;
    people.eras = {{3, 0}, {1, 0}, {0, 0}, {2, 0}};
    m.eras = people.eras;
    const District districts[] = {{true,2,1.5f}, {true,1,-1}, {false,1,2}, {true,0,3},
                                  {true,1,1}, {true,none,1}, {true,2,3}};
    m.districts = districts;
    g.actor.zoneable = {true,true,true,true,true,true,false};
    g.actor.district_counts = {1,4,0,0,1,0,0};
    Check(QuestCallbackTest::Valid(*m.logic[0], 1, 0) &&
          !QuestCallbackTest::Valid(*m.logic[0], 0, 1), "district eligibility uses the actor");
    Check(m.IsDistrictValid(0, 0) && !m.IsDistrictValid(0, 4) && m.IsAnyDistrictValid(0) &&
          m.FindValidDistricts(0) == std::vector<Id>{0,1}, "specialty, era, fractional cap");
    QuestData q;
    QuestCallbackTest::Start(*m.logic[0], q);
    Check(q.m_iPrimaryParameter == 0 && g.rng.calls == 1, "district choice");
    m.AttemptNewQuests(1, 0);
    m.OnDistrictConstructed(0, 4);
    Check(list.front().m_eState == ACTIVE, "wrong district");
    m.OnDistrictConstructed(0, 0);
    Check(list.front().m_eState == COMPLETED && g.envoys.received == 1, "matching district");

    m.Initialize({Kind::great_person});
    people.classes.resize(4);
    people.present = {{0,none,0,2,20}, {1,none,1,3,20}, {2,none,2,0,20}, {3,none,3,1,20}};
    Simulation::GreatPeople::Player player;
    player.id = 0;
    player.alive = true;
    player.can_earn_great_people = true;
    player.has_spawn_location = [](Id type) { return type != 3; };
    GameCore::Player::GreatPeoplePoints points{people, &player};
    g.actor.points = &points;
    m.people = &people;
    Check(QuestCallbackTest::Valid(*m.logic[0], 1, 0) &&
          !QuestCallbackTest::Valid(*m.logic[0], 0, 1), "person class eligibility uses the actor");
    Check(m.IsClassValid(0, 1) && !m.IsClassValid(0, 2) && m.IsAnyClassValid(0) &&
          m.FindValidClasses(0) == std::vector<Id>{0,1}, "through next era, spawn required");
    QuestCallbackTest::Start(*m.logic[0], q);
    Check(q.m_iPrimaryParameter == 1 && g.rng.calls == 4, "person class choice");
    m.AttemptNewQuests(1, 0);
    const auto target = list.front().m_iPrimaryParameter;
    m.OnGreatPersonCreated(2, true, target);
    Check(list.front().m_eState == ACTIVE, "rival and class still available");
    people.present[target] = {};
    m.OnGreatPersonCreated(0, false, target);
    Check(list.front().m_eState == ACTIVE, "ordinary unit ignored");
    m.OnGreatPersonCreated(2, true, 3);
    Check(list.front().m_eState == CANCELLED, "any class triggers availability check");
    m.AttemptNewQuests(1, 0);
    const auto remaining = list.back().m_iPrimaryParameter;
    people.present[remaining] = {};
    m.OnGreatPersonCreated(0, true, remaining);
    Check(list.back().m_eState == COMPLETED && g.envoys.received == 2, "match precedes availability");
}
} // namespace

int main() {
    try {
        TestPlayer();
        TestConstructors();
        TestRegisteredGame();
        TestLiveTargets();
        TestCommemorationRequirement();
        TestCommemorationEffects();
        TestRegistration();
        TestQuestText();
        TestCallbacks();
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

// XP2 test 0x26a7a10 Manager::GetActiveQuestDescription

// XP2 test 0x2d2abf0 CommemorationAvailable::CommemorationAvailable
// XP2 test 0x2d2ad80 CommemorationAvailable::~CommemorationAvailable

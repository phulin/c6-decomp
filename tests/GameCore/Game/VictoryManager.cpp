#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Messages/Factory.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "DefinitionContext.hpp"
#include "RequirementFixture.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/Game.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameCore/AI/PlayerKnowledge.hpp"
#include "ConstructionFixture.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameEffects/Requirements/Victory.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/Effects/Stats.hpp"

#include "Serialization/Stream.hpp"
#include "Serialization/MessageStream.hpp"

#include <array>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
using namespace Simulation::Victory;
using Log = std::vector<std::string>;

void Check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

struct Set final : RequirementSet {
    Set(Log& log, std::string key) : log(log), key(std::move(key)) {}
    Log& log;
    std::string key;
    std::function<void(const RequirementSet*)> callback;
    int state = 1;
    int reads = 0;
    bool met = false;
    bool available = true;
    int value = 0;

    int GetState() override {
        ++reads;
        return state;
    }
    bool IsMet() const override { return met; }
    bool GetProgress(int& current, int& total) const override {
        log.push_back("read " + key);
        current = value;
        total = 100;
        return available;
    }
    Unsubscribe Subscribe(std::function<void(const RequirementSet*)> changed) override {
        callback = std::move(changed);
        return [this] {
            callback = {};
            log.push_back("drop " + key);
        };
    }
    void Fire() {
        auto invoke = callback;
        invoke(this);
    }
};

struct Host final : VictoryEffects {
    Log log;
    Player a{0, 7}, b{1, 7}, c{2, 3}, minor{3, 11, false};
    std::vector<const Player*> alive{&a, &b, &c, &minor};
    std::vector<const Player*> majors{&a, &b, &c};
    std::function<void(const Player&)> add;
    std::function<void(Id)> on_defeat;
    std::function<void()> on_win;
    Id local_player = 2;
    Id session_recipient = 2;
    DefeatRoster roster{100, 0, 0, {}, {}};
    bool met = true;
    bool war = true;
    std::string missing;
    std::shared_ptr<RequirementSet> default_defeat;
    std::shared_ptr<RequirementSet> team_set;

    Host() {
        defeats = {{123, true, false}, {124, false, true, true}, {125, true, false, false}};
        victories = {{0xf0000000u, true, false}, {42, false, true, true}, {0, true, false, false}};
    }

    Unsubscribe SubscribePlayer(std::function<void(const Player&)> added) override {
        add = std::move(added);
        return [this] {
            add = {};
            log.emplace_back("unhook");
        };
    }
    std::shared_ptr<RequirementSet> GetRequirementSet(Scope scope, Id owner, Id type) override {
        std::string key = scope == Scope::Team ? "t" : scope == Scope::Player ? "p" : "g";
        key += std::to_string(owner) + "/" + std::to_string(type);
        log.push_back("get " + key);
        if (key == "p0/0" && default_defeat) {
            return std::move(default_defeat);
        }
        if (key == "t7/0" && team_set) {
            return std::move(team_set);
        }
        if (key == missing) {
            return {};
        }
        return std::make_shared<Set>(log, key);
    }
    const Player* GetValidPlayer(Id player) const override {
        for (auto* p : {&a, &b, &c, &minor}) {
            if (p->id == player && p->valid) {
                return p;
            }
        }
        return nullptr;
    }
    std::span<const Player* const> GetAlive() const override { return alive; }
    std::span<const Player* const> GetAliveMajors() const override { return majors; }
    const DefeatRoster* GetRoster(Id) const override { return &roster; }
    Id GetLocalPlayer() const override { return local_player; }
    bool HasMet(Id, Id) const override { return met; }
    bool IsAtWarWith(Id, Id) const override { return war; }
    void TeamWon(Id team, Id type) override {
        log.push_back("win " + std::to_string(team) + "/" + std::to_string(type));
        if (on_win) {
            on_win();
        }
    }
    void PlayerDefeated(Id player, Id type) override {
        log.push_back("lost " + std::to_string(player) + "/" + std::to_string(type));
        if (on_defeat) {
            on_defeat(player);
        }
    }
    void Report(Event event, Id owner, Id type) override {
        log.push_back((event == Event::TeamWon ? "W " : "D ") +
                      std::to_string(owner) + "/" + std::to_string(type));
    }
    void RequestSession(Id player, Id local_player, std::uint32_t statement) override {
        Check(statement == 0x07ad627c && local_player == session_recipient, "defeat session arguments");
        log.push_back("session " + std::to_string(player));
    }
};

std::shared_ptr<Set> AsSet(std::shared_ptr<RequirementSet> set) {
    Check(set != nullptr, "expected a requirement");
    return std::static_pointer_cast<Set>(set);
}

void CheckSetup() {
    Host h;
    GameCore::Game::VictoryManager m(h);
    Check(!m.IsInitialized() && m.GetWinningTeam() == none &&
          m.GetWinningVictoryType() == none, "new manager");
    Check(m.Initialize() && m.IsInitialized() && m.Initialize(), "idempotent setup");
    Check(m.IsDefeatEnabled(123) && m.IsDefeatEnabled(1) && !m.IsDefeatEnabled(125) &&
          !m.IsDefeatEnabled(35), "defeat defaults, overrides and unknown hash");
    Check(m.IsVictoryEnabled(0) && m.IsVictoryEnabled(-268435456) && m.IsVictoryEnabled(42) &&
          !m.IsVictoryEnabled(2) && !m.IsVictoryEnabled(171), "index takes precedence over hash");
    Check(!m.InitializePlayer(Player{4, 8, true, false}), "invalid player");
    Check(m.InitializePlayer(Player{4, 8, true, false, true}) &&
          m.InitializePlayer(Player{5, 9, true, false, false, true}), "excluded before validity");
    h.world_builder = true;
    Check(m.InitializePlayer(h.a) && h.log.empty(), "world builder skips setup");
    h.world_builder = false;
    Check(m.InitializeGlobalDefeats(), "global init");
    h.add(h.a);
    h.add(h.b);
    h.add(h.minor);
    Check(h.log == Log{"get g-1/1", "get t7/0", "get t7/1", "get p0/0", "get p1/0", "get p3/0"},
          "global scope, one team registration and per-player defeats");
    auto global = AsSet(m.GetDefeatRequirements(124, none));
    auto victory = AsSet(m.GetVictoryRequirements(42, 7));
    const auto& live = m.GetVictoryRequirements();
    Check(live.size() == 2 && int(live.front().owner) == 7 && int(live.front().type) == 0 &&
          int(live.back().type) == 1 && live.back().set == victory, "ordered live victory bindings");
    Check(!m.GetVictoryRequirements(42, 0) && !m.GetDefeatRequirements(99, 0), "no match");
    global->state = victory->state = 3;
    global->reads = victory->reads = 0;
    h.log.clear();
    m.CullRequirements();
    Check(global->reads == 2 && victory->reads == 2 && !global->callback && !victory->callback &&
          h.log == Log{"drop g-1/1", "drop t7/1"}, "two-pass cull in defeat then victory order");
    Check(live.size() == 1 && live.front().set == m.GetVictoryRequirements(0, 7),
          "culling visible through the existing collection reference");
    Check(!m.GetDefeatRequirements(1, none) && !m.GetVictoryRequirements(1, 7), "culled entries");
    m.Uninitialize();
    m.Uninitialize();
    Check(live.empty(), "uninitialize releases the live entries");
    Check(!m.IsInitialized() && !h.add && h.log == Log{"drop g-1/1", "drop t7/1",
          "unhook", "drop p0/0", "drop p1/0", "drop p3/0", "drop t7/0"}, "teardown ordering");
}

void CheckDestruction() {
    Host h;
    std::weak_ptr<RequirementSet> victory, defeat;
    {
        GameCore::Game::VictoryManager manager(h);
        manager.Initialize();
        manager.InitializeGlobalDefeats();
        h.add(h.a);
        h.add(h.b);
        victory = manager.GetVictoryRequirements(1, 7);
        defeat = manager.GetDefeatRequirements(0, 0);
        h.log.clear();
    }
    Check(victory.expired() && defeat.expired() && !h.add &&
          h.log == Log{"drop t7/1", "drop t7/0", "drop p1/0", "drop p0/0", "drop g-1/1", "unhook"},
          "implicit destruction unwinds vectors in reverse before player handle");
    h.log.clear();
    {
        GameCore::Game::VictoryManager manager(h);
        manager.Initialize();
        manager.Uninitialize();
    }
    Check(h.log == Log{"unhook"}, "no second disconnect after explicit teardown");
}

void CheckVictoryEnabled() {
    Simulation::Test::ConstructionFixture world;
    Simulation::Test::DefinitionContext catalog(world.game);
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& rows = const_cast<GameCore::Definition::VictoryCollection&>(GameCore::Definitions::GetVictoryDefinitions());
    for (auto name : {"VICTORY_SCORE", "VICTORY_CULTURE"}) {
        auto row = std::make_unique<GameCore::Definition::Victory>();
        row->SetVictoryType(name);
        rows.push_back(std::move(row));
    }
    Host h;
    h.victories = {{rows.At(0)->GetTypeHash(), true, false}, {rows.At(1)->GetTypeHash(), false, false}};
    GameCore::Game::VictoryManager manager(h);
    manager.Initialize();
    Simulation::Modifiers::Events::Objects objects{world.cities, world.yields, {}};
    GameEffects::Instance effects{objects.pool};
    auto game = std::make_shared<GameEffects::Objects::Game>(objects, 0, 0);
    using Requirement = GameEffects::Requirements::GameVictoryEnabled;
    Requirement enabled;
    Simulation::Test::CheckFreshRequirement(enabled);
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>(
        "SCORE_ENABLED", GameCore::Utilities::MakeHash(Requirement::GetTypeName()));
    def->arguments = {{"VictoryType", "VICTORY_SCORE"}};
    GameEffects::RequirementParameters parameters{effects, def, {}, game};
    Check(enabled.Initialize(parameters) && enabled.GetState() == GameEffects::NeverMet, "no active victory manager");
    world.game.victory = &manager;
    def->arguments.clear();
    Check(enabled.Initialize(parameters) && !enabled.IsMet(), "unresolved victory type");
    def->arguments = {{"VictoryType", "VICTORY_CULTURE"}};
    Check(enabled.Initialize(parameters) && !enabled.IsMet(), "disabled victory");
    def->arguments = {{"VictoryType", "VICTORY_SCORE"}};
    Check(enabled.Initialize(parameters) && enabled.IsMet(), "active game independent of modifier context");
    auto inverse = std::make_shared<GameEffects::SimpleRequirementDefinition>(*def);
    inverse->inverse = true;
    auto& system = effects.GetRequirementSystem();
    system.AddRequirementDefinition(inverse);
    const auto leaf = system.GetRequirement(game, game, inverse->id);
    Check(std::dynamic_pointer_cast<Requirement>(leaf) && leaf->GetState() == GameEffects::NeverMet,
          "registered constant applies definition inversion");
    manager.Uninitialize();
    Check(enabled.IsMet() && !leaf->IsMet(), "enablement fixed at initialization");
}

void CheckVictoryStream() {
    Simulation::Test::ConstructionFixture world;
    Simulation::Test::DefinitionContext catalog(world.game);
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& rows = const_cast<GameCore::Definition::VictoryCollection&>(GameCore::Definitions::GetVictoryDefinitions());
    Host host;
    host.victories.clear();
    for (auto name : {"VICTORY_SCORE", "VICTORY_CULTURE"}) {
        auto row = std::make_unique<GameCore::Definition::Victory>();
        row->SetVictoryType(name);
        row->SetCollectionIndex(rows.GetCount());
        host.victories.push_back({row->GetTypeHash(), true, false});
        rows.push_back(std::move(row));
    }
    GameCore::Game::VictoryManager manager(host);
    manager.Initialize();
    auto save = [&] {
        std::ostringstream out;
        Serialization::OStream stream{out, world.defs, {}};
        Check(&(stream << manager) == &stream, "victory writer chaining");
        return out.str();
    };
    auto load = [&](std::string bytes) {
        std::istringstream in(bytes);
        Serialization::IStream stream{in, world.defs, {}};
        Check(&(stream >> manager) == &stream && in.peek() == EOF, "victory reader boundary");
    };
    const auto empty = save();
    host.add(host.a);
    host.add(host.c);
    auto losing = AsSet(manager.GetVictoryRequirements(0, 3));
    losing->value = -9;
    AsSet(manager.GetVictoryRequirements(1, 3))->value = 88;
    load(empty);
    Check(losing->callback && manager.GetVictoryRequirements().size() == 4, "unfinished load keeps live sets");
    manager.SetWinningTeam(7, 1);
    const auto won = save();
    std::ostringstream wire;
    using Simulation::MessageStream::Write;
    Write(wire, 3);
    Write(wire, 7);
    Write(wire, rows.At(1)->GetTypeHash());
    Write(wire, 4u);
    for (int team : {7, 3}) {
        for (int type : {0, 1}) {
            Write(wire, team);
            Write(wire, rows.At(type)->GetTypeHash());
            Write(wire, team == 7 ? 0 : type == 0 ? -9 : 88);
            Write(wire, 100);
        }
    }
    Check(won == wire.str(), "winner and ordered rows use individual victory hashes");

    manager.Uninitialize();
    manager.Initialize();
    host.add(host.a);
    host.add(host.c);
    losing = AsSet(manager.GetVictoryRequirements(0, 3));
    auto defeat = AsSet(manager.GetDefeatRequirements(0, 2));
    host.log.clear();
    try {
        load(won.substr(0, won.size() - 1));
        Check(false, "accepted truncated progress row");
    } catch (const std::runtime_error& e) {
        Check(std::string_view(e.what()) == "short message body", "truncation fails on missing field");
    }
    Check(losing->callback && manager.GetWinningTeam() == 7 && host.log.empty(),
          "winner assigned before progress, live requirements retained on short read");
    load(won);
    int current, total;
    Check(manager.GetWinningTeam() == 7 && manager.GetWinningVictoryType() == 1 &&
          manager.GetVictoryRequirements().empty() && !losing->callback && defeat->callback &&
          host.log == Log{"drop t7/0", "drop t7/1", "drop t3/0", "drop t3/1"},
          "restore detaches both teams in order without dispatching a win or dropping defeats");
    Check(!manager.GetVictoryProgress(3, 0, current, total) &&
          manager.GetVictoryProgress(3, 1, current, total) && current == -9 && total == 100,
          "XP2 reuses winning hash for every row and first match wins");
    auto unknown = won;
    unknown.replace(8, 4, std::string(4, '\xff'));
    load(unknown);
    Check(manager.GetWinningTeam() == 7 && manager.GetWinningVictoryType() == none,
          "unresolved victory hash retains winning team");
    load(empty);
    Check(manager.GetWinningTeam() == none && manager.GetWinningVictoryType() == none &&
          !manager.GetVictoryProgress(3, 1, current, total), "empty record replaces prior progress");
    try {
        load(std::string(4, 0));
        Check(false, "accepted unknown victory record version");
    } catch (const std::invalid_argument&) {}
}

void CheckPlayerKnowledge() {
    Host host;
    GameCore::Game::VictoryManager manager(host);
    manager.Initialize();
    host.add(host.a);
    host.add(host.c);
    Simulation::Test::ConstructionFixture world;
    world.game.victory = &manager;
    world.config.slots[0].team = 7;
    GameCore::AI::PlayerKnowledge knowledge;
    knowledge.Update(world.game);
    Check(!knowledge.VictoryProgress().raw, "unknown player");
    knowledge.Initialize(GameCore::PlayerTypes{0});
    auto first = AsSet(manager.GetVictoryRequirements(0, 7));
    auto second = AsSet(manager.GetVictoryRequirements(1, 7));
    first->value = 57;
    second->value = 33;
    AsSet(manager.GetVictoryRequirements(0, 3))->value = 98;
    knowledge.Update(world.game);
    Check(knowledge.VictoryProgress().raw == 145, "maximum progress for the known team");
    auto copy = knowledge;
    auto moved = std::move(copy);
    first->available = false;
    second->value = -20;
    knowledge.Update(world.game);
    Check(!knowledge.VictoryProgress().raw && moved.VictoryProgress().raw == 145, "refresh and copy");
    moved.Initialize(GameCore::PlayerTypes{-1});
    moved.Update(world.game);
    Check(moved.VictoryProgress().raw == 145, "invalid player skips reset");
}

void CheckVictory() {
    Host h;
    GameCore::Game::VictoryManager m(h);
    m.Initialize();
    h.add(h.a);
    h.missing = "t3/0";
    h.add(h.c);
    auto first = AsSet(m.GetVictoryRequirements(0, 7));
    auto second = AsSet(m.GetVictoryRequirements(1, 7));
    first->value = -20;
    second->available = false;
    Check(!m.GetVictoryRequirements(0, 3), "missing requirement skipped");
    int current = 1, total = 2;
    Check(m.GetVictoryProgress(7, 42, current, total) && !current && !total, "failed read is present");
    Check(m.GetVictoryProgress(7, 0, current, total) && current == -20 && total == 100, "live progress");
    Check(!m.GetVictoryProgress(3, 0, current, total) && !current && !total, "absent resets outputs");
    std::vector<Progress> out{{99, 99, 99, 99}};
    m.Fill(std::array<Id, 3>{3, 1, 7}, out);
    Check(out == std::vector<Progress>{{3, 1, 0, 100}, {7, 0, -20, 100}, {7, 1, 0, 0}},
          "fill live rows in team map then definition order");

    h.log.clear();
    h.majors = {&h.a, &h.b};
    Check(!m.SetWinningTeam(none, 0) && !m.SetWinningTeam(7, none), "sentinels rejected");
    Check(m.SetWinningTeam(7, 42) && m.GetWinningTeam() == none, "handler requires index");
    Check(m.SetWinningTeam(7, 1) && m.GetWinningTeam() == none, "only one distinct team");
    second->callback(nullptr);
    second->Fire();
    Check(h.log.empty(), "rejected attempts leave all bindings intact");
    h.majors.push_back(&h.c);
    h.on_win = [&] {
        Check(m.GetWinningTeam() == 7 && m.GetWinningVictoryType() == 1 &&
              !m.GetVictoryRequirements(0, 7) && m.GetDefeatRequirements(0, 0),
              "winner and bindings visible during signal");
        Check(m.GetVictoryProgress(7, 0, current, total) && current == -20, "snapshot before signal");
    };
    second->met = true;
    second->Fire();
    Check(h.log == Log{"read t7/0", "drop t7/0", "read t7/1", "drop t7/1",
                       "read t3/1", "drop t3/1", "win 7/1", "W 7/1"}, "win sequence");
    first->value = 80;
    Check(m.GetVictoryProgress(7, -268435456, current, total) && current == -20 && total == 100,
          "frozen progress by hash");
    Check(m.GetVictoryProgress(7, 1, current, total) && !current && !total, "failed read frozen");
    m.Fill(std::array<Id, 1>{7}, out);
    Check(out.empty() && !m.SetWinningTeam(3, 0), "fill ignores snapshots and winner locked");
    h.add(h.b);
    Check(!m.GetVictoryRequirements(0, 7) && m.GetDefeatRequirements(0, 1), "late join after win");
    m.Uninitialize();
    Check(m.GetWinningTeam() == 7 && !m.GetVictoryProgress(7, 0, current, total), "winner retained");
    m.Initialize();
    Check(m.GetWinningTeam() == none && m.GetWinningVictoryType() == none, "winner reset");
    h.on_win = {};
    Check(m.SetWinningTeam(9, 2) && m.GetWinningTeam() == 9, "no enabled or membership guard");
    m.HandleTeamVictory(3, 0);
    Check(m.GetWinningTeam() == 3 && m.GetWinningVictoryType() == 0,
          "direct handler bypasses setter's existing-winner guard");
}

void CheckNotices() {
    using Kind = DefeatNotice::Kind;
    Host h;
    GameCore::Game::VictoryManager manager(h);
    manager.Initialize();
    h.add(h.a);
    h.log.clear();
    h.a.human = h.b.human = h.c.human = true;
    DefeatCity cities[]{{0, false, {1, 1}}, {0, true, {2, 2}, true}};
    DefeatUnit units[]{{0, 1, 0}, {0, 0, 100, true, {}, {3, 3}}};
    h.roster.cities = cities;
    std::vector<DefeatNotice> notices;
    h.notify_defeat = [&](const DefeatNotice& notice) {
        notices.push_back(notice);
        h.log.emplace_back("notice");
    };
    h.on_defeat = [&](Id) { h.local_player = 1; };
    h.session_recipient = 1;
    manager.HandlePlayerDefeat(0, 0);
    Check(notices == std::vector<DefeatNotice>{{1, Kind::Known, {2, 2}, 0, true, true},
                                               {2, Kind::Known, {2, 2}, 0, true, false}} &&
          h.log == Log{"notice", "notice", "drop p0/0", "lost 0/0", "D 0/0", "session 0"},
          "capital with no units, remote war flag, local player reread after signal");

    h.c.human = false;
    h.war = false;
    cities[1].location = Simulation::PlotCoord::Default();
    notices.clear();
    h.log.clear();
    manager.HandlePlayerDefeat(0, 0);
    Check(notices == std::vector<DefeatNotice>{{1, Kind::Known, Simulation::PlotCoord::Default(), 0, true}} &&
          h.log == Log{"notice", "lost 0/0", "D 0/0"}, "no units skips other cities, peace skips session");
    h.roster.units = units;
    manager.HandlePlayerDefeat(0, 0);
    Check(notices.back().location == cities[0].location, "first valid city before unit");
    cities[0].location = {-9999, 1};
    manager.HandlePlayerDefeat(0, 0);
    Check(notices.back().location == units[1].location, "delayed unit after invalid city and unit");
    units[1].location = {5, -9999};
    manager.HandlePlayerDefeat(0, 0);
    Check(notices.back().location == units[1].location, "retain last invalid coordinate");

    notices.clear();
    h.a.human = false;
    h.war = true;
    h.met = false;
    cities[1].location = {5, 5};
    manager.HandlePlayerDefeat(0, 0);
    manager.HandlePlayerDefeat(3, 0);
    h.minor.ever_alive = false;
    manager.HandlePlayerDefeat(3, 0);
    Check(notices == std::vector<DefeatNotice>{{1, Kind::Unknown}, {1, Kind::UnknownCityState}},
          "unmet subjects hide identity and location, never-alive subject sends nothing");
}

void CheckDefeat() {
    Host h;
    GameCore::Game::VictoryManager m(h);
    m.Initialize();
    h.add(h.a);
    h.add(h.b);
    h.add(h.c);
    h.c.human = true;
    h.log.clear();
    m.HandlePlayerDefeat(50, 0);
    m.HandlePlayerDefeat(0, 123);
    Check(h.log.empty(), "invalid player and non-index defeat");
    auto loss = AsSet(m.GetDefeatRequirements(0, 0));
    loss->callback(nullptr);
    loss->Fire();
    Check(h.log.empty() && loss->callback, "null and unmet player loss ignored");
    loss->met = true;
    loss->Fire();
    Check(h.log == Log{"drop p0/0", "lost 0/0", "D 0/0", "session 0"} &&
          m.GetVictoryRequirements(1, 7) && !m.GetDefeatRequirements(0, 0), "teammate survives");
    h.alive.erase(h.alive.begin());
    h.a.alive = false; // still in the supplied major list
    h.met = false;
    h.log.clear();
    h.on_defeat = [&](Id player) {
        Check(player == 1 && !m.GetVictoryRequirements(0, 7) &&
              !m.GetVictoryRequirements(1, 3) && m.GetVictoryRequirements(0, 3),
              "defeat signal sees final bindings");
    };
    namespace msg = Simulation::Messages;
    msg::Manager delivery;
    delivery.Initialize();
    delivery.BindRetirement(m);
    auto retirement = Simulation::Test::CreateMessage(GameCore::Messages::PlayerRetire{});
    Check(std::string_view(retirement->GetInstanceName()) == "PlayerRetire" && !retirement->GetUnreadiesTurn() &&
          retirement->player == -1, "retirement defaults");
    retirement->Execute(m);
    GameCore::Messages::PlayerRetire{64}.Execute(m);
    Check(h.log.empty(), "invalid retirement does not notify");
    retirement->Init(1);
    const auto bytes = msg::Encode(*retirement);
    Check(bytes.size() == 8, "retirement message width");
    delivery.QueueMessage(1, bytes);
    delivery.ProcessMessages();
    Check(h.log == Log{"drop p1/0", "drop t7/0", "drop t7/1", "drop t3/1", "lost 1/0", "D 1/0"},
          "last teammate removed before multi-team pruning, no session for unmet observer");
    Check(m.GetWinningTeam() == none, "no automatic win on defeat");
}

constexpr std::array<std::string_view, 3> names{"UNIT_OTHER", "UNIT_SETTLER", "UNIT_SETTLER"};

void CheckRoster() {
    DefeatCity cities[]{{0, true}, {0}};
    DefeatUnit units[]{{0, 0, 0}, {0, 1, 100}, {0, 1, 0, true}};
    DefeatRoster roster{100, 0, 0, cities, units};
    GameEffects::Requirements::PlayerDefaultDefeat rule;
    Check(!rule.OnInitialize(none, names) && rule.Test(nullptr) == 3, "reject missing owner first");
    Check(rule.OnInitialize(0, names) && rule.Test(nullptr) == 1, "missing subject after setup");
    Check(rule.Test(&roster) == 1, "no unit peak yet");
    roster.peak_units = 1;
    Check(rule.Test(&roster) == 2, "unrelated, dead and delayed units cannot save player");
    auto& settler = units[1];
    Check(settler.GetMaxDamage(100) == 100 && settler.IsDead(100), "global damage threshold");
    settler.max_damage = 101;
    Check(settler.GetMaxDamage(85) == 101 && !settler.IsDead(85) && rule.Test(&roster) == 1,
          "first matching definition, dynamic threshold, later living unit");
    settler.max_damage = 0;
    Check(settler.IsDead(100), "zero override retained");
    settler.damage = -1;
    Check(!settler.IsDead(100), "signed damage");
    roster.peak_cities = -1;
    roster.units = {};
    Check(rule.Test(&roster) == 1, "nonzero city peak and later living city");
    cities[1].delayed_death = true;
    roster.units = units;
    Check(rule.Test(&roster) == 2, "no living city takes precedence over living settler");
    roster.cities = {};
    Check(rule.Test(&roster) == 2, "empty city collection after founding");
    Check(rule.OnInitialize(0, names, {.ignore_cities = true}) && rule.Test(&roster) == 1,
          "ignore cities uses unit branch");
    roster.units = {};
    Check(rule.Test(&roster) == 2, "empty collection after first unit");
    Check(rule.OnInitialize(0, names, {.ignore_units = true}) && rule.Test(&roster) == 2,
          "ignore units still tests cities");
    roster.peak_cities = 0;
    Check(rule.Test(&roster) == 1, "ignore units before first city");

    roster.units = units;
    settler.delayed_death = true;
    for (auto name : {"NO_UNIT", "unit_settler"}) {
        Check(rule.OnInitialize(0, names, {.unit_type = name}) && rule.Test(&roster) == 1,
              "explicit wildcard and unresolved case-sensitive name");
        units[0].delayed_death = true;
        Check(rule.Test(&roster) == 2, "wildcard rejects delayed units");
        units[0].delayed_death = false;
    }
    Check(rule.OnInitialize(0, names, {.unit_type = "UNIT_OTHER"}) && rule.Test(&roster) == 1,
          "explicit type index zero");
}

struct RosterHost final : DefeatEffects {
    explicit RosterHost(Log& log) : log(log) {}
    Log& log;
    DefeatRoster roster{100, 0, 0, {}, {}};
    std::function<void(const DefeatCity*)> city;
    std::function<void(const DefeatUnit*)> unit;

    const DefeatRoster* GetRoster(Id owner) const override {
        Check(owner == 0, "resolve original subject");
        log.emplace_back("test");
        return &roster;
    }
    Unsubscribe SubscribeCityDestroyed(std::function<void(const DefeatCity*)> fn) override {
        log.emplace_back("+city");
        city = std::move(fn);
        return [this] { city = {}; log.emplace_back("-city"); };
    }
    Unsubscribe SubscribeUnitDestroyed(std::function<void(const DefeatUnit*)> fn) override {
        log.emplace_back("+unit");
        unit = std::move(fn);
        return [this] { unit = {}; log.emplace_back("-unit"); };
    }
};

void CheckRequirementConstruction() {
    Log log;
    RosterHost events(log);
    {
        GameEffects::Requirements::PlayerDefaultDefeat leaf;
        Check(!leaf.IsActive() && leaf.GetInstanceId() == -1 && !leaf.GetDefinition() &&
              leaf.Test() == GameEffects::RequirementState::NeverMet && !leaf.Bind(events),
              "default defeat starts without a subject or subscriptions");
    }
    Check(log.empty(), "unused leaf has no cleanup effects");

    auto exercise = [&]<class Record>() {
        Simulation::Requirements::Signal<> signal;
        int calls = 0;
        Record source;
        Check(!source.set && !source.handle.get(), "new requirement has empty set and handle");
        source.owner = decltype(source.owner)(9);
        source.type = decltype(source.type)(4);
        if constexpr (requires { source.requires_multiple_teams; }) source.requires_multiple_teams = true;
        source.set = std::make_shared<Set>(log, "moved");
        std::weak_ptr set = source.set;
        source.handle = signal.SubscribeHandle([&] { ++calls; });
        const auto key = source.handle.get();
        {
            Record target(std::move(source));
            Check(!source.set && !source.handle.get() && target.set == set.lock() &&
                  target.handle.get() == key, "move construction transfers set and handle");
            Record assigned;
            assigned.set = std::make_shared<Set>(log, "replaced");
            std::weak_ptr old = assigned.set;
            Check(&(assigned = std::move(target)) == &assigned && old.expired() &&
                  !target.set && !target.handle.get() && assigned.set == set.lock() &&
                  assigned.handle.get() == key, "move assignment releases old set and transfers handle");
            Check(int(assigned.owner) == 9 && int(assigned.type) == 4 &&
                  source.owner == assigned.owner && target.type == assigned.type, "scalar fields copied");
            if constexpr (requires { assigned.requires_multiple_teams; })
                Check(assigned.requires_multiple_teams && target.requires_multiple_teams &&
                      source.requires_multiple_teams, "team condition copied");
            signal.Emit();
        }
        Check(calls == 1 && signal.Empty() && set.expired(), "destruction drops the transferred registration");
    };
    exercise.operator()<GameCore::Game::VictoryManager::DefeatRequirement>();
    exercise.operator()<GameCore::Game::VictoryManager::VictoryRequirement>();
}

void CheckDefaultDefeat() {
    Host h;
    RosterHost events(h.log);
    GameEffects::Requirements::PlayerDefaultDefeat rule;
    Check(!rule.Bind(events) && h.log.empty(), "no subscriptions for absent owner");
    rule.OnInitialize(0, names);
    auto subject = std::make_shared<Simulation::Requirements::ModifierObject>(39);
    h.default_defeat = rule.Bind(events, subject);
    {
        auto bound = std::dynamic_pointer_cast<GameEffects::RequirementSets::TestAll>(h.default_defeat);
        Check(bound && bound->GetContext() == subject && bound->GetSubject() == subject &&
              bound->GetRequirements().size() == 1 &&
              bound->GetRequirements().front()->GetSubject() == subject, "stock set and leaf");
    }
    Check(h.log == Log{"+city", "+unit", "test"}, "subscribe city then unit before evaluation");
    GameCore::Game::VictoryManager manager(h);
    manager.Initialize();
    h.add(h.a);
    auto set = manager.GetDefeatRequirements(0, 0);
    int current = 8, total = 9;
    Check(set->GetState() == 1 && !set->IsMet() && set->GetProgress(current, total) &&
          current == 0 && total == 1, "initial unmet state");
    h.log.clear();
    DefeatCity other_city{1};
    DefeatUnit other_owner{1, 1, 100}, other_type{0, 0, 100};
    events.city(nullptr);
    events.city(&other_city);
    events.unit(nullptr);
    events.unit(&other_owner);
    events.unit(&other_type);
    Check(h.log.empty(), "null, foreign or mismatched destruction ignored");
    DefeatUnit settler{0, 1, 0};
    events.roster.peak_units = 1;
    events.roster.units = {&settler, 1};
    events.unit(&settler);
    Check(h.log == Log{"test"} && set->GetState() == 1, "roster still contains living victim");
    const std::weak_ptr pending = set;
    h.on_defeat = [&](Id player) {
        auto live = pending.lock();
        Check(player == 0 && !manager.GetDefeatRequirements(0, 0) && live && live->GetState() == 2 &&
              live->IsMet() && live->GetProgress(current, total) && current == 1 && total == 1,
              "state and binding removal visible during loss");
    };
    auto late = set->Subscribe([&](const RequirementSet*) { h.log.emplace_back("late"); });
    auto removed = set->Subscribe([&](const RequirementSet*) { h.log.emplace_back("removed"); });
    removed();
    set.reset(); // The manager holds the only remaining strong reference.
    auto notify = events.unit;
    settler.delayed_death = true;
    notify(&settler);
    Check(pending.expired(), "last reference released after dispatch");
    notify(&settler);
    late();
    Check(h.log == Log{"test", "test", "lost 0/0", "D 0/0", "late", "-city", "-unit"} &&
          !events.unit && !events.city, "one terminal change, safe self-removal and teardown");

    h.log.clear();
    rule.OnInitialize(0, names, {.ignore_units = true});
    events.roster.peak_cities = 1;
    DefeatCity city{0};
    events.roster.cities = {&city, 1};
    set = rule.Bind(events);
    city.delayed_death = true;
    auto destroy = events.city;
    destroy(nullptr);
    destroy(&city);
    destroy(&city); // Last leaf reference was dropped by the first matching event.
    Check(set->IsMet() && h.log == Log{"+city", "test", "test", "-city"}, "city loss alone");
    h.log.clear();
    rule.OnInitialize(0, names, {.ignore_cities = true, .unit_type = "NO_UNIT"});
    set = rule.Bind(events);
    set->Subscribe([&](const RequirementSet*) { h.log.emplace_back("unexpected"); });
    Check(set->IsMet() && h.log == Log{"+unit", "test", "-unit"}, "initial loss has no replay");
    h.log.clear();
    events.roster.peak_units = 0;
    set = rule.Bind(events);
    events.unit(&other_type);
    set.reset();
    Check(h.log == Log{"+unit", "test", "test", "-unit"}, "wildcard event and early destruction");
    h.log.clear();
    rule.OnInitialize(0, names, {.ignore_units = true, .ignore_cities = true});
    set = rule.Bind(events);
    Check(h.log == Log{"test"} && !set->IsMet(), "both ignored skips subscriptions");
}

void CheckTeamRequirements() {
    namespace req = Simulation::Requirements;
    struct Condition final : GameEffects::Requirements::SimpleRequirement {
        GameEffects::RequirementState state = GameEffects::RequirementState::NotMet;
        GameEffects::RequirementState Test() override { return state; }
    };
    auto first = std::make_shared<Condition>();
    auto second = std::make_shared<Condition>();
    first->Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>(2)});
    second->Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>(1)});
    auto definition = std::make_shared<GameEffects::SimpleRequirementSetDefinition>();
    definition->members = {"one", "two"};
    auto set = std::make_shared<GameEffects::RequirementSets::TestAll>();
    set->Initialize({definition, {}, {}, [&](auto&, auto&, auto id) {
        return id == "one" ? first : second;
    }});
    Host h;
    h.team_set = set;
    GameCore::Game::VictoryManager manager(h);
    manager.Initialize();
    h.add(h.a);
    int current, total;
    first->state = GameEffects::RequirementState::Met;
    first->Invalidate();
    Check(manager.GetVictoryProgress(7, 0, current, total) && current == 200 && total == 300 &&
          manager.GetWinningTeam() == none, "weighted live team progress");
    second->SetState(GameEffects::RequirementState::MetOnce, true);
    Check(set->IsMet() && manager.GetWinningTeam() == none,
          "trigger resets silently after the callback sees a transient state");
    second->Invalidate();
    second->state = GameEffects::RequirementState::AlwaysMet;
    second->Invalidate();
    Check(manager.GetWinningTeam() == 7 && manager.GetWinningVictoryType() == 0 &&
          set->GetRequirements() == std::vector<req::Leaf>{first},
          "permanent success pruned before dispatch");
    first->state = GameEffects::RequirementState::NotMet;
    first->Invalidate();
    Check(!set->IsMet() && !manager.GetVictoryRequirements(0, 7) &&
          manager.GetVictoryProgress(7, 0, current, total) && current == 1 && total == 1,
          "manager froze progress before disconnecting");
}

void CheckGlobalDefeat() {
    Host h;
    GameCore::Game::VictoryManager m(h);
    m.Initialize();
    m.InitializeGlobalDefeats();
    h.add(h.c);
    h.add(h.a);
    h.add(h.minor);
    h.majors = {&h.c, &h.a};
    h.log.clear();
    h.on_defeat = [&](Id) { h.majors.clear(); };
    auto global = AsSet(m.GetDefeatRequirements(1, none));
    global->callback(nullptr);
    global->Fire();
    Check(h.log.empty() && global->callback && m.GetVictoryRequirements(1, 7),
          "null and unmet global losses do not detach any requirements");
    global->met = true;
    global->Fire();
    Check(h.log == Log{"drop t3/0", "drop t3/1", "drop t7/0", "drop t7/1",
                       "drop p2/0", "lost 2/1", "D 2/1", "drop p0/0", "lost 0/1", "D 0/1"},
          "global defeat snapshots major order after detaching victories");
    int current = 10, total = 20;
    Check(global->callback && m.GetDefeatRequirements(0, 3) &&
          !m.GetVictoryProgress(7, 0, current, total), "minor and global survive, no progress saved");
}

namespace leaves {
using namespace Simulation::Requirements;
struct Fixture {
    Host host;
    GameCore::Game::VictoryManager manager{host};
    GameCore::Game::DiplomaticRelations relations{4};
    GameCore::Player::Instance players[4];
    GameCore::Game::Culture culture;
    GameCore::Player::Culture first{culture}, second{culture};
    Simulation::Civics::Major majors[2]{{0, 7, first}, {1, 7, second}};
    Simulation::Civics::TourismWorld tourism{majors[0], majors, 2};
    GameCore::Player::Treasury treasury{1};
    GameCore::Player::Congress congress;
    GameCore::Player::Stats stats{treasury, congress};
    Simulation::Economic speed{150};
    int turn = 1;
    int ids[3]{0, 1, 2};
    PlayerView a{players[0], nullptr, &first}, b{players[1], nullptr, &second};
    PlayerView c{players[2]}, minor{players[3]};
    const PlayerView* views[4]{&a, &b, &c, &minor};
    PlayerSignals signals;
    PlayerQueries queries{signals,
        [](const Object& obj) -> std::optional<int> { if (obj) return obj->GetInstanceId(); return {}; },
        [this](int id) { return id >= 0 && id < 4 ? views[id] : nullptr; }};
    RelationQueries world{relations, turn, ids, [](int) { return true; }};
    Parameters params{std::make_shared<GameEffects::SimpleRequirementDefinition>(), std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    VictorySignals events{queries, world, host,
        [this](const Object& obj) { return obj == params.context && obj ? &manager : nullptr; },
        [this](int id) { return id == 0 ? &tourism : nullptr; },
        [this](int id) { return id == 1 ? &stats : nullptr; }, speed, 51};

    Fixture() {
        for (int i = 0; i < 4; ++i) players[i].id = i;
        congress.id = 1;
        stats.science_changed = [&](int id) { events.science_changed.Emit(id); };
        majors[0].met.set(1);
    }
    template<class T> void Register(std::string_view name) {
        GameEffects::RequirementSystem system;
        Check(name == T::GetTypeName() && events.Register(system, 1, name), "victory leaf name");
        auto leaf = system.leaf_types.at(1).create();
        Check(std::dynamic_pointer_cast<T>(leaf) && leaf->GetInstanceId() == -1 &&
              !leaf->IsActive() && !leaf->GetDefinition(), "fresh victory leaf");
        Check(leaf->Initialize(params), "initialize victory leaf");
    }
};

void Registration() {
    Fixture f;
    f.Register<GameEffects::Requirements::PlayerHasScienceVP>("REQUIREMENT_PLAYER_HAS_SCIENCE_VICTORY_POINTS");
    f.Register<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory>("REQUIREMENT_PLAYER_IS_WINNING_ANY_VICTORY");
    f.Register<GameEffects::Requirements::PlayerIsCloseToVictory>("REQUIREMENT_PLAYER_IS_CLOSE_TO_VICTORY");
    f.Register<GameEffects::Requirements::TouristsExceedStaycationers>("REQUIREMENT_TOURISTS_EXCEED_STAYCATIONERS");
    Check(f.world.started.Empty() && f.events.science_changed.Empty(), "release subscriptions");
}

void Tourism() {
    Fixture f;
    GameEffects::Requirements::TouristsExceedStaycationers leaf(f.events);
    f.second.staycationers = 11;
    f.first.tourists_from[1] = 11;
    int current, total;
    Check(leaf.Initialize(f.params) && !leaf.IsMet() && leaf.GetProgress(current, total) &&
          current == 11 && total == 11, "tourist tie only completes progress");
    f.first.tourists_from[1] = 14;
    f.world.started.Emit(&f.minor);
    Check(!leaf.IsMet() && leaf.Test() == GameEffects::RequirementState::Met, "minor turn ignored");
    f.world.started.Emit(&f.c);
    Check(leaf.IsMet() && leaf.GetProgress(current, total) && current == 11 && total == 11,
          "any major refreshes, progress capped");
    f.majors[0].met.reset(1);
    Check(leaf.Test() == GameEffects::RequirementState::NotMet && leaf.GetProgress(current, total) && !current,
          "unmet major contributes no tourists");
    for (int id : {0, 3}) {
        f.params.subject = std::make_shared<ModifierObject>(id);
        Check(leaf.Initialize(f.params) && leaf.IsMet() && leaf.GetProgress(current, total) &&
              current == 1 && total == 1, "self or minor");
    }
    f.params.subject.reset();
    Check(leaf.Initialize(f.params) && !leaf.IsMet() && !leaf.GetProgress(current, total),
          "missing subject");
}

void Science() {
    Fixture f;
    GameEffects::Requirements::PlayerHasScienceVP leaf(f.events);
    Check(!leaf.IsActive() && leaf.GetInstanceId() == -1 && !leaf.GetDefinition() &&
          f.events.science_changed.Empty(), "fresh science leaf does not listen before setup");
    int current, total;
    f.stats.history.science_q8 = 76 * 256 + 127;
    Check(leaf.Initialize(f.params) && !leaf.IsMet() && leaf.GetProgress(current, total) &&
          current == 76 && total == 76, "whole progress hides fractional shortfall");
    ++f.stats.history.science_q8;
    f.events.science_changed.Emit(0);
    Check(!leaf.IsMet() && leaf.Test() == GameEffects::RequirementState::AlwaysMet, "only owner's score change refreshes");
    f.events.science_changed.Emit(1);
    Check(leaf.GetState() == GameEffects::RequirementState::AlwaysMet, "exact fractional threshold");
    f.stats.ChangeScienceVictoryPoints(-1);
    Check(!leaf.IsMet(), "live stats event");
    f.stats.ChangeScienceVictoryPoints(512);
    Check(leaf.IsMet() && leaf.GetProgress(current, total) && current == 78 && total == 76,
          "science progress uncapped");
    f.views[1] = nullptr;
    Check(!leaf.GetProgress(current, total) && current == 78 && total == 76, "stale player");
    f.params.subject.reset();
    Check(!leaf.Initialize(f.params) && f.events.science_changed.Empty(), "missing player");
}

void ScienceRate() {
    Fixture f;
    GameEffects::Requirements::PlayerHasScienceVP leaf(f.events);
    auto& stats = f.stats;
    stats.history.science_q8 = 76 * 256;
    Simulation::Test::PlayerAmountFixture live;
    live.upkeep.stats = &stats;
    auto effect = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>(live, nullptr);
    Check(leaf.Initialize(f.params) && !leaf.IsMet(), "science threshold starts at 76.5");
    Check(effect->Apply(live.recipient, 0) && !stats.GetScienceVictoryPointsPerTurn(),
          "missing amount defaults to zero");
    live.definition->arguments = {{"Amount", "0.25390625"}};
    Check(effect->Initialize(live.params) && effect->Apply(live.recipient, 0) && effect->Apply(live.recipient, 0) &&
          stats.GetScienceVictoryPointsPerTurn() == 130 && !leaf.IsMet(), "stack raw fractions");
    stats.DoTurnActivate();
    Check(leaf.IsMet() && stats.GetScienceVictoryPoints() == 76 * 256 + 130,
          "activation applies the accumulated rate and refreshes the live requirement");
    Check(effect->Remove(live.recipient, 0) && effect->Remove(live.recipient, 0) && effect->Remove(live.recipient, 0) &&
          stats.GetScienceVictoryPointsPerTurn() == -65 && leaf.IsMet(), "silent removal");
    stats.DoTurnActivate();
    Check(!leaf.IsMet(), "a negative rate can cross back below the threshold");
    live.definition->arguments = {{"Amount", "-8388608"}};
    Check(effect->Initialize(live.params) && effect->Remove(live.recipient, 0) &&
          stats.GetScienceVictoryPointsPerTurn() == INT32_MAX - 64, "signed negation wraps");
}

void Ranking() {
    Fixture f;
    f.host.victories.resize(2);
    Check(f.manager.Initialize(), "initialize victory definitions");
    for (auto* player : f.host.majors) f.host.add(*player);
    auto own = AsSet(f.manager.GetVictoryRequirements(0, 7));
    auto other = AsSet(f.manager.GetVictoryRequirements(0, 3));
    auto second = AsSet(f.manager.GetVictoryRequirements(1, 7));
    auto rival = AsSet(f.manager.GetVictoryRequirements(1, 3));
    own->value = other->value = 11;
    second->value = 40;
    rival->value = 41;
    GameEffects::Requirements::PlayerHasHighestRankInAnyVictory leaf(f.events);
    Check(leaf.Initialize(f.params) && !leaf.IsMet(), "ties and second place");
    second->value = 42;
    f.world.started.Emit(&f.minor);
    Check(leaf.IsMet(), "any turn, ignores teammate and accepts later victory");
    second->value = 41;
    leaf.OnGameTurnIncremented();
    Check(!leaf.IsMet(), "lost sole lead");
    own->value = 16777217;
    other->value = 16777216;
    Check(leaf.Test() == GameEffects::RequirementState::NotMet, "single precision tie");
    own->available = false;
    Check(leaf.Test() == GameEffects::RequirementState::Met, "unordered zero denominator comparison");
    f.host.victories.clear();
    Check(leaf.Test() == GameEffects::RequirementState::NotMet, "no victories");
    f.params.context.reset();
    Check(leaf.Initialize(f.params) && !leaf.IsMet(), "missing game");
}

void Threat() {
    Fixture f;
    GameEffects::Requirements::PlayerIsCloseToVictory leaf(f.events);
    bool threat = false;
    f.events.major_threat = [&](int observer, int other) {
        Check(observer == 0 && other == 1, "observer and subject");
        return threat;
    };
    Check(leaf.Initialize(f.params) && !leaf.IsMet(), "supplied diplomatic judgment");
    threat = true;
    f.world.started.Emit(&f.b);
    Check(!leaf.IsMet() && leaf.Test() == GameEffects::RequirementState::Met, "target turn skipped");
    f.world.started.Emit(&f.a);
    Check(leaf.IsMet(), "observer turn");
    f.params.subject.reset();
    Check(leaf.Initialize(f.params) && !leaf.IsMet(), "no threat without subject");
}
} // namespace leaves
} // namespace

int main() {
    try {
        leaves::Registration();
        leaves::Tourism();
        leaves::ScienceRate();
        leaves::Science();
        leaves::Ranking();
        leaves::Threat();
        CheckSetup();
        CheckDestruction();
        CheckVictoryEnabled();
        CheckVictoryStream();
        CheckPlayerKnowledge();
        CheckVictory();
        CheckDefeat();
        CheckNotices();
        CheckTeamRequirements();
        CheckGlobalDefeat();
        CheckRoster();
        CheckRequirementConstruction();
        CheckDefaultDefeat();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x237a740 GameTurnMaxReached::PushTextArguments

// XP2 test 0x23f4230 TeamDiplomaticVictory::PushTextArguments

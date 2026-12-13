#include "c6/messages.hpp"
#include "c6/victory.hpp"
#include "c6/victory_requirements.hpp"
#include "c6/initialization.hpp"
#include "c6/relations.hpp"
#include "c6/requirement_system.hpp"
#include "c6/stats.hpp"

#include <array>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
using namespace c6::victory;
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
    VictoryManager m(h);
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
    Check(live.size() == 2 && live.front().owner == 7 && live.front().type == 0 &&
          live.back().type == 1 && live.back().set == victory, "ordered live victory bindings");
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
        VictoryManager manager(h);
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
        VictoryManager manager(h);
        manager.Initialize();
        manager.Uninitialize();
    }
    Check(h.log == Log{"unhook"}, "no second disconnect after explicit teardown");
}

void CheckVictoryEnabled() {
    namespace req = c6::requirements;
    Host h;
    VictoryManager manager(h);
    manager.Initialize();
    GameVictoryEnabled no_game(nullptr, 42), missing(&manager, 0), disabled(&manager, 2),
                       enabled(&manager, 0xf0000000u), inverse(&manager, 42);
    const req::Parameters parameters{std::make_shared<req::Definition>()};
    Check(no_game.OnInitialize(parameters) && no_game.Test() == req::NeverMet &&
          missing.Initialize(parameters) && missing.GetState() == req::NeverMet &&
          disabled.Initialize(parameters) && disabled.GetState() == req::NeverMet,
          "missing game, zero hash and disabled victory");
    Check(enabled.Initialize(parameters) && enabled.GetState() == req::AlwaysMet &&
          inverse.Initialize({std::make_shared<req::Definition>(1, true)}) &&
          inverse.GetState() == req::NeverMet, "enabled high hash and inverse requirement");
    manager.Uninitialize();
    enabled.Invalidate();
    Check(enabled.IsMet(), "enablement fixed at initialization");
}

void CheckVictory() {
    Host h;
    VictoryManager m(h);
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
    VictoryManager manager(h);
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
    cities[1].location = c6::PlotCoord::Default();
    notices.clear();
    h.log.clear();
    manager.HandlePlayerDefeat(0, 0);
    Check(notices == std::vector<DefeatNotice>{{1, Kind::Known, c6::PlotCoord::Default(), 0, true}} &&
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
    VictoryManager m(h);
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
    namespace msg = c6::messages;
    msg::Manager delivery;
    delivery.Initialize();
    delivery.BindRetirement(m);
    auto retirement = msg::PlayerRetire::CreateMessage();
    Check(retirement->GetInstanceName() == "PlayerRetire" && !retirement->GetUnreadiesTurn() &&
          retirement->player == -1, "retirement defaults");
    retirement->Execute(m);
    msg::PlayerRetire{64}.Execute(m);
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
    PlayerDefaultDefeat rule;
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

void CheckDefaultDefeat() {
    Host h;
    RosterHost events(h.log);
    PlayerDefaultDefeat rule;
    Check(!rule.Bind(events) && h.log.empty(), "no subscriptions for absent owner");
    rule.OnInitialize(0, names);
    auto subject = std::make_shared<c6::requirements::ModifierObject>(39);
    h.default_defeat = rule.Bind(events, subject);
    {
        auto bound = std::dynamic_pointer_cast<c6::requirements::TestAll>(h.default_defeat);
        Check(bound && bound->GetContext() == subject && bound->GetSubject() == subject &&
              bound->GetRequirements().size() == 1 &&
              bound->GetRequirements().front()->GetSubject() == subject, "stock set and leaf");
    }
    Check(h.log == Log{"+city", "+unit", "test"}, "subscribe city then unit before evaluation");
    VictoryManager manager(h);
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
    namespace req = c6::requirements;
    struct Condition final : req::SimpleRequirement {
        req::State state = req::NotMet;
        req::State Test() override { return state; }
    };
    auto first = std::make_shared<Condition>();
    auto second = std::make_shared<Condition>();
    first->Initialize({std::make_shared<req::Definition>(2)});
    second->Initialize({std::make_shared<req::Definition>(1)});
    auto definition = std::make_shared<req::SetDefinition>();
    definition->members = {"one", "two"};
    auto set = std::make_shared<req::TestAll>();
    set->Initialize({definition, {}, {}, [&](auto&, auto&, auto id) {
        return id == "one" ? first : second;
    }});
    Host h;
    h.team_set = set;
    VictoryManager manager(h);
    manager.Initialize();
    h.add(h.a);
    int current, total;
    first->state = req::Met;
    first->Invalidate();
    Check(manager.GetVictoryProgress(7, 0, current, total) && current == 200 && total == 300 &&
          manager.GetWinningTeam() == none, "weighted live team progress");
    second->SetState(req::MetOnce, true);
    Check(set->IsMet() && manager.GetWinningTeam() == none,
          "trigger resets silently after the callback sees a transient state");
    second->Invalidate();
    second->state = req::AlwaysMet;
    second->Invalidate();
    Check(manager.GetWinningTeam() == 7 && manager.GetWinningVictoryType() == 0 &&
          set->GetRequirements() == std::vector<req::Leaf>{first},
          "permanent success pruned before dispatch");
    first->state = req::NotMet;
    first->Invalidate();
    Check(!set->IsMet() && !manager.GetVictoryRequirements(0, 7) &&
          manager.GetVictoryProgress(7, 0, current, total) && current == 1 && total == 1,
          "manager froze progress before disconnecting");
}

void CheckGlobalDefeat() {
    Host h;
    VictoryManager m(h);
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
using namespace c6::requirements;
struct Fixture {
    Host host;
    VictoryManager manager{host};
    c6::diplomacy::DiplomaticRelations relations{4};
    c6::initialization::Player players[4];
    c6::civics::GameCulture culture;
    c6::civics::PlayerCulture first{culture}, second{culture};
    c6::civics::Major majors[2]{{0, 7, first}, {1, 7, second}};
    c6::civics::TourismWorld tourism{majors[0], majors, 2};
    c6::Treasury treasury{1};
    c6::congress::Player congress;
    c6::stats::Stats stats{treasury, congress};
    c6::Economic speed{150};
    int turn = 1;
    int ids[3]{0, 1, 2};
    PlayerView a{players[0], nullptr, &first}, b{players[1], nullptr, &second};
    PlayerView c{players[2]}, minor{players[3]};
    const PlayerView* views[4]{&a, &b, &c, &minor};
    PlayerSignals signals;
    PlayerQueries queries{signals,
        [](const Object& obj) -> std::optional<int> { if (obj) return obj->instance_id; return {}; },
        [this](int id) { return id >= 0 && id < 4 ? views[id] : nullptr; }};
    RelationQueries world{relations, turn, ids, [](int) { return true; }};
    Parameters params{std::make_shared<Definition>(), std::make_shared<ModifierObject>(0),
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
        c6::modifiers::RequirementSystem system;
        Check(name == T::GetTypeName() && events.Register(system, 1, name), "victory leaf name");
        auto leaf = system.leaf_types.at(1).create();
        Check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(params), "create victory leaf");
    }
};

void Registration() {
    Fixture f;
    f.Register<PlayerHasScienceVP>("REQUIREMENT_PLAYER_HAS_SCIENCE_VICTORY_POINTS");
    f.Register<PlayerHasHighestRankInAnyVictory>("REQUIREMENT_PLAYER_IS_WINNING_ANY_VICTORY");
    f.Register<PlayerIsCloseToVictory>("REQUIREMENT_PLAYER_IS_CLOSE_TO_VICTORY");
    f.Register<TouristsExceedStaycationers>("REQUIREMENT_TOURISTS_EXCEED_STAYCATIONERS");
    Check(f.world.started.Empty() && f.events.science_changed.Empty(), "release subscriptions");
}

void Tourism() {
    Fixture f;
    TouristsExceedStaycationers leaf(f.events);
    f.second.staycationers = 11;
    f.first.tourists_from[1] = 11;
    int current, total;
    Check(leaf.Initialize(f.params) && !leaf.IsMet() && leaf.GetProgress(current, total) &&
          current == 11 && total == 11, "tourist tie only completes progress");
    f.first.tourists_from[1] = 14;
    f.world.started.Emit(&f.minor);
    Check(!leaf.IsMet() && leaf.Test() == Met, "minor turn ignored");
    f.world.started.Emit(&f.c);
    Check(leaf.IsMet() && leaf.GetProgress(current, total) && current == 11 && total == 11,
          "any major refreshes, progress capped");
    f.majors[0].met.reset(1);
    Check(leaf.Test() == NotMet && leaf.GetProgress(current, total) && !current,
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
    PlayerHasScienceVP leaf(f.events);
    int current, total;
    f.stats.history.science_q8 = 76 * 256 + 127;
    Check(leaf.Initialize(f.params) && !leaf.IsMet() && leaf.GetProgress(current, total) &&
          current == 76 && total == 76, "whole progress hides fractional shortfall");
    ++f.stats.history.science_q8;
    f.events.science_changed.Emit(0);
    Check(!leaf.IsMet() && leaf.Test() == AlwaysMet, "only owner's score change refreshes");
    f.events.science_changed.Emit(1);
    Check(leaf.GetState() == AlwaysMet, "exact fractional threshold");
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
    PlayerHasScienceVP leaf(f.events);
    auto& stats = f.stats;
    stats.history.science_q8 = 76 * 256;
    c6::stats::AdjustPlayerScienceVPPerTurn effect;
    Check(leaf.Initialize(f.params) && !leaf.IsMet(), "science threshold starts at 76.5");
    Check(effect.Initialize() && effect.Apply(stats) && !stats.GetScienceVictoryPointsPerTurn(),
          "missing amount defaults to zero");
    Check(effect.Initialize(65) && effect.Apply(stats) && effect.Apply(stats) &&
          stats.GetScienceVictoryPointsPerTurn() == 130 && !leaf.IsMet(), "stack raw fractions");
    stats.DoTurnActivate();
    Check(leaf.IsMet() && stats.GetScienceVictoryPoints() == 76 * 256 + 130,
          "activation applies the accumulated rate and refreshes the live requirement");
    Check(effect.Remove(stats) && effect.Remove(stats) && effect.Remove(stats) &&
          stats.GetScienceVictoryPointsPerTurn() == -65 && leaf.IsMet(), "silent removal");
    stats.DoTurnActivate();
    Check(!leaf.IsMet(), "a negative rate can cross back below the threshold");
    Check(effect.Initialize(INT32_MIN) && effect.Remove(stats) &&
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
    PlayerHasHighestRankInAnyVictory leaf(f.events);
    Check(leaf.Initialize(f.params) && !leaf.IsMet(), "ties and second place");
    second->value = 42;
    f.world.started.Emit(&f.minor);
    Check(leaf.IsMet(), "any turn, ignores teammate and accepts later victory");
    second->value = 41;
    leaf.OnGameTurnIncremented();
    Check(!leaf.IsMet(), "lost sole lead");
    own->value = 16777217;
    other->value = 16777216;
    Check(leaf.Test() == NotMet, "single precision tie");
    own->available = false;
    Check(leaf.Test() == Met, "unordered zero denominator comparison");
    f.host.victories.clear();
    Check(leaf.Test() == NotMet, "no victories");
    f.params.context.reset();
    Check(leaf.Initialize(f.params) && !leaf.IsMet(), "missing game");
}

void Threat() {
    Fixture f;
    PlayerIsCloseToVictory leaf(f.events);
    bool threat = false;
    f.events.major_threat = [&](int observer, int other) {
        Check(observer == 0 && other == 1, "observer and subject");
        return threat;
    };
    Check(leaf.Initialize(f.params) && !leaf.IsMet(), "supplied diplomatic judgment");
    threat = true;
    f.world.started.Emit(&f.b);
    Check(!leaf.IsMet() && leaf.Test() == Met, "target turn skipped");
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
        CheckVictory();
        CheckDefeat();
        CheckNotices();
        CheckTeamRequirements();
        CheckGlobalDefeat();
        CheckRoster();
        CheckDefaultDefeat();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>
// XP2 test 0x22467e0
void test_0x22467e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22467e0";
}
// XP2 test 0x2249850
void test_0x2249850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2249850";
}
// XP2 test 0x229f6b0
void test_0x229f6b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x229f6b0";
}
// XP2 test 0x22bbac0
void test_0x22bbac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22bbac0";
}
// XP2 test 0x22bbb10
void test_0x22bbb10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22bbb10";
}
// XP2 test 0x231b640
void test_0x231b640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231b640";
}
// XP2 test 0x2a349c0
void test_0x2a349c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a349c0";
}
// XP2 test 0x231b650
void test_0x231b650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231b650";
}
// XP2 test 0x2a349d0
void test_0x2a349d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a349d0";
}
// XP2 test 0x22bbb00
void test_0x22bbb00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22bbb00";
}
// XP2 test 0x295c6b0
void test_0x295c6b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x295c6b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>
// XP2 test 0x22477a0
void test_0x22477a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22477a0";
}
// XP2 test 0x22478d0
void test_0x22478d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22478d0";
}
// XP2 test 0x22a64f0
void test_0x22a64f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22a64f0";
}
// XP2 test 0x2317050
void test_0x2317050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2317050";
}
// XP2 test 0x23170a0
void test_0x23170a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23170a0";
}
// XP2 test 0x231f240
void test_0x231f240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231f240";
}
// XP2 test 0x206df00
void test_0x206df00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x206df00";
}
// XP2 test 0x231f250
void test_0x231f250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231f250";
}
// XP2 test 0x206df10
void test_0x206df10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x206df10";
}
// XP2 test 0x2321a40
void test_0x2321a40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2321a40";
}
// XP2 test 0x2317090
void test_0x2317090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2317090";
}
// XP2 test 0x295c8d0
void test_0x295c8d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x295c8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::VictoryManager::DefeatRequirement
// XP2 test 0x2a34a20
void test_0x2a34a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a34a20";
}
// XP2 test 0x2a34a60
void test_0x2a34a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a34a60";
}
// XP2 test 0x2a35400
void test_0x2a35400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a35400";
}
// XP2 test 0x2a358d0
void test_0x2a358d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a358d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::VictoryManager::VictoryRequirement
// XP2 test 0x2a34a90
void test_0x2a34a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a34a90";
}
// XP2 test 0x2a34ae0
void test_0x2a34ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a34ae0";
}
// XP2 test 0x2a356d0
void test_0x2a356d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a356d0";
}
// XP2 test 0x2a35940
void test_0x2a35940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a35940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameTurnMaxReached
// XP2 test 0x25105e0
void test_0x25105e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25105e0";
}
// XP2 test 0x237a9b0
void test_0x237a9b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237a9b0";
}
// XP2 test 0x237a720
void test_0x237a720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237a720";
}
// XP2 test 0x237a730
void test_0x237a730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237a730";
}
// XP2 test 0x237a740
void test_0x237a740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237a740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameVictoryEnabled
// XP2 test 0x24350c0
void test_0x24350c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24350c0";
}
// XP2 test 0x2510df0
void test_0x2510df0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2510df0";
}
// XP2 test 0x237a9f0
void test_0x237a9f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237a9f0";
}
// XP2 test 0x237aa00
void test_0x237aa00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237aa00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDefaultDefeat
// XP2 test 0x2519da0
void test_0x2519da0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2519da0";
}
// XP2 test 0x237d7f0
void test_0x237d7f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237d7f0";
}
// XP2 test 0x237d2d0
void test_0x237d2d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237d2d0";
}
// XP2 test 0x237d2e0
void test_0x237d2e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237d2e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamDiplomaticVictory
// XP2 test 0x2633ed0
void test_0x2633ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2633ed0";
}
// XP2 test 0x23f40d0
void test_0x23f40d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f40d0";
}
// XP2 test 0x23f3e40
void test_0x23f3e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f3e40";
}
// XP2 test 0x23f3e50
void test_0x23f3e50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f3e50";
}
// XP2 test 0x23f4230
void test_0x23f4230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f4230";
}
#endif // XP2 scaffold

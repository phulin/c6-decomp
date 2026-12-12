#include "c6/victory.hpp"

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
    bool met = true;
    bool war = true;
    std::string missing;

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
    Id GetLocalPlayer() const override { return 2; }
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
        Check(statement == 0x07ad627c && local_player == 2, "defeat session arguments");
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
    Check(!m.GetVictoryRequirements(42, 0) && !m.GetDefeatRequirements(99, 0), "no match");
    global->state = victory->state = 3;
    global->reads = victory->reads = 0;
    h.log.clear();
    m.CullRequirements();
    Check(global->reads == 2 && victory->reads == 2 && !global->callback && !victory->callback &&
          h.log == Log{"drop g-1/1", "drop t7/1"}, "two-pass cull in defeat then victory order");
    Check(!m.GetDefeatRequirements(1, none) && !m.GetVictoryRequirements(1, 7), "culled entries");
    m.Uninitialize();
    m.Uninitialize();
    Check(!m.IsInitialized() && !h.add && h.log == Log{"drop g-1/1", "drop t7/1",
          "unhook", "drop p0/0", "drop p1/0", "drop p3/0", "drop t7/0"}, "teardown ordering");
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
    loss->Fire();
    Check(h.log.empty(), "unmet loss ignored");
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
    m.RetirePlayer(1);
    Check(h.log == Log{"drop p1/0", "drop t7/0", "drop t7/1", "drop t3/1", "lost 1/0", "D 1/0"},
          "last teammate removed before multi-team pruning, no session for unmet observer");
    Check(m.GetWinningTeam() == none, "no automatic win on defeat");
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
    global->met = true;
    global->Fire();
    Check(h.log == Log{"drop t3/0", "drop t3/1", "drop t7/0", "drop t7/1",
                       "drop p2/0", "lost 2/1", "D 2/1", "drop p0/0", "lost 0/1", "D 0/1"},
          "global defeat snapshots major order after detaching victories");
    int current = 10, total = 20;
    Check(global->callback && m.GetDefeatRequirements(0, 3) &&
          !m.GetVictoryProgress(7, 0, current, total), "minor and global survive, no progress saved");
}
} // namespace

int main() {
    try {
        CheckSetup();
        CheckVictory();
        CheckDefeat();
        CheckGlobalDefeat();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#include "c6/game_components.hpp"
#include "c6/map_signal.hpp"
#include "c6/starting_grants.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace c6::components;
using c6::initialization::MakeHash;
using Log = std::vector<std::string>;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Recorder final : Component {
    Log& log;
    std::string name;
    Recorder(Log& log, std::string name) : log(log), name(name) { log.push_back("+" + name); }
    ~Recorder() override { log.push_back("-" + name); }
    void Initialize() override { log.push_back("init " + name); }
    void InitializePostLoad() override { log.push_back("load " + name); }
    void Uninitialize() override { log.push_back("end " + name); }
};

struct Parent : XP2Context {
    std::vector<Hash> groups;
    void RegisterComponents(Hash type) override {
        Context::RegisterComponents(type);
        XP2Context::RegisterComponents(type);
        groups.push_back(type);
    }
};

struct Fixture {
    Log log;
    std::vector<Group> groups;
    Parent parent;
    Resolve resolve = [&](Group kind, std::string_view name) -> Factory {
        groups.push_back(kind);
        return [&, text = std::string(name)] { return std::make_unique<Recorder>(log,text); };
    };
};

void registry_copies() {
    Fixture f;
    Game game(f.parent, f.resolve);
    auto& players = game.CreatePlayerManager();
    const auto make = f.resolve(Group::game, "copy");
    game.RegisterComponent("original", make);
    players.RegisterComponent("original", make);
    players.RegisterAIComponent("original", make);
    auto& rules = RuleManager::Get(game);
    rules.Register("original", make);
    rules.CreateRules();
    const auto verify = [&](auto& source) {
        const auto copy = source;
        source.name.clear();
        source.hash = 0;
        source.create = {};
        check(copy.hash == MakeHash("original") && copy.name == "original" && copy.create,
              "registration keeps a separate name and factory");
        auto product = copy.create();
        product->DoTurn();
        product->Update();
        check(f.log.back() == "+copy", "default turn and update leave the component alone");
    };
    verify(game.factories.front());
    verify(players.entries.front());
    verify(players.ai_entries.front());
    verify(rules.entries.front());
    {
        const RuleEntry copy = rules.entries.front();
        check(copy.instance && copy.instance == rules.entries.front().instance,
              "rule entry points at the existing instance");
    }
    f.log.clear();
    RuleManager::Set(game, &rules);
    check(&RuleManager::Get(game) == &rules && f.log.empty(), "same rules remain installed");
    auto* replacement = new RuleManager;
    RuleManager::Set(game, replacement);
    check(f.log == Log{"-copy"} && &RuleManager::Get(game) == replacement, "replacement releases old rules");
    RuleManager::Set(game, nullptr);
    RuleManager::Set(game, nullptr);
    check(!game.rules, "detached rule manager");
}

void rules() {
    UnitRules units;
    units.last_read_version = UINT32_MAX;
    units.Initialize();
    check(!units.last_read_version, "fresh unit rules clear the version");
    const auto version = [](auto rule) {
        rule.last_read_version = 42;
        rule.InitializePostLoad();
        check(rule.last_read_version == 42, "post-load preserves the version");
        rule.Initialize();
        check(!rule.last_read_version, "fresh rules clear the last read version");
    };
    version(EconomicRules{});
    version(DistrictRules{});
    version(ImprovementRules{});
    version(YieldRules{});

    Fixture f;
    Game game(f.parent, f.resolve);
    auto& builtin = RuleManager::Get(game);
    check(&builtin == game.rules.get() && !UnitRules::Get(builtin), "rule services belong to their game");
    for (auto* name : {"DISTRICTS", "ECONOMIC", "IMPROVEMENT", "UNITS", "YIELDS"})
        builtin.Register(name, {});
    builtin.CreateRules();
    check(DistrictRules::Get(builtin) && DistrictRules::Get(builtin) == builtin.GetRules(MakeHash("DISTRICTS")),
          "DISTRICTS rule instance");
    check(EconomicRules::Get(builtin) && EconomicRules::Get(builtin) == builtin.GetRules(MakeHash("ECONOMIC")),
          "ECONOMIC rule instance");
    check(ImprovementRules::Get(builtin) && ImprovementRules::Get(builtin) == builtin.GetRules(MakeHash("IMPROVEMENT")),
          "IMPROVEMENT rule instance");
    check(UnitRules::Get(builtin) && UnitRules::Get(builtin) == builtin.GetRules(MakeHash("UNITS")),
          "UNITS rule instance");
    check(YieldRules::Get(builtin) && YieldRules::Get(builtin) == builtin.GetRules(MakeHash("YIELDS")),
          "YIELDS rule instance");
    builtin.UninitializeRules();
    check(!UnitRules::Get(builtin), "cleared rule service");

    RuleManager rules;
    const auto make = [&](const char* name) { return f.resolve(Group::rule,name); };
    rules.Register(nullptr, {});
    rules.Register("A", make("old"));
    rules.Register("B", [] { return std::unique_ptr<Component>{}; });
    rules.Register("C", make("C"));
    rules.Register("A", make("A"));
    check(rules.entries.size() == 3 && !rules.GetRules(MakeHash("A")) &&
          !rules.GetRules(MakeHash("none")), "uncreated and unknown rules");
    rules.CreateRules();
    check(f.log == Log{"+A","+C"} && rules.GetRules(MakeHash("A")) == rules.entries[0].instance.get() &&
          !rules.GetRules(MakeHash("B")), "create in registration order including empty return");
    rules.InitializeRules();
    rules.InitializePostLoad();
    rules.UninitializeRules();
    check(f.log == Log{"+A","+C","init A","init C","load A","load C","end A","end C","-C","-A"} &&
          rules.entries.empty(), "forward callbacks and reverse destruction");
    f.log.clear();
    rules.Register("X", make("X"));
    rules.Register("Y", make("Y"));
    rules.Initialize();
    rules.Uninitialize();
    check(f.log == Log{"+X","+Y","init X","init Y","end X","end Y","-Y","-X"},
          "all factories before initialization");
}

void message_handles() {
    using c6::initialization::MessageHandle;
    struct Receiver final : c6::initialization::SignalReceiver {
        std::vector<std::uint64_t> removed;
        bool Unsubscribe(MessageHandle& handle) override {
            if (!handle.id) return false;
            removed.push_back(handle.clear());
            return true;
        }
    } receiver;
    MessageHandle empty;
    check(!empty.id && !empty.signal && !empty.Unsubscribe() && !empty.clear(), "empty handle");
    constexpr std::uint64_t key = 0x123456789abcdef0ull;
    {
        MessageHandle attached(key, &receiver);
        check(attached.id == key && attached.signal == &receiver, "full-width subscription ID");
        MessageHandle moved(std::move(attached));
        check(!attached.id && !attached.signal && !attached.Unsubscribe() && moved.id == key &&
              moved.signal == &receiver, "move construction transfers the pair");
        MessageHandle previous(23, &receiver);
        check(&(previous = std::move(moved)) == &previous && !moved.id && !moved.signal &&
              previous.id == key && previous.signal == &receiver && receiver.removed.empty(),
              "move assignment does not unsubscribe the overwritten pair");
        MessageHandle discarded(99, &receiver);
        check(discarded.clear() == 99 && !discarded.id && !discarded.signal &&
              !discarded.Unsubscribe(), "clear returns the key without dispatch");
        MessageHandle rejected(0, &receiver);
        check(!rejected.Unsubscribe() && rejected.signal == &receiver, "the receiver owns clearing");
        MessageHandle direct(31, &receiver);
        check(direct.Unsubscribe() && !direct.signal && !direct.Unsubscribe(), "unsubscribe once");
    }
    check(receiver.removed == std::vector<std::uint64_t>{31, key},
          "destruction invokes the receiver for the remaining subscription");
}

void game_container() {
    Log log;
    {
        GameComponents components;
        check(components.live.empty() && !components.GetComponentByName("missing"), "empty container");
        auto add = [&](const char* name, const char* tag) {
            components.AddComponent(std::make_unique<Recorder>(log, tag), name);
        };
        add(nullptr, "anonymous");
        add("A", "first");
        add("A", "second");
        const std::string prefix(255, 'x'), full = prefix + 'y';
        add(full.c_str(), "long");
        components.AddComponent(nullptr, "absent");
        add("absent", "shadowed");
        const auto& live = components.live;
        check(live.size() == 6 && !live[0].hash && live[0].name == "Unknown" &&
              components.GetComponentByName("Unknown") == live[0].instance.get() &&
              components.GetComponentByName("A") == live[1].instance.get() &&
              live[2].hash == MakeHash("A"), "append duplicates and find the first");
        check(!components.GetComponentByName(nullptr) && !components.GetComponentByName("a") &&
              !components.GetComponentByName("absent") && !components.GetComponentByName(full.c_str()) &&
              components.GetComponentByName(prefix.c_str()) == live[3].instance.get() &&
              live[3].hash == MakeHash(full.c_str()), "nulls, exact name and untruncated hash");
        components.live[1].name = std::string("A\0suffix", 8);
        check(components.GetComponentByName("A") == live[1].instance.get(),
              "native component name stops at the first NUL");
        log.clear();
    }
    check(log == Log{"-shadowed", "-long", "-second", "-first", "-anonymous"},
          "container releases owned components in reverse");
}

void player_lifetime() {
    CorePlayerComponent core;
    check(!core.parent && core.active, "standalone core starts active without a parent");
    c6::initialization::Player owner;
    owner.id = 7;
    {
        PlayerComponent component;
        check(!component.parent && component.active, "player component uses core defaults");
        component.parent = &owner;
        component.active = false;
    }
    check(owner.GetID() == 7, "component destruction leaves the borrowed parent alive");
    PlayerSlot slot;
    check(!slot.Get() && !slot.EditInstance() && !slot.Edit(), "no manager installed");
    Log log;
    auto* manager = new PlayerManager;
    check(!manager->allocated && manager->entries.empty() && manager->ai_entries.empty() &&
          !manager->roster.at(64).GetComponentCount(), "empty manager before initialization");
    slot.SetInstance(manager);
    check(slot.Get() == manager && slot.EditInstance() == manager && slot.Edit() == manager,
          "read and edit views share the installed manager");
    auto bind = [&](const char* name) {
        auto record = std::make_shared<Recorder>(log, name);
        return [record] { return std::unique_ptr<Component>{}; };
    };
    manager->RegisterComponent("A", bind("A"));
    manager->RegisterComponent("B", bind("B"));
    manager->RegisterAIComponent("C", bind("C"));
    manager->roster[0].AddComponent(std::make_unique<Recorder>(log, "live"));
    log.clear();
    slot.SetInstance(nullptr);
    check(!slot.Get() && log == Log{"-C", "-B", "-A", "-live"},
          "factory registries release in reverse order before owned player components");
}

void base() {
    Fixture f;
    Game game(f.parent,f.resolve);
    check(&game.EditParent() == &f.parent && &game.GetParent() == &f.parent, "parent views");
    game.RegisterComponents();
    auto& manager = game.CreatePlayerManager();
    check(manager.entries.empty() && manager.ai_entries.empty(), "base player manager");
    check(manager.RegisterComponent("a",{}) == 0 && manager.RegisterComponent("b",{}) == 1 &&
          manager.RegisterComponent("b",{}) == 1 && manager.RegisterAIComponent("a",{}) == 0 &&
          manager.RegisterAIComponent(nullptr,{}) == -1, "independent player tables");
    manager.CreateComponents();
    check(!manager.roster[0].GetComponentCount(), "player creation deferred");
    check(!game.players.HasInstance() && !game.players.GetInstance(), "base factory does not set the singleton");
    auto* installed = new PlayerManager;
    installed->RegisterComponent("one",{});
    game.players.SetInstance(installed);
    game.players.SetInstance(installed);
    check(game.players.HasInstance() && game.players.GetInstance() == installed && installed->entries.size() == 1,
          "setting same manager preserves storage");
    game.players.SetInstance(new PlayerManager);
    check(game.players.GetInstance()->entries.empty(), "new manager replaces old");
    game.players.SetInstance(nullptr);
    check(!game.players.HasInstance() && !game.players.GetInstance(), "player teardown");
    {
        Map registry(game);
        const auto& grid = registry.Geometry();
        check(!grid.GetGridWidth() && !grid.GetGridHeight() && !grid.GetPlotCount() &&
              !grid.IsWrapX() && !grid.IsWrapY() && grid.GetTopLatitude() == 90 &&
              grid.GetBottomLatitude() == -90 && grid.GetMapSize() == UINT32_MAX &&
              !grid.IsPlot(0u), "interface defaults before a grid exists");
        registry.RegisterBaseComponents();
        check(&registry.parent == &game && registry.entries.empty(), "interface has no stock bindings");
        registry.RegisterComponent("test", [&](Map&) { return std::make_unique<Recorder>(f.log,"test"); });
        registry.CreateComponents();
        std::stringstream buffer;
        registry.WriteComponents(buffer, [&](const Map& map, std::ostream& out) {
            check(&registry == &map, "writer receives live registry");
            out << map.entries[0].name;
        });
        registry.ReadComponents(buffer, [&](Map& map, std::istream& in) {
            std::string name;
            in >> name;
            check(&registry == &map && name == "test", "reader receives stream and live registry");
        });
    }
    check(f.log == Log{"+test","-test"}, "registry owns and releases components");
    {
        Map registry(game);
        for (const auto* name : {"X", "Y"}) {
            auto held = std::make_shared<Recorder>(f.log, std::string("factory ") + name);
            registry.RegisterComponent(name, [&, held, name](Map&) {
                return std::make_unique<Recorder>(f.log, name);
            });
        }
        registry.CreateComponents();
        f.log.clear();
    }
    check(f.log == Log{"-factory Y", "-factory X", "-Y", "-X"}, "map factories precede live entries");
    f.log.clear();
    auto map = game.CreateMap();
    map->RegisterComponents();
    check(&map->parent == &game && f.parent.groups == std::vector<Hash>{0xbd0269dd,0x9946ba81} &&
          map->entries.size() == 1 && map->entries[0].name == "Route", "base map registration");
    check(map->RegisterComponent("Route",[&](Map& receiver) {
              check(&receiver == map.get(), "map factory receiver");
              return std::make_unique<Recorder>(f.log,"new route");
          }) == 0 &&
          map->RegisterComponent(nullptr,{}) == -1, "replace map binding");
    map->CreateComponents();
    check(f.log == Log{"+new route"}, "map creation");
    game.UninitializeComponents();
    check(game.RegisterComponent(nullptr,{}) == -1 &&
          game.RegisterComponent("x",f.resolve(Group::game,"old")) == 0 &&
          game.RegisterComponent("y",f.resolve(Group::game,"y")) == 1 &&
          game.RegisterComponent("x",f.resolve(Group::game,"x")) == 0, "stable component indices");
    f.log.clear();
    game.CreateComponents();
    check(f.log == Log{"+GlobalParameters","+x","+y","+Route","+GlobalAi","+VictoryManager",
                       "+Analysis","+GameSummary"}, "startup order");
    check(game.GetComponentCount() == 2 && game.EditComponentByIndex(0) == game.live.front().instance.get() &&
          !game.EditComponentByIndex(2) && !game.EditComponentByIndex(UINT32_MAX), "live bounds");
    f.log.clear();
    game.UninitializeComponents();
    check(f.log == Log{"end y","end x"}, "reverse game shutdown");
}

void expansion() {
    Fixture f;
    XP2Game game(f.parent,f.resolve);
    game.RegisterComponents();
    game.RegisterComponents();
    check(game.factories.size() == 34 && game.factories[0].name == "UnitManager" &&
          game.factories[9].name == "Culture" && game.factories[25].name == "Techs" &&
          game.factories.back().name == "BoostManager" && game.rules->entries.size() == 20 &&
          game.rules->entries[7].name == "DISTRICTS" && game.rules->entries.back().name == "YIELDS" &&
          f.log.empty(), "XP2 registrations retain indices without construction");
    check(f.groups.size() == 108 && f.groups[33] == Group::game && f.groups[34] == Group::rule,
          "game registrations precede rules");
    auto& players = game.CreatePlayerManager();
    check(game.players.GetInstance() == &players && players.entries.size() == 3 &&
          players.entries[0].name == "Bonuses" && players.entries[1].name == "Governors" &&
          players.entries[2].name == "Congress" && players.ai_entries.size() == 1 &&
          players.ai_entries[0].name == "AIGovernors", "player registrations");
    game.resolve_map = [&](std::string_view name) {
        return [&, text = std::string(name)](Map& receiver) {
            check(&receiver.parent == &game, "map factory bound to game");
            return std::make_unique<Recorder>(f.log,text);
        };
    };
    auto map = game.CreateMap();
    check(dynamic_cast<XP2Map*>(map.get()) && &map->parent == &game, "XP2 map constructor");
    map->RegisterComponents();
    map->CreateComponents();
    check(f.log == Log{"+Route","+Feature","+River","+Terrain","+Territories","+TerritoryBuilder"},
          "XP2 map factories");
    f.log.clear();
    game.CreateComponents();
    check(game.GetComponentCount() == 34 && f.log[1] == "+UnitManager" &&
          f.log[34] == "+BoostManager" && f.log[35] == "+Route" && f.log[40] == "+TerritoryBuilder" &&
          f.log.back() == "+GameSummary", "XP2 creation through base game");
}
} // namespace

int main() {
    try {
        registry_copies();
        rules();
        message_handles();
        game_container();
        player_lifetime();
        base();
        expansion();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Player::Component::IInstance
// XP2 test 0x2a65390
void test_0x2a65390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a65390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::IInstance
// XP2 test 0x2b1c630
void test_0x2b1c630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b1c630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Manager
// XP2 test 0x2bec830
void test_0x2bec830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bec830";
}
// XP2 test 0x2bec250
void test_0x2bec250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bec250";
}
// XP2 test 0x2bec2a0
void test_0x2bec2a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bec2a0";
}
// XP2 test 0x2bec650
void test_0x2bec650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bec650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Manager::Entry
// XP2 test 0x2bec810
void test_0x2bec810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bec810";
}
// XP2 test 0x2becb40
void test_0x2becb40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2becb40";
}
// XP2 test 0x2bec7e0
void test_0x2bec7e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bec7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Yields::Instance
// XP2 test 0x2bf6ba0
void test_0x2bf6ba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf6ba0";
}
// XP2 test 0x2bf5a30
void test_0x2bf5a30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf5a30";
}
// XP2 test 0x2bf5a00
void test_0x2bf5a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf5a00";
}
// XP2 test 0x2bf5a20
void test_0x2bf5a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf5a20";
}
// XP2 test 0x2bf6bc0
void test_0x2bf6bc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf6bc0";
}
// XP2 test 0x2bf5aa0
void test_0x2bf5aa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf5aa0";
}
// XP2 test 0x2bf5a60
void test_0x2bf5a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf5a60";
}
// XP2 test 0x2bf5a70
void test_0x2bf5a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf5a70";
}
// XP2 test 0x2bf6880
void test_0x2bf6880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf6880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::XP2::Context::Instance
// XP2 test 0x2d76b50
void test_0x2d76b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d76b50";
}
// XP2 test 0x2d769b0
void test_0x2d769b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d769b0";
}
// XP2 test 0x2d76ad0
void test_0x2d76ad0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d76ad0";
}
// XP2 test 0x2d76ae0
void test_0x2d76ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d76ae0";
}
// XP2 test 0x2d76af0
void test_0x2d76af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d76af0";
}
// XP2 test 0x2d769d0
void test_0x2d769d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d769d0";
}
// XP2 test 0x2d76a50
void test_0x2d76a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d76a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::XP2::Game::Instance
// XP2 test 0x2d787c0
void test_0x2d787c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d787c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::XP2::Map::Instance
// XP2 test 0x2d7b7c0
void test_0x2d7b7c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d7b7c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Districts::Instance
// XP2 test 0x2be2d50
void test_0x2be2d50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2d50";
}
// XP2 test 0x2be2c50
void test_0x2be2c50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2c50";
}
// XP2 test 0x2be2c20
void test_0x2be2c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2c20";
}
// XP2 test 0x2be2c40
void test_0x2be2c40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2c40";
}
// XP2 test 0x2be2d70
void test_0x2be2d70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2d70";
}
// XP2 test 0x2be2cc0
void test_0x2be2cc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2cc0";
}
// XP2 test 0x2be2c80
void test_0x2be2c80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2c80";
}
// XP2 test 0x2be2c90
void test_0x2be2c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2c90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Economic::Instance
// XP2 test 0x2be5c70
void test_0x2be5c70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be5c70";
}
// XP2 test 0x2be2e10
void test_0x2be2e10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2e10";
}
// XP2 test 0x2be2de0
void test_0x2be2de0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2de0";
}
// XP2 test 0x2be2e00
void test_0x2be2e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2e00";
}
// XP2 test 0x2be5c90
void test_0x2be5c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be5c90";
}
// XP2 test 0x2be2e70
void test_0x2be2e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2e70";
}
// XP2 test 0x2be2e30
void test_0x2be2e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2e30";
}
// XP2 test 0x2be2e40
void test_0x2be2e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2e40";
}
// XP2 test 0x2be36f0
void test_0x2be36f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be36f0";
}
// XP2 test 0x2be3930
void test_0x2be3930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be3930";
}
// XP2 test 0x2be52f0
void test_0x2be52f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be52f0";
}
// XP2 test 0x2be5300
void test_0x2be5300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be5300";
}
// XP2 test 0x2be5350
void test_0x2be5350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be5350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Economic::Shared::Instance
// XP2 test 0x26ad940
void test_0x26ad940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ad940";
}
// XP2 test 0x26ad9e0
void test_0x26ad9e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ad9e0";
}
// XP2 test 0x26ada80
void test_0x26ada80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ada80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Improvements::Instance
// XP2 test 0x2bec190
void test_0x2bec190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bec190";
}
// XP2 test 0x2bea8f0
void test_0x2bea8f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bea8f0";
}
// XP2 test 0x2bea8c0
void test_0x2bea8c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bea8c0";
}
// XP2 test 0x2bea8e0
void test_0x2bea8e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bea8e0";
}
// XP2 test 0x2bec1b0
void test_0x2bec1b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bec1b0";
}
// XP2 test 0x2bea960
void test_0x2bea960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bea960";
}
// XP2 test 0x2bea920
void test_0x2bea920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bea920";
}
// XP2 test 0x2bea930
void test_0x2bea930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bea930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Units::Instance
// XP2 test 0x2bf56c0
void test_0x2bf56c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf56c0";
}
// XP2 test 0x2bf3fe0
void test_0x2bf3fe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf3fe0";
}
// XP2 test 0x2bf3fb0
void test_0x2bf3fb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf3fb0";
}
// XP2 test 0x2bf3fd0
void test_0x2bf3fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf3fd0";
}
// XP2 test 0x2bf56e0
void test_0x2bf56e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf56e0";
}
// XP2 test 0x2bf4040
void test_0x2bf4040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf4040";
}
// XP2 test 0x2bf4050
void test_0x2bf4050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf4050";
}
// XP2 test 0x2bf4010
void test_0x2bf4010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf4010";
}
// XP2 test 0x2bf4020
void test_0x2bf4020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf4020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Units::Shared::Instance
// XP2 test 0x26ae910
void test_0x26ae910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26ae910";
}
#endif // XP2 scaffold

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
    check(!manager.entries.front().instance, "player creation deferred");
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
          game.factories.back().name == "BoostManager" && game.rules.entries.size() == 20 &&
          game.rules.entries[7].name == "DISTRICTS" && game.rules.entries.back().name == "YIELDS" &&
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

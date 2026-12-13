#include "c6/capabilities.hpp"
#include "c6/game_components.hpp"
#include "c6/heroes.hpp"
#include "c6/starting_grants.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace {

using namespace c6::capabilities;
using c6::initialization::Configuration;

constexpr Hash heroes = 0x82ef2304, economic = 0x10c40410, gold = 0x798f719c;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void context_access() {
    c6::components::XP2Context a, b;
    auto& live = Manager::Edit(&a);
    live.Initialize(Rules{{heroes}});
    check(&Manager::Get(&a) == &live && &Get(&a) == &live && Get(&a).HasCapability(heroes) &&
          !Get(&b).HasCapability(heroes), "context owns a distinct live manager");
    auto& writable = Manager::Edit(nullptr);
    writable.Initialize(Rules{{economic}});
    check(&Manager::Edit(nullptr) == &writable && writable.HasCapability(economic) &&
          &Get(nullptr) == &Manager::Get(nullptr) && &Get(nullptr) != &writable &&
          !Get(nullptr).HasCapability(economic), "separate read and edit fallback statics");
    writable.Initialize(nullptr);
}

void allowances() {
    PlayerAllowances values;
    check(values == PlayerAllowances{} && values.Get(0) == 0, "empty allowance row");
    values.ClearTo(65, 1);
    values.Set(64, 2);
    values.Set(-1, 9);
    values.Set(65, 7);
    check(values.Get(-1) == 0 && values.Get(0) == 1 && values.Get(64) == 2 &&
          values.Get(65) == 0, "bounded allowance writes and reads");
    const PlayerAllowances copy{values};
    check(values == copy, "deep copy");
    values.Set(0, -3);
    check(values != copy && copy.Get(0) == 1 && values.Get(0) == -3, "independent storage");
    values.ClearTo(64, 1);
    check(values != copy && values.Get(0) == 1 && !values.Get(64), "replace length and values");
    values.ClearTo(0, 3);
    check(values == PlayerAllowances{}, "zero length");

    Manager manager;
    const auto* first = manager.GetSharedAllowance(copy);
    check(first != &copy && *first == copy, "manager owns a copy");
    const auto* second = manager.GetSharedAllowance(values);
    check(second != first, "distinct row");
    values.ClearTo(65, 1);
    check(manager.GetSharedAllowance(values) != first, "trailing value matters");
    values.Set(64, 2);
    check(manager.GetSharedAllowance(values) == first && first->Get(64) == 2 &&
          manager.GetSharedAllowance(PlayerAllowances{}) == second, "shares all equal rows");
}

void instances() {
    Instance high{heroes}, low{economic};
    check(high.GetType() == heroes && high.GetAllowance(-1) == 1, "unbound instance");
    PlayerAllowances row;
    row.ClearTo(2, 0);
    high.SetAllowances(&row);
    row.Set(1, 2);
    check(high.GetAllowance(1) == 2 && high.GetAllowance(2) == 0, "instance reads live row");
    high.SetAllowances(nullptr);
    check(high.GetAllowance(2) == 1, "detach");
    InstanceComparator less;
    check(low < high && !(high < low) && !(low < low), "unsigned sort order");
    check(less(low, heroes) && !less(high, economic) && !less(high, heroes), "hash order");
    check(less(low, high) && !less(high, low) && !less(high, high), "instance order");
}

void rules() {
    const Rules input{.hashes={heroes, gold, economic, 0u, 0xffffffffu}, .count=8};
    Manager manager{&input};
    check(manager.HasCapability(gold) && manager.HasCapability(0u) &&
          manager.HasCapability(0xffffffffu) && !manager.HasCapability(gold+1), "joined hashes");
    check(manager.HasCapability("CAPABILITY_MONOPOLIES") && manager.HasCapability("") &&
          !manager.HasCapability(nullptr) && !manager.HasCapability("capability_gold"), "names");
    check(manager.GetAllowance(-1, "CAPABILITY_HEROES") == 1 &&
          manager.GetAllowance(0, gold+1) == 0, "no engine utility");
    int calls = 0;
    manager.engine = [&](Int player, Hash hash) {
        check(player == -1 && hash == heroes, "forward missing hash and player unchanged");
        return ++calls;
    };
    manager.Initialize(Rules{.hashes={gold}, .count=0});
    check(manager.HasCapability(gold) && !manager.HasCapability(heroes) &&
          manager.GetAllowance(3, gold) == 1 && manager.GetAllowance(-1, nullptr) == 0 &&
          !calls, "zero count is only a reservation hint, null name skips engine");
    check(manager.GetAllowance(-1, "CAPABILITY_HEROES") == 1 &&
          manager.GetAllowance(-1, heroes) == 2 && !manager.HasCapability(heroes),
          "unknown hashes query the utility each time without registering");
    manager.Initialize(Rules{.hashes={gold}, .count=std::nullopt});
    check(!manager.HasCapability(gold), "missing count row");
    manager.Initialize(Rules{.hashes={gold}, .rows_available=false});
    check(!manager.HasCapability(gold), "missing join statement");
    manager.Initialize(&input);
    check(manager.HasCapability(heroes), "reload");
    manager.Initialize(nullptr);
    check(!manager.HasCapability(heroes), "null database clears rules");
}

void participants() {
    Configuration config;
    config.slots[63].SetAsAI();
    config.slots[3].SetAsHuman();
    config.slots[1].alive = true;
    config.slots[1].status = 0;
    Manager manager;
    manager.Initialize(Rules{.hashes={heroes, economic, economic}});
    manager.Initialize(config);
    check(manager.GetAllowance(65, heroes) == 1, "absent utility leaves instances unbound");

    using Calls = std::vector<std::pair<Int, Hash>>;
    Calls calls;
    manager.engine = [&](Int player, Hash type) {
        calls.emplace_back(player, type);
        if (type == heroes) {
            check(manager.GetAllowance(3, economic) == 0, "prior capability cached before next");
            return 2;
        }
        return static_cast<Int>(calls.size() - 1);
    };
    manager.IntializePlayerAllowances(config);
    check(calls == Calls{{3, economic}, {63, economic}, {3, economic}, {63, economic},
                         {3, heroes}, {63, heroes}}, "sorted capabilities including duplicate rows");
    check(manager.HasCapability(economic) && manager.GetAllowance(3, economic) == 0 &&
          manager.GetAllowance(63, economic) == 1, "first matching row wins even when denied");
    check(manager.GetAllowance(3, "CAPABILITY_HEROES") == 2 &&
          manager.GetAllowance(63, heroes) == 2 && manager.GetAllowance(1, heroes) == 1 &&
          manager.GetAllowance(64, heroes) == 1 && manager.GetAllowance(65, heroes) == 0 &&
          manager.GetAllowance(-1, heroes) == 0 && calls.size() == 6, "cached bounds and defaults");
    manager.engine = {};
    manager.Initialize(config);
    check(manager.GetAllowance(3, heroes) == 2, "missing utility preserves existing cache");
    config.slots[3].status = config.slots[63].status = 2;
    manager.engine = [](Int, Hash) -> Int { throw std::runtime_error("unexpected participant"); };
    manager.Initialize(config);
    check(manager.GetAllowance(3, heroes) == 1 && manager.GetAllowance(65, heroes) == 0,
          "empty participant list still binds all 65 entries");
    manager.Initialize(Rules{.hashes={heroes}});
    check(manager.GetAllowance(65, heroes) == 1, "rules reload forgets player rows");
}

void multiplayer() {
    Configuration config;
    config.slots[0].SetAsHuman();
    config.slots[1].SetAsAI();
    Manager manager;
    manager.Initialize(Rules{.hashes={heroes}});
    manager.engine = [](Int player, Hash) { return player == 0 ? 2 : 0; };
    c6::identity::Context context;
    c6::heroes::Manager consumer{context};
    consumer.local = 0;
    for (Hash mode : {0xe9685ee7u, 0x0c67cee3u, 0u}) {
        config.game_mode = mode;
        manager.Initialize(config);
        consumer.enabled = manager.HasCapability(heroes);
        consumer.multiplayer = config.IsAnyMultiplayer();
        for (Int id : {0, 1}) {
            if (config.slots[id].IsHuman()) consumer.human.insert(id);
            consumer.allowances[id] = manager.GetAllowance(id, heroes);
        }
        check(consumer.allowances.at(0) == 2 && consumer.allowances.at(1) == 0,
              "mode does not filter raw player allowances");
        const bool multiplayer = mode != 0xe9685ee7u;
        check(consumer.IsAllowedToUse(0) == multiplayer && consumer.IsAllowedToUse(1) == multiplayer,
              "multiplayer consumer accepts 2 for human and exempts AI");
    }
}

void archived() {
    std::cin.exceptions(std::ios::badbit | std::ios::failbit);
    Rules rules;
    std::size_t rows;
    std::cin >> *rules.count >> rows;
    rules.hashes.resize(rows);
    std::vector<std::string> names(rows);
    for (std::size_t i = 0; i < rows; ++i) std::cin >> rules.hashes[i] >> names[i];
    Manager manager{&rules};
    Configuration config;
    config.slots[0].SetAsHuman();
    std::vector<Hash> calls;
    manager.engine = [&](Int, Hash type) {
        calls.push_back(type);
        return 1;
    };
    manager.Initialize(config);
    for (std::size_t i = 0; i < rows; ++i) {
        check(c6::initialization::MakeHash(names[i].c_str()) == rules.hashes[i] &&
              manager.HasCapability(names[i].c_str()) && manager.HasCapability(rules.hashes[i]),
              "missing archived capability");
    }
    std::sort(rules.hashes.begin(), rules.hashes.end());
    check(calls == rules.hashes && rows == 97, "archived query order");
    check(manager.HasCapability("CAPABILITY_WORLD_CONGRESS") &&
          manager.HasCapability("CAPABILITY_RANDOM_EVENTS") &&
          manager.HasCapability("CAPABILITY_WORLD_CLIMATE") && manager.HasCapability(gold) &&
          !manager.HasCapability(heroes) && !manager.HasCapability(economic), "stock mode gates");
}

} // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 2 && std::string_view(argv[1]) == "--archive") {
            archived();
            return 0;
        }
        check(argc == 1, "unexpected arguments");
        context_access();
        allowances();
        instances();
        rules();
        participants();
        multiplayer();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Game::Capabilities::Manager
// XP2 test 0x290deb0
void test_0x290deb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290deb0";
}
// XP2 test 0x29658e0
void test_0x29658e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29658e0";
}
// XP2 test 0x29658f0
void test_0x29658f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29658f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Capabilities::PlayerAllowances
// XP2 test 0x290df70
void test_0x290df70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x290df70";
}
#endif // XP2 scaffold

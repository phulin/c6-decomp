#include "c6/game_effects_instance.hpp"
#include "c6/starting_grants.hpp"

#include <stdexcept>

namespace {
using namespace c6::modifiers;
void check(bool value, const char* name) {
    if (!value) throw std::runtime_error(name);
}
}

int main() {
    using c6::initialization::MakeHash;
    ObjectPool pool;
    auto object = std::make_shared<ModifierObject>(1);
    pool.Append(object);
    EffectBindings bindings;
    std::vector<int> trace;
    auto first = [&] { trace.push_back(1); return c6::requirements::Leaf{}; };
    auto second = [&] { trace.push_back(2); return c6::requirements::Leaf{}; };
    auto set = [&] { trace.push_back(3); return Set{}; };
    bindings.requirements.leaves = {{"A", {first}}, {"A", {second}}};
    bindings.requirements.sets = {{"A", set}};
    bindings.bind_events = [&](auto&) { trace.push_back(4); };
    bindings.initialize_logging = [&] { trace.push_back(5); };
    bindings.before_load = [&](Validation& check_state) {
        check(pool.GetObjects().empty() && &check_state.owner.GetTextProvider().owner == &check_state.owner,
              "clear before validation");
        trace.push_back(6);
    };
    bindings.loaders.modifiers = [&](ModifierSystem& system) {
        check(system.GetLibrary().owner_type == MakeHash("COLLECTION_OWNER"), "library initialized");
        trace.push_back(7);
    };
    bindings.loaders.requirements = [&](auto&) { trace.push_back(8); };
    bindings.loaders.sets = [&](auto&) { trace.push_back(9); };
    bindings.after_load = [&](auto&) { trace.push_back(10); };
    Instance game(pool, std::move(bindings));
    check(trace == std::vector<int>{4, 5, 6, 7, 8, 9, 10}, "initialization order");
    const auto& view = game;
    check(&game.GetModifierSystem() == &view.GetModifierSystem(), "ModifierSystem identity");
    check(&game.GetRequirementSystem() == &view.GetRequirementSystem(), "RequirementSystem identity");
    check(&game.GetGameEventHandler() == &view.GetGameEventHandler(), "GameEventHandler identity");
    check(&game.GetMetaDataProvider() == &view.GetMetaDataProvider(), "MetaDataProvider identity");
    check(&game.GetTextProvider() == &view.GetTextProvider(), "TextProvider identity");
    check(&game.GetDatabaseUtility() == &view.GetDatabaseUtility(), "DatabaseUtility identity");
    check(&game.GetCombatProposals() == &view.GetCombatProposals(), "CombatProposals identity");
    check(&game.GetPlotYields() == &view.GetPlotYields(), "PlotYields identity");
    check(&game.GetTextProvider().owner == &game && &game.GetMetaDataProvider().owner == &game &&
          &game.GetDatabaseUtility().modifiers == &game.GetModifierSystem() &&
          &game.GetDatabaseUtility().requirements == &game.GetRequirementSystem() &&
          game.GetPlotYields().system == &game.GetModifierSystem() &&
          game.GetCombatProposals().GetCollection().empty(), "service owners");
    auto& requirements = game.GetRequirementSystem();
    const auto a = MakeHash("A");
    requirements.leaf_types[a] = {second};
    requirements.set_types[a] = {};
    requirements.leaf_types[7] = {second};
    requirements.set_types[7] = set;
    trace.clear();
    requirements.GetRequirementFactoryByType(a)->create();
    (*requirements.GetRequirementSetFactoryByType(a))();
    check(trace == std::vector<int>{1, 3}, "first static registration wins");
    check(requirements.GetRequirementFactoryByType(7) == &requirements.leaf_types.at(7) &&
          requirements.GetRequirementSetFactoryByType(7) == &requirements.set_types.at(7) &&
          !requirements.GetRequirementFactoryByType(8) &&
          !requirements.GetRequirementSetFactoryByType(8), "dynamic fallback and misses");
    trace.clear();
    pool.Append(object);
    game.Initialize();
    check(trace == std::vector<int>{5, 6, 7, 8, 9, 10}, "reinitialize with active registry");
    trace.clear();
    game.GetDatabaseUtility().Initialize({{}, [&](auto&) { trace.push_back(8); }, {}});
    check(trace == std::vector<int>{8}, "optional catalog hooks");
}


#if 0 // XP2 scaffold
// GameEffects::Instance
// XP2 test 0x23284e0
void test_0x23284e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23284e0";
}
// XP2 test 0x2329200
void test_0x2329200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2329200";
}
// XP2 test 0x2329210
void test_0x2329210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2329210";
}
#endif // XP2 scaffold

#include "c6/configuration_map.hpp"
#include "c6/starting_grants.hpp"

#include <stdexcept>

namespace {
using namespace c6::initialization;
using c6::plot_yield::PropertyMap;
void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void binding() {
    MapConfiguration map;
    map.Reset();
    PropertyMap parent;
    parent[1].Set(77);
    map.Initialize(parent);
    auto& values = *parent.at(MakeHash("MAP_ROOT")).entries;
    check(&map.GetValues() == &values && values.size() == 1 && map.GetMapSize() == 0 &&
          !map.GetRandomSeed() && !map.GetMapWorldWrap(), "create nested map and signed default");
    map.SetMapWorldWrap(true);
    map.SetMapSize(-8);
    check(values.at(MakeHash("MAP_WRAP_ON")).type == 1 &&
          values.at(MakeHash("MAP_SIZE")).AsInt() == -8, "map property setters");
    values[MakeHash("RANDOM_SEED")].Set(0xf2345678u);
    values[MakeHash("MAP_WRAP_ON")].Set(256);
    map.BindEntries();
    check(map.GetMapSize() == -8 && map.GetRandomSeed() == 0xf2345678u && map.GetMapWorldWrap(),
          "default preserves decoded size and seed bits");
    MapConfiguration alias;
    alias.Initialize(parent);
    check(&alias.GetValues() == &values && alias.GetMapSize() == -8, "reuse existing MAP_ROOT");
    struct Game {
        const MapConfiguration& view;
        const MapConfiguration& GetMapConfiguration() const { return view; }
    };
    check(&map_configuration::GetInstance(Game{alias}) == &alias, "current game configuration");
    alias.Reset();
    check(values.size() == 1 && !map.GetMapSize() && !map.GetRandomSeed() &&
          parent.at(1).AsInt() == 77, "reset clears only the child and restores the default");
}

void scripts() {
    PropertyMap parent;
    MapConfiguration map;
    map.Initialize(parent);
    wchar_t output[260]{L'!'};
    check(!map.HasScript() && !map.GetScript(output, 260) && output[0] == L'!' &&
          !map.IsWorldBuilder(), "absent script leaves destination alone");
    map.SetWorldBuilder(true);
    check(map.IsWorldBuilder(), "explicit builder without script");
    map.SetWorldBuilder(false);
    auto& script = map.EditValues()[MakeHash("MAP_SCRIPT")];
    script.Set(3);
    check(!map.HasScript() && !map.GetScript(output, 260), "reject scalar");
    script.SetValue(1, 2, std::string("x", 2), 0);
    check(!map.HasScript(), "reject non-string array");
    script.type = 5;
    script.SetValue(1, 0, {}, 0);
    check(!map.HasScript(), "zero elements");
    map.SetScript("Maps/Île.CiV6MaP");
    check(map.HasScript() && map.GetScript(output, 260) && std::wstring_view(output) == L"Maps/Île.CiV6MaP"
          && map.IsWorldBuilder(), "UTF-8 and case insensitive extension");
    map.SetScript("test.Civ6Map.lua");
    check(!map.IsWorldBuilder(), "only the final extension counts");
    map.SetScript("");
    check(!map.HasScript() && !map.GetScript(output, 260), "empty script clears the old path");
    map.SetScript(nullptr);
    check(!map.HasScript(), "null script");
    const char16_t wide[] = u"北🌊.Civ6Map";
    script.type = 6;
    script.SetValue(2, std::size(wide), {reinterpret_cast<const char*>(wide), sizeof(wide)}, 0);
    check(map.HasScript() && map.GetScript(output, 260) && std::wstring_view(output) == L"北🌊.Civ6Map"
          && map.IsWorldBuilder(), "UTF-16 including surrogate pairs");
    check(map.GetScript(output, 0) && *output == L'北', "zero capacity does not change success");
    check(map.GetScript(output, 3) && std::wstring_view(output) == L"北🌊" && map.GetScript(nullptr, 10),
          "copy status is ignored and a short buffer is terminated");
}
} // namespace

int main() {
    binding();
    scripts();
}

#if 0 // XP2 scaffold
// GameCore::Configuration::Map::Instance
// XP2 test 0x28ea3e0
void test_0x28ea3e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28ea3e0";
}
// XP2 test 0x28ea460
void test_0x28ea460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28ea460";
}
// XP2 test 0x28ea600
void test_0x28ea600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28ea600";
}
// XP2 test 0x28ea6c0
void test_0x28ea6c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28ea6c0";
}
// XP2 test 0x28ea700
void test_0x28ea700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28ea700";
}
// XP2 test 0x28ea7c0
void test_0x28ea7c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28ea7c0";
}
// XP2 test 0x28ea820
void test_0x28ea820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28ea820";
}
#endif // XP2 scaffold

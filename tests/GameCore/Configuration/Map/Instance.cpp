#include "GameCore/Configuration/Map/Instance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"

#include <stdexcept>

namespace {
using namespace Simulation::Initialization;
using GameCore::Utilities::MakeHash;
using Simulation::PlotYield::PropertyMap;
void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void binding() {
    GameCore::Configuration::Map::Instance map;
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
    GameCore::Configuration::Map::Instance alias;
    alias.Initialize(parent);
    check(&alias.GetValues() == &values && alias.GetMapSize() == -8, "reuse existing MAP_ROOT");
    GameCore::Configuration::Game::Instance game;
    check(&MapConfiguration::GetInstance(game) == &game.EditMapConfiguration(),
          "current game configuration");
    alias.Reset();
    check(values.size() == 1 && !map.GetMapSize() && !map.GetRandomSeed() &&
          parent.at(1).AsInt() == 77, "reset clears only the child and restores the default");
}

void scripts() {
    PropertyMap parent;
    GameCore::Configuration::Map::Instance map;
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
    map.SetScript(static_cast<const char*>(nullptr));
    check(!map.HasScript(), "null script");
    const char16_t wide[] = u"北🌊.Civ6Map";
    auto& path = map.EditValues()[MakeHash("MAP_IMPORT_FILENAME")];
    path.type = 6;
    path.SetBorrowedBuffer(wide, 2, std::size(wide));
    char filename[64]{};
    check(map.GetMapImportFilename(filename, sizeof(filename)) &&
          std::string_view(filename) == "北🌊.Civ6Map", "borrowed UTF-16 import path");
    script.type = 6;
    script.SetValue(2, std::size(wide), {reinterpret_cast<const char*>(wide), sizeof(wide)}, 0);
    check(map.HasScript() && map.GetScript(output, 260) && std::wstring_view(output) == L"北🌊.Civ6Map"
          && map.IsWorldBuilder(), "UTF-16 including surrogate pairs");
    check(map.GetScript(output, 0) && *output == L'北', "zero capacity does not change success");
    check(map.GetScript(output, 3) && std::wstring_view(output) == L"北🌊" && map.GetScript(static_cast<wchar_t*>(nullptr), 10),
          "copy status is ignored and a short buffer is terminated");
}
} // namespace

int main() {
    binding();
    scripts();
}

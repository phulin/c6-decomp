// The parts of the map scripts that need no game. tools/maptrace compares
// whole maps with the Lua script in the stock engine.

#include "Host/Scripting/Maps/HavokScript.hpp"
#include "Host/Scripting/Maps/Pangaea.hpp"

#include <cassert>
#include <utility>
#include <vector>

using namespace Host::Scripting::Maps;

namespace {

void SortsLikeHavokScript() {
    std::vector<int> values;
    for (int i = 0; i < 200; ++i) values.push_back(i * 73 % 101);
    Sort(values, [](int a, int b) { return a < b; });
    for (std::size_t i = 1; i < values.size(); ++i) assert(values[i - 1] <= values[i]);

    std::vector<int> empty;
    Sort(empty, [](int a, int b) { return a < b; });
    assert(empty.empty());

    // Not stable: equal scores change places, which decides placement.
    std::vector<std::pair<int, int>> tied;
    for (int i = 0; i < 6; ++i) tied.emplace_back(1, i);
    Sort(tied, [](const auto& a, const auto& b) { return a.first > b.first; });
    std::vector<int> order;
    for (const auto& entry : tied) order.push_back(entry.second);
    assert((order != std::vector<int>{0, 1, 2, 3, 4, 5}));

    // A comparison that is always true runs off the end, which raises.
    bool raised = false;
    try {
        std::vector<int> bad(10);
        Sort(bad, [](int, int) { return true; });
    } catch (const ScriptError&) {
        raised = true;
    }
    assert(raised);
}

void ListsIntegerKeysInTableOrder() {
    const auto order = [](const std::vector<int>& inserted) {
        IntegerKeys keys;
        for (const int key : inserted) keys.Insert(key);
        return keys.InOrder();
    };
    assert(order({}).empty());
    // Dense keys sit in the array part.
    assert((order({1, 2, 3, 4}) == std::vector<int>{1, 2, 3, 4}));
    // Sparse keys come in slot order, their value modulo the slot count.
    assert((order({41, 30}) == std::vector<int>{30, 41}));
    assert((order({30, 41}) == std::vector<int>{30, 41}));
    // A repeated key appears once.
    assert((order({30, 30}) == std::vector<int>{30}));
    std::vector<int> many;
    for (int i = 0; i < 50; ++i) many.push_back(1000 + i * 37);
    assert(order(many).size() == many.size());
}

void RecognizesTheScript() {
    assert(IsPangaea(L"Pangaea.lua"));
    assert(IsPangaea(L"/game/DLC/Expansion2/Maps/Pangaea.lua"));
    assert(IsPangaea(L"Maps\\Pangaea.lua"));
    assert(!IsPangaea(L"SetDefaultAssignedStartingPlots.lua"));
    assert(!IsPangaea(L"NotPangaea.lua"));
    assert(!IsPangaea(L"Pangaea.lua/Other.lua"));
    assert(!IsPangaea(L""));
    assert(!IsPangaea(nullptr));
}

} // namespace

int main() {
    SortsLikeHavokScript();
    ListsIntegerKeysInTableOrder();
    RecognizesTheScript();
}

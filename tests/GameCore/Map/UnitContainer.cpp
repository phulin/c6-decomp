#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/IInstance.hpp"

#include <array>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace GameCore::Map;
using GameCore::PlotCoord;
const ComponentID a{PlayerTypes(0), 0x10000, ComponentID::UNIT};
const ComponentID b{PlayerTypes(1), 0x10000, ComponentID::UNIT};
const ComponentID c{PlayerTypes(0), 0x10000, ComponentID::DISTRICT};
constexpr PlotCoord p{2, 1};
constexpr unsigned high = 0x80000001u;

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

void components() {
    ComponentIDFixedVector v;
    const auto& read = v;
    check(v.empty() && !v.Find(a) && !read.Find(b), "new vector");
    v.Add(b);
    v.Add(a);
    v.Add(b);
    v.Add(c);
    check(v.Find(b) == v.begin() && read.Find(c) == v.begin() + 2 &&
          std::ranges::equal(v, std::array{b, a, c}), "full component identity and stable insertion");
    v.push_back(b);
    check(v.Remove(b) && std::ranges::equal(v, std::array{a, c, b}) &&
          !v.Remove({PlayerTypes(0), 0x20000, ComponentID::UNIT}), "erase only the first exact match");
    const auto* local = v.data();
    for (unsigned i = 0; i < 5; ++i) v.Add({PlayerTypes(0), i, ComponentID::UNIT});
    check(v.size() == 8 && v.data() == local, "eight inline components");
    v.push_back(v.front());
    ComponentIDFixedVector copy(v), assigned;
    assigned.Add(c);
    check(v.data() != local && v.back() == a && &(assigned = v) == &assigned &&
          copy.data() != v.data() && assigned.data() != v.data() && std::ranges::equal(assigned, copy),
          "growth and independent vector copies");
    v.Remove(a);
    copy = v;
    check(copy.size() == 8 && std::ranges::equal(copy, v), "shrink live component range");
    copy = assigned;
    check(copy.size() == 9 && copy.front() == a && assigned.front() == a, "owned overflow blocks");
}

void cells() {
    ComponentIDFixedVectorAllocator pool;
    SparseComponentIDGrid empty, wrapped(65536, 65536, &pool), zero(0, 7, &pool);
    check(!empty.GetWidth() && !empty.GetHeight() && !empty.GetGridSize() && !empty.GetAllocationCount() &&
          !empty.Get(0) && !empty.Add(0, 0) && !wrapped.GetGridSize() && !wrapped.Add(a, 0) &&
          !zero.GetGridSize() && zero.GetHeight() == 7, "zero dimensions and 32-bit grid product");
    SparseComponentIDGrid grid(3, 2, &pool);
    check(grid.GetGridSize() == 6 && !grid.Get(5) && !grid.Add(a, 6) && !grid.Add(-1, 0) &&
          !grid.Remove(a, -1, 0) && !grid.Contains(a, 0, 2), "flat index bounds");
    check(grid.Add(a, 5) && grid.Add(a, 2, 1) && grid.Add(b, 2, 1) && grid.GetAllocationCount() == 1 &&
          grid.Get(2, 1) == grid.Get(5) && grid.Get(5) == grid.Get(-1, 2) &&
          std::ranges::equal(*grid.Get(5), std::array{a, b}), "flat coordinates and unique IDs");
    auto* cell = grid.Add(2, 1);
    check(cell == grid.Get(5) && grid.Remove(a, 2, 1) && !grid.Remove(a, 2, 1) &&
          cell->front() == b && grid.Remove(b, 2, 1) && !grid.Get(5) && !grid.GetAllocationCount(),
          "last removal returns cell to the pool");
    SparseComponentIDGrid other(2, 2, &pool);
    auto* raw = other.Add(0, 0);
    check(raw == cell && raw->empty() && other.Add(0, 0) == raw && other.Add(c, 0) &&
          !other.GetAllocationCount() && other.Remove(c, 0, 0) && other.GetAllocationCount() == UINT32_MAX,
          "raw allocation reuses the last free cell without incrementing the gameplay counter");
    other.Clear();
    check(other.GetAllocationCount() == 0 && grid.Add(a, 0), "full reset");
    grid.Clear(0, 0);
    check(!grid.Get(0) && grid.GetAllocationCount() == 1, "single-cell clear leaves the counter");
    grid.Destroy();
    grid.Destroy();
    check(!grid.GetAllocationCount() && grid.GetGridSize() == 6, "repeated destruction keeps geometry");
}

void layers() {
    UnitContainer grid;
    const auto& read = grid;
    const auto* empty = &grid.GetUnits(p);
    check(!grid.GetLayerCount() && !read.FindLayer(0) && !grid.GetUnitCount(p) &&
          empty == &grid.GetUnits(p, nullptr) && empty == &grid.GetUnitsByIndex(p, -1),
          "one container-owned empty vector");
    grid.Initialize(3, 2);
    auto* first = grid.AddLayer(8);
    grid.AddUnit(a, p, 0);
    grid.Initialize(3, 2);
    check(grid.AddLayer(8) == first && read.FindLayer(8) == first && grid.GetLayers()[0].GetGrid() == first &&
          first->GetWidth() == 3 && first->GetHeight() == 2 && grid.GetLayerCount() == 2 &&
          grid.GetLayerIDIndex(0) == 1 && grid.GetLayerIDIndex(7) == -1 &&
          grid.GetLayerIndexID(0) == 8 && grid.GetLayerIndexID(-1) == UINT32_MAX &&
          grid.GetLayerIndexID(2) == UINT32_MAX, "first empty grid permits reuse, even with a live second grid");
    check(grid.GetUnits(p).front() == a && !grid.GetUnitCount(p) && grid.GetUnitCount(p, 0) == 1 &&
          &grid.GetUnits(p) == &grid.GetUnitsByIndex(p, 1), "default list uses ID zero, count uses index zero");
    grid.AddUnit(b, 2, 1, 8);
    const auto& stack = grid.GetUnits(p, first);
    grid.AddUnit(a, p, 8);
    check(stack.size() == 2 && stack.front() == b && &stack == &grid.GetUnits(2, 1, first) &&
          &stack == &grid.GetUnitsByIndex(2, 1, 0) && grid.IsUnitAt(b, 2, 1, UINT32_MAX) &&
          !grid.IsUnitAt(b, 2, 1, 0) && !grid.IsUnitAt(b, 2, 1, 7) && grid.GetUnitLayerID(a, 2, 1) == 8 &&
          grid.GetUnitLayerID(c, 2, 1) == UINT32_MAX && grid.GetUnitCount(2, 1) == 2 &&
          grid.GetUnitCountByIndex(p, 1) == 1 && grid.GetUnitCountByIndex(2, 1, 0) == 2 &&
          !grid.GetUnitCountByIndex(p, 2), "live ordered stack and first matching layer");
    grid.AddUnit(a, p, high);
    check(grid.GetUnits(GameCore::LayeredPlotCoord{p, high}).front() == a &&
          &grid.GetUnits(p, UINT32_MAX) == empty && grid.RemoveUnit(a, p, 9) == UINT32_MAX &&
          grid.RemoveUnit(a, p, UINT32_MAX) == high && grid.GetUnits(p).empty() &&
          grid.GetUnits(p, high).empty() && stack.size() == 1 && grid.RemoveUnit(b, 2, 1, 8) == 8,
          "wildcard removal returns the last layer in insertion order");
    grid.AddUnit(b, p, 8);
    grid.Clear();
    check(grid.GetLayerCount() == 3 && grid.GetUnits(p, 8u).empty(), "clear retains layers");
    grid.AddUnit(b, p, 8);
    grid.Initialize(3, 2);
    check(!grid.GetLayerCount(), "occupied first layer forces recreation");
    grid.AddLayer(0);
    grid.Initialize(4, 2);
    check(!grid.GetLayerCount(), "changed width drops even empty layers");
    grid.AddUnit(a, p, UINT32_MAX);
    check(grid.GetUnitCount(p, UINT32_MAX) == 1 && &grid.GetUnits(p, UINT32_MAX) == empty &&
          grid.GetUnitsByIndex(p, 0).front() == a, "reserved layer ID is countable but hidden by ID lookup");
    grid.Uninitialize();
    grid.Uninitialize();
    check(!grid.GetLayerCount() && grid.AddLayer(3)->GetGridSize() == 8, "uninitialize retains dimensions");
}

void copies() {
    UnitContainer assigned;
    assigned.Initialize(1, 1);
    assigned.AddUnit(c, 0, 0, 4);
    const auto* empty = &assigned.GetUnits(p);
    {
        UnitContainer source;
        source.Initialize(40, 2);
        auto* raw = source.AddLayer(high);
        raw->Add(0, 0);
        auto* stack = raw->Add(2, 1);
        for (auto id : {b, a, c, b}) stack->push_back(id);
        source.AddLayer(7);
        for (int x = 0; x < 40; ++x) source.AddUnit(a, x, 0, 3);
        const auto& last = source.GetUnits(39, 0, 3u);
        check(&(source = source) == &source && &last == &source.GetUnits(39, 0, 3u) &&
              &source.GetUnits(p, high) == stack, "self-assignment preserves grids and cells");
        UnitContainer copy(source);
        check(copy.GetLayerCount() == 3 && copy.GetLayerIndexID(0) == high && copy.GetLayerIndexID(1) == 7 &&
              copy.GetLayerIndexID(2) == 3 && copy.GetLayers()[0].GetGrid() != raw &&
              copy.GetLayers()[0].GetGrid()->GetAllocationCount() == 1 && !copy.GetLayers()[0].GetGrid()->Get(0) &&
              std::ranges::equal(copy.GetUnits(p, high), std::array{b, a, c}) &&
              source.GetUnits(p, high).size() == 4 && !raw->GetAllocationCount(),
              "copy replays occupied cells through Add, skipping empty cells and duplicates");
        check(&(assigned = copy) == &assigned && assigned.GetLayerIDIndex(4) == -1 &&
              &assigned.GetUnits(p) == empty && &copy.GetUnits(p) != empty &&
              assigned.GetLayers()[2].GetGrid()->GetAllocationCount() == 40 &&
              assigned.GetUnits(39, 0, 3u).front() == a, "assignment replaces populated destination across pool blocks");
        copy.Clear();
        source.Uninitialize();
    }
    check(assigned.RemoveUnit(a, p, high) == high &&
          std::ranges::equal(assigned.GetUnits(p, high), std::array{b, c}), "destination survives both source lifetimes");
    assigned = UnitContainer{};
    check(!assigned.GetLayerCount() && !assigned.AddLayer(0)->GetGridSize(), "assignment from empty resets geometry");
}

void layer_changes() {
    Simulation::Map::LiveCityMap map(3, 2, false, false);
    UnitContainer grid;
    grid.Initialize(3, 2);
    std::map<int, std::uint8_t> counts;
    grid.AddUnit(a, p, 0);
    grid.AddUnit(b, p, 0);
    counts[5] = 2;
    check(grid.ChangeUnitLayer(a, p, 0, 0, map, counts) && counts[5] == 2 &&
          std::ranges::equal(grid.GetUnits(p), std::array{b, a}), "same-layer move removes then appends");
    check(grid.ChangeUnitLayer(b, p, UINT32_MAX, high, map, counts) && counts[5] == 1 &&
          grid.GetUnitLayerID(b, 2, 1) == high, "zero-layer count follows removal result");
    counts[5] = 255;
    check(grid.ChangeUnitLayer(c, p, 8, 0, map, counts) && !counts[5] &&
          grid.GetUnits(p).back() == c, "missing source still adds and increments the byte count");
}
} // namespace

int main() {
    components();
    cells();
    layers();
    copies();
    layer_changes();
}

// XP2 test 0x2a4ebe0 UnitContainer::toString

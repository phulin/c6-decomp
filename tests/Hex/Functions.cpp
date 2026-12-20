#include "Math/Scalar.hpp"
#include <limits>
#include "Hex/Functions.hpp"

#include "GameCore/Map/Territory/Builder.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"

#include <stdexcept>

namespace {
template<class T, auto member>
void bind(T value) {
    Hex::DynamicHexGrid<Hex::HexGridData<T>> grid;
    grid.m_i2Dims.set(7, 3);
    if (grid.GetDims().i != 7 || grid.GetDims().j != 3) throw std::runtime_error("set dimensions");
    Hex::InitializeHexGridData(&grid);
    if (grid.size() || grid.begin()) throw std::runtime_error("initialize");
    T cells[4]{};
    Hex::InitializeHexGridData(&grid, {2, 2}, value, cells);
    bool populated = grid.begin() == cells && grid.size() == 4 && cells[3].*member == value.*member;
    Hex::ReleaseHexGridData(&grid);
    if (!populated || grid.begin() || grid.size()) throw std::runtime_error("detach");

    Platform::HeapAllocator<0, 0> heap;
    const auto copy = heap;
    Hex::InitializeHexGridData(&grid, {5, 3}, value, copy);
    if (grid.size() != 15 || grid[14].*member != value.*member)
        throw std::runtime_error("allocate and fill");
    Hex::ReleaseHexGridData(&grid, heap);
    if (grid.begin() || grid.size()) throw std::runtime_error("release");
}
} // namespace

void check_grid_helpers() {
    if (Math::float_to_int(2.9f) != 2 || Math::float_to_int(-2.9f) != -2 ||
        Math::float_to_int(0x1.fffffep30f) != 2147483520 ||
        Math::float_to_int(0x1p31f) != INT32_MIN || Math::float_to_int(-0x1.1p31f) != INT32_MIN ||
        Math::float_to_int(std::numeric_limits<float>::quiet_NaN()) != INT32_MIN)
        throw std::runtime_error("XP2 scalar truncation");
    static_assert(sizeof(HEXVec) == 16);
    HEXVec zero;
    if (zero.x || zero.y || zero.z || zero.w != 1) throw std::runtime_error("hex origin");
    HEXVec negative(-0.5f, -0.5f);
    negative.w = 3;
    const HEXVec copy(negative);
    const auto a = Hex::RoundToInt(copy);
    const auto b = Hex::RoundToInt({0.5f, 0.5f});
    const auto c = Hex::RoundToInt({-0.5f, 1.5f});
    if (copy.w != 1 || copy.z != 1 || a.i || a.j != -1 || a.k != 1 ||
        b.i || b.j != 1 || b.k != -1 || c.i != -1 || c.j != 2 || c.k != -1)
        throw std::runtime_error("hex edge rounding");
    using Region = GameCore::Map::Region::RegionSplitter::MarkData;
    using Ocean = Simulation::Map::OceanSplitter::MarkData;
    using Cached = GameCore::Map::Territory::Builder::CachedPlotData;
    bind<Region, &Region::mMark>(Region(9));
    bind<Ocean, &Ocean::mark>(Ocean(13));
    bind<Cached, &Cached::iLandmassID>(Cached{0x12345678});

    Platform::HeapAllocator<0, 0> heap;
    auto* data = heap.LocalAlloc(513, 64);
    const bool aligned = data && reinterpret_cast<std::uintptr_t>(data) % 64 == 0;
    heap.LocalFree(data);
    if (!aligned) throw std::runtime_error("aligned heap");
}

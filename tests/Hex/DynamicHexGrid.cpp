#include "GameCore/Map/Territory/Builder.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"

#include <stdexcept>
#include <type_traits>

namespace {
using Region = GameCore::Map::Region::RegionSplitter;
using Ocean = Simulation::Map::OceanSplitter;
using Cached = GameCore::Map::Territory::Builder::CachedPlotData;

struct Tracked : Platform::HeapAllocator<0, 0> {
    static inline std::vector<std::size_t> events;
    static inline std::size_t alignment;
    static inline void* live;

    void* Allocate(std::size_t bytes, std::size_t align) override {
        if (live) throw std::runtime_error("growth must release first");
        events.push_back(bytes);
        alignment = align;
        return live = HeapAllocator::Allocate(bytes, align);
    }

    void Free(void* data) override {
        if (data != live) throw std::runtime_error("release of wrong buffer");
        events.push_back(data ? 100 : 101);
        HeapAllocator::Free(data);
        live = nullptr;
    }
};

template<class T, auto member>
void lifecycle(int initial) {
    using Grid = Hex::DynamicHexGrid<Hex::HexGridData<T>, Tracked>;
    static_assert(!std::is_copy_constructible_v<Grid> && !std::is_copy_assignable_v<Grid>);
    Tracked::events.clear();
    { Grid empty; }
    if (!Tracked::events.empty()) throw std::runtime_error("empty destructor");
    {
        Grid grid;
        if (grid.capacity() || grid.size() || grid.begin()) throw std::runtime_error("empty grid");
        grid.Resize({4, 3});
        if (Tracked::alignment != alignof(T) || grid.capacity() != 12 ||
            grid[11].*member != initial) throw std::runtime_error("first allocation");
        auto* data = grid.begin();
        grid.SetWrapX(true);
        grid[11].*member = 9;
        grid[0].*member = 10;
        grid.Resize({3, 2});
        if (grid.begin() != data || grid.capacity() != 12 || grid.size() != 6 ||
            grid[0].*member != initial || data[11].*member != 9)
            throw std::runtime_error("only active cells reset");
        grid.Resize({0, 2});
        if (grid.size() || grid.GetDims().j != 2 || grid.begin() != data)
            throw std::runtime_error("zero extent reuses storage");
        grid.Resize({2, 6});
        if (grid.begin() != data || grid[11].*member != initial ||
            &grid.GetValue(FGXInt2{-1, 5}) != data + 11)
            throw std::runtime_error("reshape at capacity, retain wrap");
        grid[1].*member = 8;
        grid.Resize({2, 6});
        if (grid[1].*member != initial) throw std::runtime_error("equal size reset");
        grid.Resize({5, 3});
        if (grid.capacity() != 15 || grid[14].*member != initial)
            throw std::runtime_error("growth");
    }
    if (Tracked::live || Tracked::events != std::vector<std::size_t>{
            101, 12 * sizeof(T), 100, 15 * sizeof(T), 100})
        throw std::runtime_error("allocation sequence");
}
} // namespace

void check_dynamic_grids() {
    static_assert(sizeof(Region::Grid) == 40 && sizeof(Ocean::MarkGrid) == 40);
    static_assert(sizeof(Cached) == 4 && sizeof(Region::MarkData) == 1 && sizeof(Ocean::MarkData) == 1);
    lifecycle<Region::MarkData, &Region::MarkData::mMark>(254);
    lifecycle<Ocean::MarkData, &Ocean::MarkData::mark>(0);
    lifecycle<Cached, &Cached::iLandmassID>(0);
}

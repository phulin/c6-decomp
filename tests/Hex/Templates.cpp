#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.parts/SparsePlotData.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/DynamicHexGrid.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/HeapAllocator.inl"

#include <cassert>
#include <climits>
#include <limits>
#include <utility>

#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"

// Compile all methods on observed types, including calls whose stream and
// map dependencies are still pending. Runtime checks below use small rows.
template class GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation,
                                             GameCore::AI::PlotEvaluation>;
template class GameCore::Map::SparsePlotData<eastl::vector<int>>;

namespace {

void coordinates() {
    using Point = GameCore::TPlotCoord2<int>;
    Point point;
    assert(point == Point(0, 0));
    point.set(INT_MAX, INT_MIN);
    const Point saved = point;
    assert(&(point += Point(1, -1)) == &point);
    assert(point == Point(INT_MIN, INT_MAX));
    assert(point != saved && point - Point(1, -1) == saved);
    assert(static_cast<int*>(point) == &point.x);
    assert(static_cast<const int*>(saved) == &saved.x);
    point = saved;
    assert(point == saved);
}

void battleLineVectors() {
    HEXVec current(5.0f, -2.0f);
    const HEXVec rally(1.0f, 1.0f);
    const HEXVec delta = current - rally;
    assert(delta.x == 4.0f && delta.y == -3.0f && delta.z == -1.0f);
    const HEXVec result = current -= delta;
    assert(!(current != rally) && !(result != rally));
    current.z = std::numeric_limits<float>::quiet_NaN();
    assert(current != rally && current != current);
}

void grids() {
    using Grid = Hex::HexGridData<int, Hex::SquareGridPolicyX_OptionalWrapX>;
    Hex::DynamicHexGrid<Grid, Platform::HeapAllocator<0, 0>> grid;
    static_assert(sizeof(Grid) == 24 && sizeof(grid) == 40);
    assert(!grid.m_pData && !grid.GetDims().i && !grid.GetDims().j);
    grid.Resize({4, 3});
    auto* original = grid.m_pData;
    assert(original && original[11] == 0);
    grid.SetAll(5);
    grid.SetWrapX(true);
    grid.SetValue(FGXInt2(-1, 1), 3);
    assert(grid.GetValueFromIndex(3, 1) == 3);
    grid.SetValue(HEXVec_i(4, 2), 11);
    const Grid& view = grid;
    assert(view.GetValue(FGXInt2(1, 2)) == 11);
    assert(view.GetValue(HEXVec_i(0, 2)) == 11);
    assert(original[0] == 5 && original[11] == 5);
    grid.Resize({2, 2});
    assert(grid.m_pData == original && !original[3]);
    grid.Resize({6, 2});
    assert(grid.m_pData == original && !view.GetValue(FGXInt2(-1, 1)));
    grid.Resize({7, 3});
    assert(!grid.GetValueFromIndex(6, 2));
}

struct TrackingAllocator : Platform::HeapAllocator<0, 0> {
    inline static int allocations = 0;
    inline static int releases = 0;

    void* Allocate(size_t bytes, size_t alignment) override {
        ++allocations;
        assert(allocations == releases);
        assert(bytes == (allocations == 1 ? 6u : 9u) && alignment == 1);
        return HeapAllocator::Allocate(bytes, alignment);
    }
    void Free(void* data) override {
        assert((data == nullptr) == (releases == 0));
        ++releases;
        HeapAllocator::Free(data);
    }
};

void gridLifetime() {
    using Grid = Hex::HexGridData<unsigned char, Hex::SquareGridPolicyX_OptionalWrapX>;
    {
        Hex::DynamicHexGrid<Grid, TrackingAllocator> grid;
        grid.Resize({2, 3});
        grid.SetAll(254);
        grid.Resize({1, 2});
        assert(grid.m_pData[1] == 0 && grid.m_pData[2] == 254);
        grid.Resize({3, 2});
        assert(grid.m_pData[5] == 0 && TrackingAllocator::allocations == 1);
        grid.Resize({3, 3});
    }
    assert(TrackingAllocator::allocations == 2 && TrackingAllocator::releases == 3);
}

void sparse() {
    GameCore::Map::SparsePlotData<int> rows;
    const auto& view = rows;
    assert(rows.IsEmpty());
    rows.Initialize(4, 19);
    assert(rows.Size() == 4 && view[2] == 19 && !rows.IsAllocated(2));
    rows[2] = 23;
    rows[-1] = 7;
    assert(rows[4] == 7 && !rows.IsAllocated(-1) && !rows.IsAllocated(4));
    assert(rows[1] == 7 && rows.IsAllocated(1));
    assert(rows[2] == 23 && view[2] == 23);
    auto copy = rows;
    rows.Initialize(3, 9);
    assert(!rows.IsAllocated(2) && view[2] == 9 && copy[2] == 23);
    rows = copy;
    assert(rows[2] == 23 && &rows[2] != &copy[2]);
    const int* source = &copy[2];
    rows = std::move(copy);
    assert(copy.IsEmpty() && &rows[2] == source && rows[2] == 23);
    rows.Clear();
    assert(rows.IsEmpty() && view[2] == 7);
}

void evaluation() {
    GameCore::AI::RegionEvaluator<int, int> job;
    const auto& view = job;
    assert(job.GetRegion() == GameCore::IDType(-1));
    assert(job.begin() == job.end() && view.begin() == view.end());
    assert(!job.IsReady() && !job.HasLocation());
    int calls = 0;
    job.InitializeFromLoad([&](const auto*, int&, int&) { ++calls; return true; });
    job.Execute(0);
    assert(job.IsReady() && !job.HasLocation() && calls == 0);
    auto copy = job;
    auto moved = std::move(copy);
    assert(moved.IsReady() && moved.GetRegion() == job.GetRegion());
    job.Reset();
    assert(!job.IsReady());
}

} // namespace

int main() {
    coordinates();
    battleLineVectors();
    grids();
    gridLifetime();
    sparse();
    evaluation();
}

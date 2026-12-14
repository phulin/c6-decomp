#include "GameCore/Map/Territory/Builder.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"

#include <stdexcept>

namespace {
template<class T, auto member>
void marks() {
    Hex::HexGridData<T> empty;
    static_assert(sizeof(empty) == 24);
    if (empty.m_pData || empty.GetDims().i || empty.GetDims().j) throw std::runtime_error("empty");
    empty.SetAll(T(5));
    Hex::DynamicHexGrid<Hex::HexGridData<T>> grid;
    grid.Resize({5, 4});
    const auto& view = grid;
    grid.SetAll(T(49));
    grid.SetValueFromIndex(4, 3, T(13));
    if (view.GetValue(FGXInt2{4, 3}).*member != 13 || grid[18].*member != 49)
        throw std::runtime_error("index stride");
    grid.SetWrapX(true);
    grid.SetValue(FGXInt2{-11, 3}, T(18));
    auto& cell = view.GetValue(HEXVec_i{-2, 3});
    if (&cell != &view.GetValueFromIndex(4, 3) || cell.*member != 18)
        throw std::runtime_error("axial projection before wrap");
    cell = T(253);
    if (grid[19].*member != 253) throw std::runtime_error("mutable const view");
}
} // namespace

void check_hex_data() {
    using Region = GameCore::Map::Region::RegionSplitter::MarkData;
    using Ocean = Simulation::Map::OceanSplitter::MarkData;
    marks<Region, &Region::mMark>();
    marks<Ocean, &Ocean::mark>();
    Simulation::Map::OceanSplitter::MarkGrid ocean;
    ocean.Resize({5, 4});
    ocean.SetWrapX(true);
    ocean.SetValue(HEXVec_i{9, 2}, Ocean(85));
    if (ocean[10].mark != 85) throw std::runtime_error("ocean hex write");

    using Cached = GameCore::Map::Territory::Builder::CachedPlotData;
    Hex::DynamicHexGrid<Hex::HexGridData<Cached>> water;
    water.Resize({5, 4});
    water.GetValue(FGXInt2{2, 1}).iLandmassID = -1;
    if (water.GetValueFromIndex(2, 1).iLandmassID != -1 || water[6].iLandmassID != 0 ||
        &water[7] != water.begin() + 7) throw std::runtime_error("signed landmass cache");
}

// Included in both GameCore::Map and GameCore::Cache::Map.

// Linux XP2 RVA 0x2a48980 (map), 0x27c3c70 (cache)
Plot::Instance * Instance::EditPlot(int iX, int iY) {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(iX, GetGridWidth(), IsWrapX());
    const int y = CoordRange(iY, GetGridHeight(), IsWrapY());
    if (IsPlot(x, y) == true) return &EditPlots(m_aPlots)[GetPlotIndex(x, y)];
    return nullptr;
}

// Linux XP2 RVA 0x2a48a30 (map), 0x27c3d20 (cache)
const Plot::Instance * Instance::GetPlot(int iX, int iY) const {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(iX, GetGridWidth(), IsWrapX());
    const int y = CoordRange(iY, GetGridHeight(), IsWrapY());
    if (!IsPlot(x, y)) return nullptr;
    return &GetPlots(m_aPlots)[GetPlotIndex(x, y)];
}

// Linux XP2 RVA 0x2a48ae0 (map), 0x27c3dd0 (cache)
Plot::Instance * Instance::EditPlot(const GameCore::PlotCoord & kLocation) {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(kLocation.x, GetGridWidth(), IsWrapX());
    const int y = CoordRange(kLocation.y, GetGridHeight(), IsWrapY());
    if (IsPlot(x, y) == false) return nullptr;
    return &EditPlots(m_aPlots)[GetPlotIndex(x, y)];
}

// Linux XP2 RVA 0x2a48ba0 (map), 0x27c3e80 (cache)
const Plot::Instance * Instance::GetPlot(const GameCore::PlotCoord & kLocation) const {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    const int x = CoordRange(kLocation.x, GetGridWidth(), IsWrapX());
    const int y = CoordRange(kLocation.y, GetGridHeight(), IsWrapY());
    if (!IsPlot(x, y)) return nullptr;
    return &GetPlots(m_aPlots)[GetPlotIndex(x, y)];
}

// Linux XP2 RVA 0x2a48c50 (map), 0x27c3f30 (cache)
Plot::Instance * Instance::EditPlotCheckInvalid(int iX, int iY) {
    if (iX == PlotCoord::INVALID_COORD || iY == PlotCoord::INVALID_COORD) return nullptr;
    return &EditPlots(m_aPlots)[GetPlotIndex(iX, iY)];
}

// Linux XP2 RVA 0x2a48ca0 (map), 0x27c3f60 (cache)
const Plot::Instance * Instance::GetPlotCheckInvalid(int iX, int iY) const {
    if (iX == PlotCoord::INVALID_COORD) return nullptr;
    if (iY == PlotCoord::INVALID_COORD) return nullptr;
    return &GetPlots(m_aPlots)[GetPlotIndex(iX, iY)];
}

// Linux XP2 RVA 0x2a48cd0 (map), 0x27c3f90 (cache)
Plot::Instance * Instance::EditPlotCheckInvalid(const GameCore::PlotCoord & kLocation) {
    if (kLocation.x == PlotCoord::INVALID_COORD || kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    return &EditPlots(m_aPlots)[GetPlotIndex(kLocation.x, kLocation.y)];
}

// Linux XP2 RVA 0x2a48d20 (map), 0x27c3fd0 (cache)
const Plot::Instance * Instance::GetPlotCheckInvalid(const GameCore::PlotCoord & kLocation) const {
    if (kLocation.x == PlotCoord::INVALID_COORD) return nullptr;
    if (kLocation.y == PlotCoord::INVALID_COORD) return nullptr;
    return &GetPlots(m_aPlots)[GetPlotIndex(kLocation.x, kLocation.y)];
}

// Linux XP2 RVA 0x2a48d60 (map), 0x27c4010 (cache)
Plot::Instance * Instance::EditPlotUnchecked(int iX, int iY) {
    return &EditPlots(m_aPlots)[GetPlotIndex(iX, iY)];
}

// Linux XP2 RVA 0x2a48db0 (map), 0x27c4030 (cache)
const Plot::Instance * Instance::GetPlotUnchecked(int iX, int iY) const {
    return &GetPlots(m_aPlots)[GetPlotIndex(iX, iY)];
}

// Linux XP2 RVA 0x2a48dd0 (map), 0x27c4050 (cache)
Plot::Instance * Instance::EditPlotUnchecked(const GameCore::PlotCoord & kLocation) {
    return &EditPlots(m_aPlots)[GetPlotIndex(kLocation.x, kLocation.y)];
}

// Linux XP2 RVA 0x2a48e10 (map), 0x27c4080 (cache)
const Plot::Instance * Instance::GetPlotUnchecked(const GameCore::PlotCoord & kLocation) const {
    return &GetPlots(m_aPlots)[GetPlotIndex(kLocation.x, kLocation.y)];
}

#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "uint.hpp"

namespace GameCore::Map::Route::Portal {

class Instance {
public:
    using SourcePlotVector = eastl::fixed_vector<int, 6, true, eastl::allocator>;
private:
    using ExitPlotVector = eastl::fixed_vector<int, 8, true, eastl::allocator>;
protected:
    int m_iEntrancePlotIndex;
    GameCore::Map::Route::Portal::Instance::SourcePlotVector m_aSourcePlots;
    GameCore::Map::Route::Portal::Instance::ExitPlotVector m_aExitPlots;
public:
    // XP2 declaration 0x2bd11d0
    Instance();
    // XP2 declaration 0x2bd1110
    // XP2 declaration 0x2bd1140
    virtual ~Instance() = default;
    // XP2 declaration 0x2bcf3a0
    void Initialize(int iEntrancePlotIndex);
    // XP2 declaration 0x2bd0fe0
    int GetEntrancePlotIndex() const;
    // XP2 declaration 0x2bcf3b0
    GameCore::PlotCoord GetEntrancePlotLocation() const;
    // XP2 declaration 0x2bcf3e0
    const GameCore::Map::Plot::Instance * GetEntrancePlot() const;
    // XP2 declaration 0x294af30
    uint GetExitCount() const;
    // XP2 declaration 0x2bcf400
    bool HasExitAt(int iExitPlotIndex) const;
    // XP2 declaration 0x2bcf450
    bool HasExitAt(int iX, int iY) const;
    // XP2 declaration 0x2bcf480
    bool HasExitAt(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2ccab90
    int GetExitPlotIndex(uint uiExitIndex) const;
    // XP2 declaration 0x2bcf4b0
    GameCore::PlotCoord GetExitPlotLocation(uint uiIndex) const;
    // XP2 declaration 0x2bcf510
    const GameCore::Map::Plot::Instance * GetExitPlot(uint uiExitIndex) const;
    const GameCore::Map::Route::Portal::Instance::ExitPlotVector & GetExitPlots() const;
    // XP2 declaration 0x2bcf570
    void AddExitAt(int iExitPlotIndex);
    // XP2 declaration 0x2bcf5d0
    void AddExitAt(int iX, int iY);
    // XP2 declaration 0x2bcf600
    void AddExitAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2bcf630
    void RemoveExitAt(int iExitPlotIndex);
    // XP2 declaration 0x2bcf680
    void RemoveExitAt(int iX, int iY);
    // XP2 declaration 0x2bcf6b0
    void RemoveExitAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2bcf6e0
    virtual bool AddSourceAt(int iSourcePlot);
    // XP2 declaration 0x2bcf750
    bool AddSourceAt(int iX, int iY);
    // XP2 declaration 0x2bcf790
    bool AddSourceAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2bcf7d0
    virtual bool RemoveSourceAt(int iSourcePlot);
    // XP2 declaration 0x2bcf830
    bool RemoveSourceAt(int iX, int iY);
    // XP2 declaration 0x2bcf870
    bool RemoveSourceAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2bcf8b0
    bool HasSourceAt(int iSourcePlot) const;
    // XP2 declaration 0x2bcf900
    bool HasSourceAt(int iX, int iY) const;
    // XP2 declaration 0x2bcf930
    bool HasSourceAt(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x26b1140
    const GameCore::Map::Route::Portal::Instance::SourcePlotVector & GetSourcePlots() const;
};

} // namespace GameCore::Map::Route::Portal

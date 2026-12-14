#pragma once

#include "XP2/Types.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Cache::City {

// Implicit special members.
// Linux XP2 RVA 0x271b270
class Citizens {
    friend class GameCore::Cache::CityCitizens::EventStream::Manager;
public:
    using BoolArray = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>;
    using IntArray = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
    // Implicit special members.
    // Linux XP2 RVA 0x27106d0 0x2710740
    class Values {
    public:
        IntArray m_aiWorkingPlot;  // 0x0
        IntArray m_aiForcedWorkingPlot;  // 0x18
        BoolArray m_abFavoredYields;  // 0x30
        BoolArray m_abDisfavoredYields;  // 0x48
    };
    Citizens(GameCore::Cache::City::Instance * pkParent);
    void Initialize(const GameCore::City::Citizens * pkCityCitizens, bool bInitailizeChildObjects);
    void Update(const GameCore::City::Citizens * pkCityCitizens, bool bUpdateChildObjects, bool bSyncCheck);
protected:
    // DWARF: static void Check(const GameCore::City::Citizens * pkCityCitizens, const GameCore::Cache::City::Citizens::Values & kValues);
    static void Check(const GameCore::City::Citizens * pkCityCitizens, const Values & kValues);
    // DWARF: static void Fill(const GameCore::City::Citizens * pkCityCitizens, GameCore::Cache::City::Citizens::Values & kValues);
    static void Fill(const GameCore::City::Citizens * pkCityCitizens, Values & kValues);
public:
    void Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27105a0
    bool IsPlotWorked(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x27105b0
    int GetPlotWorkers(const GameCore::PlotCoord & kLocation) const;
protected:
    int GetPlotIndexWorkers(int iCityPlotIndex) const;
public:
    bool IsFavoredYield(GameCore::YieldTypes yield) const;
    bool IsDisfavoredYield(GameCore::YieldTypes yield) const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::City

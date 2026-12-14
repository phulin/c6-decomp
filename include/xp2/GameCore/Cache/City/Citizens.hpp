#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::City {

class Citizens {
public:
    class Values;
    // XP2 declaration 0x2710380
    Citizens(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x2710390
    void Initialize(const GameCore::City::Citizens * pkCityCitizens, bool bInitailizeChildObjects);
    // XP2 declaration 0x27103a0
    void Update(const GameCore::City::Citizens * pkCityCitizens, bool bUpdateChildObjects, bool bSyncCheck);
protected:
    // XP2 declaration 0x27103d0
    // DWARF: static void Check(const GameCore::City::Citizens * pkCityCitizens, const GameCore::Cache::City::Citizens::Values & kValues);
    static void Check(const GameCore::City::Citizens * pkCityCitizens, const xp2::Type<"GameCore::Cache::City::Citizens::Values"> & kValues);
    // XP2 declaration 0x2710420
    // DWARF: static void Fill(const GameCore::City::Citizens * pkCityCitizens, GameCore::Cache::City::Citizens::Values & kValues);
    static void Fill(const GameCore::City::Citizens * pkCityCitizens, xp2::Type<"GameCore::Cache::City::Citizens::Values"> & kValues);
public:
    // XP2 declaration 0x2710550
    void Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27105a0
    bool IsPlotWorked(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x27105b0
    int GetPlotWorkers(const GameCore::PlotCoord & kLocation) const;
protected:
    // XP2 declaration 0x2710600
    int GetPlotIndexWorkers(int iCityPlotIndex) const;
public:
    // XP2 declaration 0x2710650
    bool IsFavoredYield(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2710690
    bool IsDisfavoredYield(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x271b270
    ~Citizens();
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Cache::City::Citizens::Values"> m_kValues;  // 0x8
};

class Citizens::Values {
public:
    // XP2 declaration 0x27106d0
    Values();
    // XP2 declaration 0x2710740
    ~Values();
private:
    xp2::Type<"GameCore::Cache::City::Citizens::IntArray"> m_aiWorkingPlot;  // 0x0
    xp2::Type<"GameCore::Cache::City::Citizens::IntArray"> m_aiForcedWorkingPlot;  // 0x18
    xp2::Type<"GameCore::Cache::City::Citizens::BoolArray"> m_abFavoredYields;  // 0x30
    xp2::Type<"GameCore::Cache::City::Citizens::BoolArray"> m_abDisfavoredYields;  // 0x48
};

} // namespace xp2::GameCore::Cache::City

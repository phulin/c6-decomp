#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::City::Citizens
namespace GameCore::Cache::City {
class Citizens {
public:
    // XP2 declaration 0x271b270
    ~Citizens();
    // XP2 declaration 0x2710380
    Citizens(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x2710390
    void Initialize(const GameCore::City::Citizens * pkCityCitizens, bool bInitailizeChildObjects);
    // XP2 declaration 0x27103a0
    void Update(const GameCore::City::Citizens * pkCityCitizens, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2710550
    void Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27105a0
    bool IsPlotWorked(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x27105b0
    int GetPlotWorkers(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2710650
    bool IsFavoredYield(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2710690
    bool IsDisfavoredYield(GameCore::YieldTypes yield) const;
protected:
    GameCore::Cache::City::Instance * m_pkParent;  // offset 0x0
private:
    using IntArray = Types::Vector<int, Types::LinearAlloc::Default<1, 0> >;
    using BoolArray = Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >;
    struct Values;
protected:
    GameCore::Cache::City::Citizens::Values m_kValues;  // offset 0x8
    // XP2 declaration 0x2710600
    int GetPlotIndexWorkers(int iCityPlotIndex) const;
    // XP2 declaration 0x2710420
    static void Fill(const GameCore::City::Citizens * pkCityCitizens, GameCore::Cache::City::Citizens::Values & kValues);
    // XP2 declaration 0x27103d0
    static void Check(const GameCore::City::Citizens * pkCityCitizens, const GameCore::Cache::City::Citizens::Values & kValues);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::Citizens::Values
namespace GameCore::Cache::City {
struct Citizens::Values {
public:
    // XP2 declaration 0x27106d0
    Values();
    // XP2 declaration 0x2710740
    ~Values();
    GameCore::Cache::City::Citizens::IntArray m_aiWorkingPlot;  // offset 0x0
    GameCore::Cache::City::Citizens::IntArray m_aiForcedWorkingPlot;  // offset 0x18
    GameCore::Cache::City::Citizens::BoolArray m_abFavoredYields;  // offset 0x30
    GameCore::Cache::City::Citizens::BoolArray m_abDisfavoredYields;  // offset 0x48
};
}
#endif // XP2 scaffold

#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::City::Culture
namespace GameCore::Cache::City {
class Culture {
public:
    // XP2 declaration 0x27153c0
    Culture(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x27153d0
    void Initialize(const GameCore::City::Culture * pkCityCulture, bool bInitailizeChildObjects);
    // XP2 declaration 0x2715460
    void Update(const GameCore::City::Culture * pkCityCulture, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27154c0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    // XP2 declaration 0x27154e0
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x27154f0
    int GetTurnsUntilExpansion() const;
    // XP2 declaration 0x2715500
    int GetNextPlotCultureCost() const;
    // XP2 declaration 0x2715510
    int GetNextPlot() const;
    // XP2 declaration 0x2715520
    GameCore::FixedPoint GetCurrentCulture() const;
    // XP2 declaration 0x2715540
    GameCore::FixedPoint GetCultureYield() const;
    // XP2 declaration 0x2715560
    int GetTourism() const;
private:
    struct Values;
public:
    // XP2 declaration 0x27153e0
    static void Fill(const GameCore::City::Culture * pkCityCulture, GameCore::Cache::City::Culture::Values & kValues);
    // XP2 declaration 0x2715490
    static void Check(const GameCore::City::Culture * pkCityCulture, const GameCore::Cache::City::Culture::Values & kValues);
protected:
    GameCore::Cache::City::Instance * m_pkParent;  // offset 0x0
    GameCore::Cache::City::Culture::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::Culture::Values
namespace GameCore::Cache::City {
struct Culture::Values {
public:
    // XP2 declaration 0x2715570
    Values();
    // XP2 declaration 0x2715580
    GameCore::Cache::City::Culture::Values & operator=(const GameCore::Cache::City::Culture::Values &);
    GameCore::CityCulture::Reflection::Variants1 m_kVariants;  // offset 0x0
};
}
#endif // XP2 scaffold

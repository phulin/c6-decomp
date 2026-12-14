#pragma once

#include "xp2/types.hpp"
#include "GameCore/CityCulture/Reflection/Variants1.hpp"

namespace GameCore::Cache::City {

class Culture {
public:
    class Values {
    public:
        Values();
        // XP2 declaration 0x2715580
        Culture::Values & operator=(const Culture::Values &);
        GameCore::CityCulture::Reflection::Variants1 m_kVariants;  // 0x0
    };

    Culture(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x27153d0
    void Initialize(const GameCore::City::Culture * pkCityCulture, bool bInitailizeChildObjects);
    // XP2 declaration 0x27153e0
    // DWARF: static void Fill(const GameCore::City::Culture * pkCityCulture, GameCore::Cache::City::Culture::Values & kValues);
    static void Fill(const GameCore::City::Culture * pkCityCulture, Values & kValues);
    // XP2 declaration 0x2715460
    void Update(const GameCore::City::Culture * pkCityCulture, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2715490
    // DWARF: static void Check(const GameCore::City::Culture * pkCityCulture, const GameCore::Cache::City::Culture::Values & kValues);
    static void Check(const GameCore::City::Culture * pkCityCulture, const Values & kValues);
    // XP2 declaration 0x27154c0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    GameCore::Cache::City::Instance * GetCity() const;
    int GetTurnsUntilExpansion() const;
    int GetNextPlotCultureCost() const;
    int GetNextPlot() const;
    // XP2 declaration 0x2715520
    GameCore::FixedPoint GetCurrentCulture() const;
    // XP2 declaration 0x2715540
    GameCore::FixedPoint GetCultureYield() const;
    int GetTourism() const;
protected:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};


} // namespace GameCore::Cache::City

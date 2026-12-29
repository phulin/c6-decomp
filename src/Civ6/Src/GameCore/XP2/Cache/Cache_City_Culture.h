#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City::EventStream { class Entry; }
namespace GameCore::Cache::City { class Instance; }
namespace GameCore::City { class Culture; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCulture_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

namespace GameCore::Cache::City {

class Culture {
public:
    struct Values;
    struct Values {
        GameCore::CityCulture::Reflection::Variants1 m_kVariants;
    };
protected:
    GameCore::Cache::City::Instance * m_pkParent;
    GameCore::Cache::City::Culture::Values m_kValues;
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
    // XP2 declaration 0x27153e0
    static void Fill(const GameCore::City::Culture * pkCityCulture, GameCore::Cache::City::Culture::Values & kValues);
    // XP2 declaration 0x2715490
    static void Check(const GameCore::City::Culture * pkCityCulture, const GameCore::Cache::City::Culture::Values & kValues);
};

} // namespace GameCore::Cache::City

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#ifndef _MSC_VER
namespace GameCore::Cache::City {
inline int Culture::GetTurnsUntilExpansion() const {
    return m_kValues.m_kVariants.m_iTurnsUntilExpansion;
}
}
namespace GameCore::Cache::City {
inline int Culture::GetNextPlot() const {
    return m_kValues.m_kVariants.m_iNextPlotToAcquire;
}
}
#endif

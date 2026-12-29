#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Instance; }
namespace GameCore::Cache::CityCitizens::EventStream { class Entry; }
namespace GameCore::Cache::CityCitizens::EventStream { class Manager; }
namespace GameCore::City { class Citizens; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::City {

class Citizens {
    friend class GameCore::Cache::CityCitizens::EventStream::Manager;
public:
    struct Values;
private:
    using IntArray = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >;
    using BoolArray = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >;
protected:
    GameCore::Cache::City::Instance * m_pkParent;
public:
    struct Values {
        GameCore::Cache::City::Citizens::IntArray m_aiWorkingPlot;
        GameCore::Cache::City::Citizens::IntArray m_aiForcedWorkingPlot;
        GameCore::Cache::City::Citizens::BoolArray m_abFavoredYields;
        GameCore::Cache::City::Citizens::BoolArray m_abDisfavoredYields;
    };
protected:
    GameCore::Cache::City::Citizens::Values m_kValues;
public:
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
    // XP2 declaration 0x2710600
    int GetPlotIndexWorkers(int iCityPlotIndex) const;
    // XP2 declaration 0x2710420
    static void Fill(const GameCore::City::Citizens * pkCityCitizens, GameCore::Cache::City::Citizens::Values & kValues);
    // XP2 declaration 0x27103d0
    static void Check(const GameCore::City::Citizens * pkCityCitizens, const GameCore::Cache::City::Citizens::Values & kValues);
};

} // namespace GameCore::Cache::City

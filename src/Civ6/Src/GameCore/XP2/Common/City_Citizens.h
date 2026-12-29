#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::Cache::City { class Citizens; }
namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::City { class Citizens; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::City::Citizens &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::City::Citizens &);
}

namespace GameCore::City {

class Citizens {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::City::Citizens &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::City::Citizens &);
    friend class GameCore::Cache::City::Citizens;
    GameCore::ParentPtr<GameCore::City::Instance> m_pCity;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiWorkingPlot;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_aiForcedWorkingPlot;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_favoredYields;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_disfavoredYields;
    int m_iNumUnassignedCitizens;
    int m_iNumCitizensWorkingPlots;
    bool m_forceUpdatePlotAppeal;
public:
    // XP2 declaration 0x286e990
    Citizens();
    // XP2 declaration 0x286eb20
    ~Citizens();
    // XP2 declaration 0x286ea40
    void Initialize(GameCore::City::Instance * pCity);
    // XP2 declaration 0x286eb60
    void InitializePostLoad();
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x2870f60
    const GameCore::City::Instance & GetCity() const;
    // XP2 declaration 0x286ebc0
    void DoFoundCity();
    // XP2 declaration 0x286ed70
    void AssignCitizens();
    // XP2 declaration 0x286ecc0
    void ReallocateCitizens();
    // XP2 declaration 0x289c470
    int GetNumUnassignedCitizens() const;
    // XP2 declaration 0x286f3e0
    bool IsPlotWorked(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x286f440
    bool IsPlotWorked(const GameCore::Map::Plot::Instance * pPlot) const;
    // XP2 declaration 0x286f3f0
    int GetPlotWorkers(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x286f450
    int GetPlotWorkers(const GameCore::Map::Plot::Instance * pPlot) const;
    // XP2 declaration 0x286f4d0
    bool IsPlotForceWorked(const GameCore::Map::Plot::Instance * pPlot) const;
    // XP2 declaration 0x286f4e0
    int GetPlotForcedWorkers(const GameCore::Map::Plot::Instance * pPlot) const;
    // XP2 declaration 0x286f530
    void ForceWorkerToPlot(const GameCore::Map::Plot::Instance * pPlot);
    // XP2 declaration 0x286fa30
    void SetFavoredYield(GameCore::YieldTypes yield, bool favored);
    // XP2 declaration 0x286fa90
    void SetDisfavoredYield(GameCore::YieldTypes yield, bool disfavored);
    // XP2 declaration 0x286faf0
    bool IsYieldFavored(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x286fb10
    bool IsYieldDisfavored(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x286fb30
    void ChangeNumCitizens(int change);
    // XP2 declaration 0x286fb50
    bool CanWork(const GameCore::Map::Plot::Instance * pPlot) const;
    // XP2 declaration 0x286f660
    uint GetPlotWorkerCapacity(const GameCore::Map::Plot::Instance * pPlot) const;
    // XP2 declaration 0x286fd20
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x286f050
    bool TryAssignAllWorkers(bool sendEvents);
    // XP2 declaration 0x286ec00
    void AssignCitizenToWorkPlot(const GameCore::Map::Plot::Instance * pPlot, bool bUseUnassignedPool, bool sendEvents);
    // XP2 declaration 0x286ed80
    void RemoveAllCitizenWorkers(bool sendEvents);
    // XP2 declaration 0x286f480
    int GetPlotIndexWorkers(int iCityPlotIndex) const;
    // XP2 declaration 0x286f2b0
    void SendPlotIndexWorkerChange(int iCityPlotIndex, int iPrevWorkers) const;
};

inline int Citizens::GetNumUnassignedCitizens() const {
    return m_iNumUnassignedCitizens;
}

inline const GameCore::City::Instance & Citizens::GetCity() const {
    return *m_pCity;
}

} // namespace GameCore::City

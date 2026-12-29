#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Area {

struct Boundaries {
    int m_iNorthEdge;
    int m_iSouthEdge;
    int m_iEastEdge;
    int m_iWestEdge;
    // XP2 declaration 0x2cec430
    Boundaries() noexcept;
};

} // namespace GameCore::Map::Area

namespace GameCore::Definition { class Yield; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Containers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetYieldDefinitions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Area { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Map::Area::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Map::Area::Instance &);
}

namespace GameCore::Map::Area {

class Instance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Map::Area::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Map::Area::Instance &);
protected:
    int m_iID;
    int m_iPlotCount;
    int m_iCoastalPlotCount;
    int m_iCoastalHillMtnCount;
    int m_iOwnedPlotCount;
    int m_iRiverEdgeCount;
    int m_iUnitCount;
    int m_iCityCount;
    int m_iTotalPopulation;
    int m_iStartingPlotCount;
    int m_iNaturalWonderCount;
    int m_aiUnitsPerPlayer[64];
    int m_aiCitiesPerPlayer[64];
    int m_aiPopulationPerPlayer[64];
    int m_aiFreeSpecialist[64];
    int m_aiRevealedPlotCount[64];
    GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> m_aaiYieldRateModifier[64];
    GameCore::Containers::IntVector m_aiResourceCount;
    GameCore::Containers::IntVector m_aiImprovementCount;
    GameCore::Map::Area::Boundaries m_Boundaries;
    bool m_bWater;
    bool m_bMountains;
    bool m_bCanyons;
public:
    // XP2 declaration 0x2d01350
    Instance();
    // XP2 declaration 0x2d01420
    ~Instance();
    // XP2 declaration 0x2d01470
    void Initialize(uint iID, bool bWater);
    // XP2 declaration 0x2d01490
    void Uninitialize();
    // XP2 declaration 0x2d011d0
    void Reset();
    void SetID(int);
    // XP2 declaration 0x2003570
    int GetID() const;
    // XP2 declaration 0x2cc5470
    bool IsWater() const;
    // XP2 declaration 0x2bd0eb0
    bool IsMountains() const;
    // XP2 declaration 0x2d01530
    void SetMountains(bool bValue);
    // XP2 declaration 0x2cc5480
    bool IsCanyons() const;
    // XP2 declaration 0x2d01540
    void SetCanyons(bool bValue);
    // XP2 declaration 0x2127c30
    int GetPlotCount() const;
    // XP2 declaration 0x2d014f0
    void ChangePlotCount(int iChange);
    // XP2 declaration 0x2127c40
    int GetCoastalPlotCount() const;
    // XP2 declaration 0x2d01500
    void ChangeCoastalPlotCount(int iChange);
    // XP2 declaration 0x2cc5520
    int GetCoastalHillMountainCount() const;
    // XP2 declaration 0x2d01510
    void ChangeCoastalHillMountainCount(int iChange);
    // XP2 declaration 0x2cc5490
    bool HasNoFlatCoast() const;
    // XP2 declaration 0x2cc5460
    int GetRiverEdgeCount() const;
    // XP2 declaration 0x2d01520
    void ChangeRiverEdgeCount(int iChange);
    // XP2 declaration 0x2cc54c0
    int GetResourceCount(GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2d014a0
    int GetTotalResources() const;
    // XP2 declaration 0x2d01550
    void ChangeResourceCount(GameCore::ResourceTypes eResource, int iChange);
    int GetNaturalWonderCount() const;
    // XP2 declaration 0x2cc5500
    int GetTotalNaturalWonders() const;
    // XP2 declaration 0x2d015e0
    void ChangeNaturalWonderCount(int iChange);
    // XP2 declaration 0x2cc54e0
    int GetImprovementCount(GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x2d01590
    int GetTotalImprovements() const;
    // XP2 declaration 0x2d01570
    void ChangeImprovementCount(GameCore::ImprovementTypes eImprovement, int iChange);
    // XP2 declaration 0x2cc5510
    const GameCore::Map::Area::Boundaries & GetBoundaries() const;
    // XP2 declaration 0x2d015f0
    void SetBoundaries(const GameCore::Map::Area::Boundaries & newBoundaries);
    // XP2 declaration 0x2d01600
    void GetTopAndBottomLatitudes(int * piTopLatitude, int * piBottomLatitude) const;
    // XP2 declaration 0x2d016f0
    int GetAreaMaxLatitude() const;
    // XP2 declaration 0x2d01710
    int GetAreaMinLatitude() const;
};

inline Boundaries::Boundaries() noexcept
    : m_iNorthEdge(-1), m_iSouthEdge(-1), m_iEastEdge(-1), m_iWestEdge(-1) {}
}

namespace GameCore::Map::Area {

// Inlined in Container::Add at 0x2cec7f0.
inline __attribute__((always_inline)) void Instance::SetID(int id) { m_iID = id; }

// Linux XP2 RVA 0x2cc5470
inline bool Instance::IsWater() const {
    return m_bWater;
}

// Linux XP2 RVA 0x2127c30
inline int Instance::GetPlotCount() const {
    return m_iPlotCount;
}

// Linux XP2 RVA 0x2003570
inline int Instance::GetID() const {
    return m_iID;
}

// Linux XP2 RVA 0x2bd0eb0
inline bool Instance::IsMountains() const {
    return m_bMountains;
}

// Linux XP2 RVA 0x2cc5480
inline bool Instance::IsCanyons() const {
    return m_bCanyons;
}

} // namespace GameCore::Map::Area

namespace GameCore::Map {
inline int Area::Instance::GetCoastalPlotCount() const {
    return m_iCoastalPlotCount;
}
}
namespace GameCore::Map {
inline int Area::Instance::GetRiverEdgeCount() const {
    return m_iRiverEdgeCount;
}
}
namespace GameCore::Map {
inline int Area::Instance::GetResourceCount(GameCore::ResourceTypes eResource) const {
    return m_aiResourceCount[static_cast<uint>(eResource)];
}
}
namespace GameCore::Map {
inline int Area::Instance::GetTotalNaturalWonders() const {
    return m_iNaturalWonderCount;
}
}
namespace GameCore::Map {
inline int Area::Instance::GetImprovementCount(GameCore::ImprovementTypes eImprovement) const {
    return m_aiImprovementCount[static_cast<uint>(eImprovement)];
}
}
namespace GameCore::Map {
inline const GameCore::Map::Area::Boundaries & Area::Instance::GetBoundaries() const {
    return m_Boundaries;
}
}
namespace GameCore::Map::Area {
inline bool Instance::HasNoFlatCoast() const {
    return GetCoastalPlotCount() == GetCoastalHillMountainCount();
}
}

namespace GameCore::Map {
inline int Area::Instance::GetCoastalHillMountainCount() const {
    return m_iCoastalHillMtnCount;
}
}

#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Yield; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Containers/IntVector.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetYieldDefinitions.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Map/Area/Boundaries.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "uint.hpp"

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
    Instance() = default;
    // XP2 declaration 0x2d01420
    ~Instance() = default;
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

} // namespace GameCore::Map::Area

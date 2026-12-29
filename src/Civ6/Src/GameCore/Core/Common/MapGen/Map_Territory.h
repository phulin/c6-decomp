#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Territory {

struct Boundaries {
    int m_iNorthEdge;
    int m_iSouthEdge;
    int m_iEastEdge;
    int m_iWestEdge;
    // XP2 declaration 0x2d04540
    Boundaries();
};

} // namespace GameCore::Map::Territory

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Territory {

class Instance {
    using FeatureCountArray = eastl::vector<int, eastl::allocator>;
protected:
    int m_iID;
    GameCore::TerrainClassTypes m_ePrimaryTerrainClass;
    int m_iPlotCount;
    int m_iCoastalPlotCount;
    int m_iCoastalHillMtnCount;
    int m_iRiverEdgeCount;
    int m_iNaturalWonderCount;
    int m_iFeatureCount;
    bool m_bIsLake;
    bool m_bIsSea;
    GameCore::Map::Territory::Instance::FeatureCountArray m_aFeatureCounts;
    GameCore::Map::Territory::Boundaries m_Boundaries;
    GameCore::PlotCoord m_kCentroidDelta;
    GameCore::PlotCoord m_kCentroid;
    Localization::String m_szName;
public:
    // XP2 declaration 0x2d04130
    Instance();
    // XP2 declaration 0x2d04190
    ~Instance();
    // XP2 declaration 0x2d041b0
    void Initialize(uint iID, GameCore::TerrainClassTypes eType);
    // XP2 declaration 0x2d04280
    void Uninitialize();
    // XP2 declaration 0x2d04210
    void Reset();
    void SetID(int);
    // XP2 declaration 0x2ccf6f0
    int GetID() const;
    // XP2 declaration 0x2ccf700
    GameCore::TerrainClassTypes GetPrimaryTerrainClass() const;
    // XP2 declaration 0x2d04290
    void ChangeCentroid(const GameCore::PlotCoord & kDelta);
    // XP2 declaration 0x2ccf780
    const GameCore::PlotCoord & GetCentroid() const;
    // XP2 declaration 0x2ccf710
    int GetPlotCount() const;
    // XP2 declaration 0x2d042c0
    void ChangePlotCount(int iChange);
    int GetCoastalPlotCount() const;
    // XP2 declaration 0x2d042f0
    void ChangeCoastalPlotCount(int iChange);
    int GetCoastalHillMountainCount() const;
    // XP2 declaration 0x2d04300
    void ChangeCoastalHillMountainCount(int iChange);
    bool HasNoFlatCoast() const;
    // XP2 declaration 0x2ccf720
    int GetRiverEdgeCount() const;
    // XP2 declaration 0x2d04310
    void ChangeRiverEdgeCount(int iChange);
    int GetNaturalWonderCount() const;
    // XP2 declaration 0x2ccf730
    int GetTotalNaturalWonders() const;
    // XP2 declaration 0x2d04320
    void ChangeNaturalWonderCount(int iChange);
    // XP2 declaration 0x2d04330
    int GetFeatureCount(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x2ccf760
    int GetTotalFeatures() const;
    // XP2 declaration 0x2d04370
    void ChangeFeatureCount(GameCore::FeatureTypes eFeature, int iChange);
    // XP2 declaration 0x2ccf740
    bool IsLake() const;
    // XP2 declaration 0x2d043c0
    void SetIsLake(bool bIsLake);
    // XP2 declaration 0x2ccf750
    bool IsSea() const;
    // XP2 declaration 0x2d043e0
    void SetIsSea(bool bIsSea);
    // XP2 declaration 0x2ccf770
    const GameCore::Map::Territory::Boundaries & GetBoundaries() const;
    // XP2 declaration 0x2d04400
    void SetBoundaries(const GameCore::Map::Territory::Boundaries & newBoundaries);
    // XP2 declaration 0x2d04410
    void GetTopAndBottomLatitudes(int * piTopLatitude, int * piBottomLatitude) const;
    // XP2 declaration 0x2d044f0
    int GetMaxLatitude() const;
    // XP2 declaration 0x2d04510
    int GetMinLatitude() const;
    // XP2 declaration 0x2bf1f60
    const Localization::String & GetName() const;
    // XP2 declaration 0x2d04530
    void SetName(const Localization::String & szName);
    // XP2 declaration 0x2d03fc0
    bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2d03e90
    bool Write(::Serialization::OStream & saveTo) const;
};

} // namespace GameCore::Map::Territory

namespace GameCore::Map {
inline Territory::Boundaries::Boundaries() : m_iNorthEdge(-1), m_iSouthEdge(-1), m_iEastEdge(-1), m_iWestEdge(-1) {}
}

namespace GameCore::Map::Territory {

// Inlined in Container::Add at 0x2d1e5e0.
inline __attribute__((always_inline)) void Instance::SetID(int id) {
    m_iID = id;
}

// Linux XP2 RVA 0x2ccf700
inline GameCore::TerrainClassTypes Instance::GetPrimaryTerrainClass() const {
    return m_ePrimaryTerrainClass;
}

// Linux XP2 RVA 0x2ccf710
inline int Instance::GetPlotCount() const {
    return m_iPlotCount;
}

// Linux XP2 RVA 0x2ccf6f0
inline int Instance::GetID() const {
    return m_iID;
}

} // namespace GameCore::Map::Territory

inline bool GameCore::Map::Territory::Instance::IsLake() const {
    return m_bIsLake;
}
inline bool GameCore::Map::Territory::Instance::IsSea() const {
    return m_bIsSea;
}
namespace GameCore::Map {
inline const GameCore::Map::Territory::Boundaries & Territory::Instance::GetBoundaries() const {
    return m_Boundaries;
}
}
namespace GameCore::Map {
inline const Localization::String & Territory::Instance::GetName() const {
    return m_szName;
}
}
inline int GameCore::Map::Territory::Instance::GetRiverEdgeCount() const {
    return m_iRiverEdgeCount;
}
inline int GameCore::Map::Territory::Instance::GetTotalNaturalWonders() const {
    return m_iNaturalWonderCount;
}
inline int GameCore::Map::Territory::Instance::GetTotalFeatures() const {
    return m_iFeatureCount;
}

namespace GameCore::Map {
inline const GameCore::PlotCoord & Territory::Instance::GetCentroid() const {
    return m_kCentroid;
}
}

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Region {

struct AreaContinentPair {
    GameCore::IDType iArea;
    GameCore::ContinentTypes eContinent;
    HEXVec_i hiCentroid;
    uint nPlots;
};

} // namespace GameCore::Map::Region

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"

namespace GameCore::Map::Region {

struct ContinentMarking {
    GameCore::PlotCoord Centroid;
    int NumPlots;
    GameCore::ContinentTypes ContinentType;
    // XP2 declaration 0x2d08f50
    ContinentMarking();
};

} // namespace GameCore::Map::Region

namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Region { struct AreaContinentPair; }

#include "CivTech/Libs/Types/Types_BaseMath.h"

namespace GameCore::Map::Region { struct ContinentMarking; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Map::Region {

using ContinentList = ::Types::Vector<GameCore::Map::Region::ContinentMarking, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Map::Region

#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint8.hpp"

namespace GameCore::Map::Region {

class RegionSplitter {
    struct MarkData;
    struct ContinentData;
    enum class PlotType : uint8 { MAX_SPLITS = static_cast<uint8>(-3), INVALID_PLOT = static_cast<uint8>(-2), AREA_PLOT = static_cast<uint8>(-1), };
    using MarkGrid = ::Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, ::Hex::SquareGridPolicyX_OptionalWrapX>;
    using DynamicMarkGrid = ::Hex::DynamicHexGrid<::Hex::HexGridData<GameCore::Map::Region::RegionSplitter::MarkData, ::Hex::SquareGridPolicyX_OptionalWrapX>, ::Platform::HeapAllocator<0, 0> >;
    struct MarkData {
        uint8 mMark;
        // XP2 declaration 0x2d075e0
        MarkData();
        // XP2 declaration 0x2d090a0
        MarkData(uint8 m);
    };
    struct ContinentData {
        uint nPlots;
        HEXVec_i hiSingularPoint;
    };
    GameCore::Map::Instance * m_pMap;
    GameCore::Map::Region::RegionSplitter::DynamicMarkGrid m_kTerrainGrid;
    GameCore::Map::Region::RegionSplitter::DynamicMarkGrid m_kTempGridA;
    GameCore::Map::Region::RegionSplitter::DynamicMarkGrid m_kTempGridB;
    ::Types::DynamicArray<HEXVec_i, ::Platform::HeapAllocator<0, 0>, false> m_aStack;
public:
    // XP2 declaration 0x2d064e0
    RegionSplitter(GameCore::Map::Instance * pMap);
    // XP2 declaration 0x2d07140
    ~RegionSplitter() = default;
    // XP2 declaration 0x2d06b00
    HEXVec_i ToHexFromGrid(FGXInt2 i2Pos);
    // XP2 declaration 0x2d06670
    void SplitAreaIntoContinents(GameCore::Map::Region::ContinentList & aOutContinentList, GameCore::IDType nAreaID, uint nSplits, uint nMinContinentSize, const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices);
    // XP2 declaration 0x2d06b80
    void AssignAreasToContinents(::Types::ArrayWrapper<GameCore::Map::Region::AreaContinentPair> aInOutAreasToAssign, const GameCore::Map::Region::ContinentList & aContinentList);
    // XP2 declaration 0x2d06de0
    void FillRemainingLandTiles(const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices);
private:
    // XP2 declaration 0x2d07f00
    void FloodfillFromSingularPoints(GameCore::Map::Region::RegionSplitter::MarkGrid & kOut, ::Types::ArrayWrapper<GameCore::Map::Region::RegionSplitter::ContinentData> aSingularPoints);
    // XP2 declaration 0x2d07d30
    uint AppendFloodfillSeedLocationsFromMarkBoundary(uint nStartPosition, uint8 mFirstMark, uint8 mSecondMark, GameCore::Map::Region::RegionSplitter::MarkGrid & kGrid, uint8 mMark);
    // XP2 declaration 0x2d07b20
    void SetFloodfillSeedLocation(uint nPosition, HEXVec_i hiSeed, GameCore::Map::Region::RegionSplitter::MarkGrid & kGrid, uint8 mMark);
    // XP2 declaration 0x2d07b60
    uint ExecuteFloodfill(GameCore::Map::Region::RegionSplitter::MarkGrid & kGrid, uint nSeedLocations, uint8 mOld);
    // XP2 declaration 0x2d07a60
    bool FindMark(HEXVec_i & hOut, const GameCore::Map::Region::RegionSplitter::MarkGrid & kGrid, uint8 mMark);
    // XP2 declaration 0x2d08020
    uint CountMark(const GameCore::Map::Region::RegionSplitter::MarkGrid & kGrid, uint mMark);
    // XP2 declaration 0x2d07ce0
    void CopyMarkGrid(GameCore::Map::Region::RegionSplitter::MarkGrid & kDst, GameCore::Map::Region::RegionSplitter::MarkGrid & kSrc);
    // XP2 declaration 0x2d08230
    uint MarkPassableAreaTiles(GameCore::IDType nAreaID, GameCore::Map::Region::RegionSplitter::MarkGrid & kGrid, uint8 mOutMark);
    // XP2 declaration 0x2d077a0
    uint MarkPassableAreaTiles_Padded(GameCore::IDType nAreaID, GameCore::Map::Region::RegionSplitter::MarkGrid & kGrid, uint8 mOutMark);
    // XP2 declaration 0x2d090b0
    uint MarkContinentTiles(GameCore::ContinentTypes eContinent, GameCore::Map::Region::RegionSplitter::MarkGrid & kGrid, uint8 mPassableMark);
    // XP2 declaration 0x2d092a0
    uint MarkContinentListTiles(GameCore::Map::Region::RegionSplitter::MarkGrid & kGrid, const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices);
    // XP2 declaration 0x2d076f0
    void BuildContinentFromArea(GameCore::Map::Region::ContinentList & aOutContinentList, GameCore::IDType nAreaID, const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices);
    // XP2 declaration 0x2d080c0
    void BuildContinentFromMark(GameCore::Map::Region::ContinentList & aOutContinentList, const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices, const GameCore::Map::Region::RegionSplitter::MarkGrid & kGrid, uint8 mMark);
};

} // namespace GameCore::Map::Region

#include <EASTL/sort.h>

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d06670
inline void RegionSplitter::SplitAreaIntoContinents(
    ContinentList &aOutContinentList, GameCore::IDType nAreaID,
    uint nSplits, uint nMinContinentSize,
    const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices) {
    if (nSplits > 253) nSplits = 253;
    switch (static_cast<uint8>(nSplits)) {
    case 0: return;
    case 1:
        BuildContinentFromArea(aOutContinentList, nAreaID, aContinentIndices);
        return;
    }

    m_kTerrainGrid.SetAll(MarkData());
    MarkPassableAreaTiles_Padded(nAreaID, m_kTerrainGrid, 0);

    HEXVec_i hiSeed;
    if (!FindMark(hiSeed, m_kTerrainGrid, 0)) {
        BuildContinentFromArea(aOutContinentList, nAreaID, aContinentIndices);
        return;
    }
    SetFloodfillSeedLocation(0, hiSeed, m_kTerrainGrid, 255);
    ExecuteFloodfill(m_kTerrainGrid, 1, 0);
    if (FindMark(hiSeed, m_kTerrainGrid, 0)) {
        BuildContinentFromArea(aOutContinentList, nAreaID, aContinentIndices);
        return;
    }

    uint nSingularPoints = 0;
    ContinentData aSingularPoints[253];
    while (nSingularPoints < nSplits) {
        CopyMarkGrid(m_kTempGridA, m_kTerrainGrid);
        m_kTempGridB.SetAll(MarkData());
        uint nSeeds = AppendFloodfillSeedLocationsFromMarkBoundary(
            0, 255, 254, m_kTempGridA, 0);
        for (uint i = 0; i < nSingularPoints; ++i) {
            SetFloodfillSeedLocation(nSeeds++, aSingularPoints[i].hiSingularPoint,
                                     m_kTempGridA, 0);
        }
        nSeeds = ExecuteFloodfill(m_kTempGridA, nSeeds, 255);
        HEXVec_i hiLastSeed = m_aStack[nSeeds - 1];
        uint iFound = 0;
        for (; iFound < nSingularPoints; ++iFound) {
            if (aSingularPoints[iFound].hiSingularPoint.i == hiLastSeed.i &&
                aSingularPoints[iFound].hiSingularPoint.j == hiLastSeed.j &&
                aSingularPoints[iFound].hiSingularPoint.k == hiLastSeed.k) {
                break;
            }
        }
        if (iFound == nSingularPoints)
            aSingularPoints[nSingularPoints++].hiSingularPoint = hiLastSeed;
        else
            break;
    }

    nSingularPoints = nSplits < nSingularPoints ? nSplits : nSingularPoints;
    CopyMarkGrid(m_kTempGridA, m_kTerrainGrid);
    FloodfillFromSingularPoints(m_kTempGridA,
                                ::Types::ArrayWrapper<ContinentData>(aSingularPoints, nSingularPoints));
    eastl::sort(aSingularPoints, aSingularPoints + nSingularPoints,
                // Linux XP2 RVA 0x2d08ad0
                [](const ContinentData &a, const ContinentData &b) {
                    return a.nPlots < b.nPlots;
                });
    for (uint8 i = 0; i < nSingularPoints; ++i) {
        static_cast<void>(CountMark(m_kTempGridA, i));
        BuildContinentFromMark(aOutContinentList, aContinentIndices,
                               m_kTempGridA, i);
    }
    if (!aOutContinentList.size()) {
        BuildContinentFromArea(aOutContinentList, nAreaID, aContinentIndices);
    }
}

// Linux XP2 RVA 0x2d07f00
inline void RegionSplitter::FloodfillFromSingularPoints(
    MarkGrid &kOut, ::Types::ArrayWrapper<ContinentData> aSingularPoints) {
    for (uint8 i = 0; i < aSingularPoints.size(); ++i) {
        SetFloodfillSeedLocation(i, aSingularPoints[i].hiSingularPoint, kOut, i);
    }
    ExecuteFloodfill(m_kTempGridA, aSingularPoints.size(), 255);
    for (uint i = 0; i < aSingularPoints.size(); ++i) {
        aSingularPoints[i].nPlots = CountMark(kOut, i);
    }
}

// Linux XP2 RVA 0x2d08020
inline uint RegionSplitter::CountMark(const MarkGrid &kGrid, uint mMark) {
    FGXInt2 dimensions = kGrid.GetDims();
    uint nCount = 0;
    FGXInt2 position;
    position.j = 0;
    for (; position.j < dimensions.j; ++position.j) {
        position.i = 0;
        for (; position.i < dimensions.i; ++position.i) {
            if (kGrid.GetValue(position).mMark == mMark) ++nCount;
        }
    }
    return nCount;
}

} // namespace GameCore::Map::Region

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"

namespace GameCore::Map {
inline Region::ContinentMarking::ContinentMarking() : NumPlots(0) {}
}

namespace GameCore::Map::Region {
}
namespace GameCore::Map::Region {
inline void RegionSplitter::SetFloodfillSeedLocation(
    uint nPosition, HEXVec_i hiSeed, MarkGrid &kGrid, uint8 mMark) {
    m_aStack[nPosition] = hiSeed;
    kGrid.GetValue(hiSeed).mMark = mMark;
}
}
namespace GameCore::Map {
inline HEXVec_i Region::RegionSplitter::ToHexFromGrid(FGXInt2 i2Pos) {
    return m_kTerrainGrid.ToHexFromGrid(i2Pos);
}
}
#include "Reconstruction/inc/Math/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
namespace GameCore::Map::Region {
inline RegionSplitter::RegionSplitter(GameCore::Map::Instance *pMap)
    : m_aStack(Platform::HeapAllocator<0, 0>()) {
    FGXInt2 dimensions = pMap->GetGridDimensions();
    m_pMap = pMap;
    m_kTerrainGrid.Resize(dimensions);
    m_kTerrainGrid.SetWrapX(m_pMap->IsWrapX());
    m_kTempGridA.Resize(dimensions);
    m_kTempGridA.SetWrapX(m_pMap->IsWrapX());
    m_kTempGridB.Resize(dimensions);
    m_kTempGridB.SetWrapX(m_pMap->IsWrapX());
    m_aStack.resize(static_cast<size_t>(dimensions.j) * dimensions.i);
}
}
namespace GameCore::Map::Region {
inline void RegionSplitter::AssignAreasToContinents(
    ::Types::ArrayWrapper<GameCore::Map::Region::AreaContinentPair> aInOutAreasToAssign,
    const ContinentList &aContinentList) {
    m_kTerrainGrid.SetAll(MarkData(254));
    for (uint8 i = 0; i < aContinentList.size(); ++i) {
        MarkContinentTiles(aContinentList[i].ContinentType, m_kTerrainGrid, i);
    }
    uint nSeedLocations = 0;
    for (uint8 i = 0; i < aContinentList.size(); ++i) {
        nSeedLocations = AppendFloodfillSeedLocationsFromMarkBoundary(
            nSeedLocations, i, 254, m_kTerrainGrid, i);
    }
    ExecuteFloodfill(m_kTerrainGrid, nSeedLocations, 254);
    for (uint i = 0; i < aInOutAreasToAssign.size(); ++i) {
        aInOutAreasToAssign[i].eContinent = static_cast<GameCore::ContinentTypes>(-1);
        if (!m_kTerrainGrid.IsPositionValid(aInOutAreasToAssign[i].hiCentroid)) continue;
        uint8 iContinent = m_kTerrainGrid.GetValue(aInOutAreasToAssign[i].hiCentroid).mMark;
        if (iContinent < aContinentList.size()) {
            aInOutAreasToAssign[i].eContinent = aContinentList[iContinent].ContinentType;
        }
    }
}
}
namespace GameCore::Map::Region {
inline uint RegionSplitter::AppendFloodfillSeedLocationsFromMarkBoundary(
    uint nStartPosition, uint8 mFirstMark, uint8 mSecondMark,
    MarkGrid &kGrid, uint8 mMark) {
    FGXInt2 dimensions = kGrid.GetDims();
    FGXInt2 position;
    position.j = 0;
    for (; position.j < dimensions.j; ++position.j) {
        position.i = 0;
        for (; position.i < dimensions.i; ++position.i) {
            if (kGrid.GetValue(position).mMark != mFirstMark) continue;
            HEXVec_i hex = kGrid.ToHexFromGrid(position);
            bool bBordersSecondMark = false;
            for (uint direction = 0; direction < 6; ++direction) {
                const HEXVec_i &translation = HEXVec_i::TRANSLATIONS[direction];
                HEXVec_i neighbor(hex.i + translation.i, hex.j + translation.j,
                                  hex.k + translation.k);
                FGXInt2 neighborIndex = kGrid.ToGridFromHex(neighbor);
                if (!kGrid.IsPositionValid(neighborIndex)) continue;
                if (kGrid.GetValue(neighborIndex).mMark == mSecondMark) {
                    bBordersSecondMark = true;
                    break;
                }
            }
            if (!bBordersSecondMark) continue;
            m_aStack[nStartPosition++] = hex;
            kGrid.GetValue(position).mMark = mMark;
        }
    }
    return nStartPosition;
}
}
namespace GameCore::Map::Region {
inline uint RegionSplitter::ExecuteFloodfill(MarkGrid &kGrid, uint nSeedLocations, uint8 mOld) {
    uint iStart = 0;
    uint iEnd = nSeedLocations;
    while (iEnd > iStart) {
        HEXVec_i hiCurr = m_aStack[iStart];
        ++iStart;
        FGXInt2 i2Curr = kGrid.ToGridFromHex(hiCurr);
        for (uint i = 0; i < 6; ++i) {
            HEXVec_i hiNeighbor = hiCurr + HEXVec_i::TRANSLATIONS[i];
            FGXInt2 i2Neighbor = kGrid.ToGridFromHex(hiNeighbor);
            if (kGrid.IsPositionValid(i2Neighbor)) {
                MarkData &kCell = kGrid.GetValue(i2Neighbor);
                if (kCell.mMark == mOld) {
                    kCell.mMark = kGrid.GetValue(i2Curr).mMark;
                    m_aStack[iEnd++] = hiNeighbor;
                }
            }
        }
    }
    return iEnd;
}
}
namespace GameCore::Map::Region {
inline bool RegionSplitter::FindMark(HEXVec_i &hOut, const MarkGrid &kGrid, uint8 mMark) {
    FGXInt2 dimensions = kGrid.GetDims();
    FGXInt2 position;
    position.j = 0;
    for (; position.j < dimensions.j; ++position.j) {
        position.i = 0;
        for (; position.i < dimensions.i; ++position.i) {
            if (kGrid.GetValue(position).mMark != mMark) continue;
            hOut = kGrid.ToHexFromGrid(position);
            return true;
        }
    }
    return false;
}
}
namespace GameCore::Map::Region {
inline uint RegionSplitter::MarkPassableAreaTiles(
    GameCore::IDType nAreaID, MarkGrid &kGrid, uint8 mOutMark) {
    const FGXInt2 i2Dims = m_pMap->GetGridDimensions();
    uint nMarked = 0;
    MarkData kPlotData;
    kPlotData.mMark = mOutMark;
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            const HEXVec_i hiPos = kGrid.ToHexFromGrid(i2Curr);
            const auto *pMap = m_pMap;
            const GameCore::PlotCoord kLocation(GameCore::Map::Hexspace::XToPlotX(hiPos.i, hiPos.j), hiPos.j);
            const GameCore::Map::Plot::Instance *pPlot = pMap->GetPlot(kLocation);
            const auto *pArea = pPlot->GetArea();
            if (pArea->GetID() == nAreaID) {
                if (!pPlot->IsWater() && !pPlot->IsImpassable()) {
                    kGrid.SetValue(i2Curr, kPlotData);
                    ++nMarked;
                }
            }
        }
    }
    return nMarked;
}
}
namespace GameCore::Map::Region {
inline uint RegionSplitter::MarkContinentTiles(
    GameCore::ContinentTypes eContinent, MarkGrid &kGrid, uint8 mPassableMark) {
    const FGXInt2 i2Dims = kGrid.GetDims();
    uint nMarked = 0;
    MarkData kPlotData;
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            const HEXVec_i hiPos = kGrid.ToHexFromGrid(i2Curr);
            const auto *pMap = m_pMap;
            const GameCore::PlotCoord kLocation(
                GameCore::Map::Hexspace::XToPlotX(hiPos.i, hiPos.j), hiPos.j);
            const GameCore::Map::Plot::Instance *pPlot = pMap->GetPlot(kLocation);
            if (pPlot->GetContinentType() != eContinent || pPlot->IsWater() || pPlot->IsImpassable()) continue;
            kPlotData.mMark = mPassableMark;
            kGrid.SetValue(i2Curr, kPlotData);
            ++nMarked;
        }
    }
    return nMarked;
}
}
namespace GameCore::Map::Region {
inline uint RegionSplitter::MarkContinentListTiles(
    MarkGrid &kGrid, const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices) {
    const FGXInt2 i2Dims = m_pMap->GetGridDimensions();
    uint nMarked = 0;
    MarkData kPlotData;
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            const GameCore::Map::Plot::Instance *pPlot =
                m_pMap->GetPlotUnchecked(i2Curr.i, i2Curr.j);
            const GameCore::ContinentTypes eCurrType = pPlot->GetContinentType();
            for (uint8 i = 0;
                 i < (aContinentIndices.size() <= 253 ? aContinentIndices.size() : 253);
                 ++i) {
                if (eCurrType != aContinentIndices[i]) continue;
                kPlotData.mMark = i;
                kGrid.SetValue(i2Curr, kPlotData);
                ++nMarked;
            }
        }
    }
    return nMarked;
}
}
namespace GameCore::Map::Region {
inline void RegionSplitter::BuildContinentFromArea(
    ContinentList &aOutContinentList, GameCore::IDType nAreaID,
    const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices) {
    MarkGrid &kGrid = m_kTerrainGrid;
    MarkData kBlank;
    kGrid.SetAll(kBlank);
    if (MarkPassableAreaTiles(nAreaID, kGrid, 0)) {
        BuildContinentFromMark(aOutContinentList, aContinentIndices, kGrid, 0);
    }
}
}
namespace GameCore::Map::Region {
inline void RegionSplitter::BuildContinentFromMark(
    ContinentList &aOutContinentList,
    const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices,
    const MarkGrid &kGrid, uint8 mMark) {
    int nPlots = 0;
    const FGXInt2 i2Dims = m_pMap->GetGridDimensions();
    FGXInt2 i2Centroid(0, 0);
    const GameCore::ContinentTypes eNewContinentType =
        aContinentIndices[aOutContinentList.size()];
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            if (kGrid.GetValue(i2Curr).mMark != mMark) continue;
            i2Centroid += i2Curr;
            ++nPlots;
            m_pMap->GetTerrainBuilder().SetContinentType(
                m_pMap->EditPlotUnchecked(i2Curr.i, i2Curr.j), eNewContinentType);
        }
    }
    if (nPlots > 0) {
        i2Centroid.i /= nPlots;
        i2Centroid.j /= nPlots;
    }
    GameCore::Map::Region::ContinentMarking &kNewContinent = aOutContinentList.emplace_back();
    kNewContinent.NumPlots = nPlots;
    kNewContinent.Centroid.set(i2Centroid.i, i2Centroid.j);
    kNewContinent.ContinentType = eNewContinentType;
}
}

#include <algorithm>
#include <EASTL/sort.h>
#include <utility>

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d04550
Builder::Builder(GameCore::Map::Instance* map)
    : m_isInitialized(false), m_map(map), m_regionFinder(nullptr) {}

// Linux XP2 RVA 0x2d04580
void Builder::Initialize() {
    m_isInitialized = true;
    m_regionAnalyzer.Initialize();

    if (m_regionFinder != nullptr) {
        if (m_regionFinder->GetWidth() != m_map->GetGridWidth() ||
            m_regionFinder->GetHeight() != m_map->GetGridHeight()) {
            delete m_regionFinder;
            m_regionFinder = nullptr;
        } else {
            m_regionFinder->SetWrap(m_map->IsWrapX(), m_map->IsWrapY());
            m_regionFinder->ForceReset();
        }
    }

    if (m_regionFinder != nullptr) return;
    m_regionFinder = new GameCore::Pathfinder::Instance();

    GameCore::Pathfinder::InitializationParameters params;
    params.iColumns = m_map->GetGridWidth();
    params.iRows = m_map->GetGridHeight();
    params.bWrapX = m_map->IsWrapX();
    params.bWrapY = m_map->IsWrapY();
    params.IsPathDestDelegate = fastdelegate::MakeDelegate(this, &Builder::PathDest);
    params.ValidDelegate = fastdelegate::MakeDelegate(this, &Builder::RegionValid);
    params.NotifyListDelegate = fastdelegate::MakeDelegate(this, &Builder::JoinRegion);
    m_regionFinder->Initialize(params);
}

// Linux XP2 RVA 0x2d04730
int Builder::PathDest(int toX, int toY, const void *, GameCore::Pathfinder::Instance * finder) {
#ifdef _MSC_VER
    return toX == finder->GetDestX() && toY == finder->GetDestY();
#else
    if (finder->GetDestX() == toX && finder->GetDestY() == toY) return 1;
    return 0;
#endif
}

// Linux XP2 RVA 0x2d04770
int Builder::RegionValid(GameCore::Pathfinder::WorkingNode * parent,
                         GameCore::Pathfinder::WorkingNode * node, int,
                         const void *, GameCore::Pathfinder::Instance *) {
    if (m_map->GetPlotUnchecked(node->m_iX, node->m_iY)->IsImpassable() ||
        m_map->GetPlotUnchecked(node->m_iX, node->m_iY)->IsWater()) return false;
    if (!parent) return true;

    const GameCore::PlotCoord nodePoint(node->m_iX, node->m_iY);
    const bool nodeIsChoke =
        std::find(m_regionAnalyzer.GetChokePoints().begin(),
                  m_regionAnalyzer.GetChokePoints().end(), nodePoint) !=
        m_regionAnalyzer.GetChokePoints().end();
    const GameCore::Map::Region::Instance *const regionNode =
        m_map->GetPlotUnchecked(nodePoint)->GetRegion();
    if (regionNode == m_buildRegion) return false;

    const GameCore::PlotCoord parentNode(parent->m_iX, parent->m_iY);
    const bool parentIsChoke =
        std::find(m_regionAnalyzer.GetChokePoints().begin(),
                  m_regionAnalyzer.GetChokePoints().end(), parentNode) !=
        m_regionAnalyzer.GetChokePoints().end();
    if (nodeIsChoke || parentIsChoke) {
        const GameCore::PlotCoord normalizedNode(
            GameCore::Map::Hexspace::PlotXToX(nodePoint), nodePoint.y);
        const GameCore::PlotCoord normalizedParent(
            GameCore::Map::Hexspace::PlotXToX(parentNode), parentNode.y);

        for (auto & chokeRegion : m_map->EditRegions().EditChokepoints()) {
            const bool chokeContainsNode = nodeIsChoke && chokeRegion.Contains(nodePoint);
            const bool chokeContainsParent = parentIsChoke && chokeRegion.Contains(parentNode);

            if (chokeContainsNode && chokeContainsParent) {
                const GameCore::PlotCoord normalEndA(
                    GameCore::Map::Hexspace::PlotXToX(chokeRegion.GetStart()), chokeRegion.GetStart().y);
                const GameCore::PlotCoord normalEndB(
                    GameCore::Map::Hexspace::PlotXToX(chokeRegion.GetEnd()), chokeRegion.GetEnd().y);
                if (GameCore::Map::MapAnalysis::intersects(
                        normalEndA, normalEndB, normalizedNode, normalizedParent)) {
                    if (GameCore::Map::MapAnalysis::orientation(normalizedNode, normalEndA, normalEndB) ||
                        GameCore::Map::MapAnalysis::orientation(normalizedParent, normalEndA, normalEndB))
                        return false;
                }
                return true;
            } else if (chokeContainsNode || chokeContainsParent) {
                const GameCore::PlotCoord normalEndA(
                    GameCore::Map::Hexspace::PlotXToX(chokeRegion.GetStart()), chokeRegion.GetStart().y);
                const GameCore::PlotCoord normalEndB(
                    GameCore::Map::Hexspace::PlotXToX(chokeRegion.GetEnd()), chokeRegion.GetEnd().y);
                const GameCore::Map::Region::Instance *const regionParent =
                    m_map->GetPlotUnchecked(parentNode)->GetRegion();
                (void)regionParent;
                if (!GameCore::Map::MapAnalysis::intersects(
                        normalEndA, normalEndB, normalizedNode, normalizedParent))
                    continue;
                if (!GameCore::Map::MapAnalysis::orientation(normalizedParent, normalEndA, normalEndB))
                    return false;
                if (GameCore::Map::MapAnalysis::orientation(normalizedNode, normalEndA, normalEndB)) {
                    if (chokeRegion.JoinRegion(m_buildRegion->GetID()))
                        m_buildRegion->JoinTo(chokeRegion.GetID());
                    return false;
                }
                const GameCore::Map::Region::Instance *const currentNodeRegion =
                    m_map->GetPlotUnchecked(nodePoint)->GetRegion();
                if (currentNodeRegion == m_buildRegion) continue;
                if (chokeRegion.JoinRegion(m_buildRegion->GetID()))
                    m_buildRegion->JoinTo(chokeRegion.GetID());
                return !m_map->GetPlotUnchecked(nodePoint)->GetRegion();
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2d04c60
int Builder::JoinRegion(GameCore::Pathfinder::WorkingNode *,
                        GameCore::Pathfinder::WorkingNode * node, int data,
                        const void *, GameCore::Pathfinder::Instance *) {
    if (data == 3) {
        m_map->EditPlotUnchecked(node->m_iX, node->m_iY)->m_pkRegion = m_buildRegion;
        m_buildRegion->ChangePlotCount(1);
        m_buildRegion->SetArea(
            m_map->GetPlotUnchecked(node->m_iX, node->m_iY)->GetArea()->GetID());
    }
    return true;
}

// Linux XP2 RVA 0x2d04ce0
void Builder::Uninitialize() {
    delete m_regionFinder;
    m_regionFinder = nullptr;
    m_buildRegion = nullptr;
    m_regionAnalyzer.Uninitialize();
    m_isInitialized = false;
}

// Linux XP2 RVA 0x2d04d20
void Builder::Recalculate() {
    const int numPlots = m_map->GetPlotCount();
    for (int i = 0; i < numPlots; ++i)
        m_map->EditPlotUnchecked(i)->m_pkRegion = nullptr;
    m_map->EditRegions().Clear();
    Calculate();
}

// Linux XP2 RVA 0x2d050b0
int Builder::BuildContinents(int nDesiredContinents, int nMinContinentSize,
                             const ContinentTypesArray aContinentIDs) {
    struct AreaSplits {
        GameCore::IDType area;
        int splits;
        int plots;

        AreaSplits(GameCore::IDType areaID, int plotCount, int)
            : area(areaID), splits(1), plots(plotCount) {}

        bool operator<(const AreaSplits & rhs) const {
            return float(plots) / splits > float(rhs.plots) / rhs.splits;
        }
    };

    ::Types::Vector<AreaSplits, ::Types::LinearAlloc::Default<1, 0>> areaSplits;
    int iLargestAreaID = 0;
    int nMaxPlots = 0;
    int nContinents = 0;

    for (const auto & area : m_map->GetAreas().GetAreas()) {
        if (area.IsWater()) continue;
        if (area.GetPlotCount() > nMaxPlots) {
            iLargestAreaID = area.GetID();
            nMaxPlots = area.GetPlotCount();
        }
        if (area.GetPlotCount() > nMinContinentSize) {
            areaSplits.push_back(AreaSplits(area.GetID(), area.GetPlotCount(), nMinContinentSize));
            ++nContinents;
        }
    }

    eastl::sort(areaSplits.begin(), areaSplits.end());
    if (areaSplits.size() == 0) {
        if (iLargestAreaID == 0) return 0;
        areaSplits.push_back(AreaSplits(iLargestAreaID, nMaxPlots, nMinContinentSize));
    }

    while (nContinents < nDesiredContinents) {
        ++areaSplits[0].splits;
        ++nContinents;
        for (uint iPos = 1; iPos < areaSplits.size(); ++iPos) {
            if (areaSplits[iPos - 1] < areaSplits[iPos]) break;
            std::swap(areaSplits[iPos - 1], areaSplits[iPos]);
        }
    }
    while (nContinents > nDesiredContinents) {
        --nContinents;
        areaSplits.pop_back();
    }
    if (areaSplits.size() == 0) return 0;

    RegionSplitter splitter(m_map);
    ContinentList continents;
    for (const auto & splits : areaSplits) {
        const uint nStart = continents.size();
        (void)nStart;
        splitter.SplitAreaIntoContinents(continents, splits.area, splits.splits,
                                         nMinContinentSize, aContinentIDs);
    }

    {
        ::Types::Vector<AreaContinentPair, ::Types::LinearAlloc::Default<1, 0>> remaining;
        for (const auto & area : m_map->GetAreas().GetAreas()) {
            if (area.IsWater() || area.IsMountains() || area.IsCanyons() ||
                !area.GetPlotCount()) continue;
            bool found = false;
            for (const auto & splits : areaSplits) {
                if (area.GetID() == splits.area) {
                    found = true;
                    break;
                }
            }
            if (found) continue;
            auto & pair = remaining.emplace_back();
            pair.eContinent = static_cast<GameCore::ContinentTypes>(-1);
            pair.iArea = area.GetID();
            pair.hiCentroid.set(0, 0);
            pair.nPlots = 0;
        }

        if (remaining.size() != 0) {
            for (int i = 0; i < m_map->GetPlotCount(); ++i) {
                const auto * plot = m_map->GetPlotUnchecked(i);
                if (!plot->GetArea()) continue;
                const GameCore::IDType areaID = plot->GetArea()->GetID();
                for (uint ii = 0; ii < remaining.size(); ++ii) {
                    if (remaining[ii].iArea != areaID) continue;
                    const HEXVec_i hiPos = splitter.ToHexFromGrid(FGXInt2(plot->GetX(), plot->GetY()));
                    remaining[ii].hiCentroid += hiPos;
                    ++remaining[ii].nPlots;
                    break;
                }
            }
            for (uint ii = 0; ii < remaining.size(); ++ii) {
                const GameCore::Map::Area::Instance *pArea =
                    m_map->GetAreas().Get(remaining[ii].iArea);
                const int nPlots = pArea->GetPlotCount();
                HEXVec_i hiIn(remaining[ii].hiCentroid);
                remaining[ii].hiCentroid.set(hiIn.i / nPlots, hiIn.j / nPlots);
            }
            splitter.AssignAreasToContinents(remaining.to_array(), continents);

            for (int i = 0; i < m_map->GetPlotCount(); ++i) {
                auto * plot = m_map->EditPlotUnchecked(i);
                if (plot->IsWater() || plot->GetContinentType() != static_cast<GameCore::ContinentTypes>(-1)) continue;
                const GameCore::IDType areaID = plot->GetArea()->GetID();
                for (const auto & pair : remaining) {
                    if (pair.iArea != areaID) continue;
                    m_map->GetTerrainBuilder().SetContinentType(plot, pair.eContinent);
                    break;
                }
            }
        }
    }

    if (aContinentIDs.size()) splitter.FillRemainingLandTiles(aContinentIDs);
    return nDesiredContinents;
}

Builder::~Builder() = default;
}

#include "Reconstruction/auto/Math/Functions.inl"

namespace Platform {
void *memcpy(void *pDestination, const void *pSource, size_t nSize);
}

// Linux XP2 RVA 0x2d075e0
GameCore::Map::Region::RegionSplitter::MarkData::MarkData() : mMark(254) {}

// Linux XP2 RVA 0x2d090a0
GameCore::Map::Region::RegionSplitter::MarkData::MarkData(uint8 mark) : mMark(mark) {}

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d06de0
void RegionSplitter::FillRemainingLandTiles(
    const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices) {
    const FGXInt2 i2Dims = m_kTerrainGrid.GetDims();
    m_kTerrainGrid.SetAll(MarkData(254));
    MarkContinentListTiles(m_kTerrainGrid, aContinentIndices);
    uint nSeedPos = 0;
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            if (m_kTerrainGrid.GetValue(i2Curr).mMark == 254) continue;
            const HEXVec_i hiCurr = m_kTerrainGrid.ToHexFromGrid(i2Curr);
            bool bFound = false;
            for (uint i = 0; i < 6; ++i) {
                const HEXVec_i &translation = HEXVec_i::TRANSLATIONS[i];
                const HEXVec_i hiNeighbor(hiCurr.i + translation.i,
                                          hiCurr.j + translation.j,
                                          hiCurr.k + translation.k);
                const FGXInt2 i2Neighbor = m_kTerrainGrid.ToIndexFromHex(hiNeighbor);
                if (!m_kTerrainGrid.IsIndexValid(i2Neighbor)) continue;
                if (m_kTerrainGrid.GetValueFromIndex(i2Neighbor.i, i2Neighbor.j).mMark == 254) {
                    bFound = true;
                    break;
                }
            }
            if (bFound) {
                SetFloodfillSeedLocation(nSeedPos++, hiCurr, m_kTerrainGrid,
                                         m_kTerrainGrid.GetValue(i2Curr).mMark);
            }
        }
    }
    ExecuteFloodfill(m_kTerrainGrid, nSeedPos, 254);

    FGXInt2 i2Plot;
    i2Plot.j = 0;
    for (; i2Plot.j < i2Dims.j; ++i2Plot.j) {
        i2Plot.i = 0;
        for (; i2Plot.i < i2Dims.i; ++i2Plot.i) {
            const GameCore::Map::Plot::Instance *plot = m_pMap->GetPlotUnchecked(i2Plot.i, i2Plot.j);
            if ((plot->IsWater() && !plot->IsLake()) ||
                m_pMap->GetPlotUnchecked(i2Plot.i, i2Plot.j)->GetContinentType() != static_cast<GameCore::ContinentTypes>(-1)) continue;
            const GameCore::ContinentTypes eNewContinent =
                aContinentIndices[m_kTerrainGrid.GetValue(i2Plot).mMark];
            m_pMap->GetTerrainBuilder().SetContinentType(
                m_pMap->EditPlotUnchecked(i2Plot.i, i2Plot.j), eNewContinent);
        }
    }
}

// Linux XP2 RVA 0x2d07ce0
void RegionSplitter::CopyMarkGrid(MarkGrid &kDst, MarkGrid &kSrc) {
    MarkData *pDst = kDst.m_pData;
    MarkData *pSrc = kSrc.m_pData;
    Platform::memcpy(pDst, pSrc,
                     static_cast<size_t>(kDst.GetDims().i) * kDst.GetDims().j);
}

// Linux XP2 RVA 0x2d077a0
uint RegionSplitter::MarkPassableAreaTiles_Padded(
    GameCore::IDType nAreaID, MarkGrid &kGrid, uint8 mOutMark) {
    const FGXInt2 i2Dims = kGrid.GetDims();
    uint nMarked = 0;
    MarkData kPlotData;
    kPlotData.mMark = mOutMark;
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            const HEXVec_i hiPos = kGrid.ToHexFromGrid(i2Curr);
            const GameCore::Map::Plot::Instance *pPlot;
            {
                const auto *pMap = m_pMap;
                const GameCore::PlotCoord kLocation(
                    GameCore::Map::Hexspace::XToPlotX(hiPos.i, hiPos.j), hiPos.j);
                pPlot = pMap->GetPlot(kLocation);
            }
            if (pPlot->GetArea()->GetID() == nAreaID) {
                kGrid.SetValue(i2Curr, kPlotData);
                ++nMarked;
                continue;
            }
            if (pPlot->IsWater()) continue;
            int mImpassibleNeighbors = 0;
            for (int i = 0; i < 6; ++i) {
                const HEXVec_i hiNeighbor = hiPos + HEXVec_i::TRANSLATIONS_CLOCKWISE[i];
                const FGXInt2 i2NeighborIndex = kGrid.ToIndexFromHex(hiNeighbor);
                if (!kGrid.IsPositionValid(i2NeighborIndex)) continue;
                const GameCore::Map::Plot::Instance *pNeighborPlot =
                    m_pMap->GetPlot(GameCore::PlotCoord(i2NeighborIndex));
                if (pNeighborPlot->GetArea()->GetID() == nAreaID) mImpassibleNeighbors |= 1 << i;
            }
            const uint8 mChar = Math::count_bits_set(mImpassibleNeighbors);
            if (mChar > 4) {
                kGrid.SetValue(i2Curr, kPlotData);
                ++nMarked;
            }
        }
    }
    return nMarked;
}

// Linux XP2 RVA 0x2d04d80
void Builder::Calculate() {
    m_regionAnalyzer.AnalyzeWholeMap();
    const int plotCount = m_map->GetPlotCount();
    for (const auto & line : m_regionAnalyzer.GetChokePointLines()) {
        auto * chokepoint = m_map->EditRegions().AddChokepoint();
        chokepoint->Initialize(chokepoint->GetID(), line.EndPointA, line.EndPointB);
    }

    const bool wasWrapX = m_regionFinder->IsWrapX();
    const bool wasWrapY = m_regionFinder->IsWrapY();
    m_regionFinder->SetWrap(false, false);
    m_regionFinder->SetValidDelegate(fastdelegate::MakeDelegate(this, &Builder::RegionValid));
    m_regionFinder->SetNotifyListDelegate(fastdelegate::MakeDelegate(this, &Builder::JoinRegion));

    for (int i = 0; i < plotCount; ++i) {
        auto * plot = m_map->EditPlotUnchecked(i);
        if (!plot || plot->GetRegion() || plot->IsImpassable() || plot->IsWater()) continue;

        auto * region = m_map->EditRegions().Add();
        region->Initialize(region->GetID());
        plot->m_pkRegion = region;
        m_buildRegion = region;
        m_regionFinder->GeneratePath(plot->GetX(), plot->GetY(), -1, -1, 0, false);
    }

    auto & allRegions = m_map->EditRegions();
    for (const auto & chokepoint : m_map->EditRegions().GetChokepoints()) {
        if (chokepoint.NumRegions() == 1) {
            for (auto & region : allRegions)
                region.BreakLinkTo(chokepoint.GetID());
        } else {
            (void)chokepoint.NumRegions();
        }
    }
    m_regionFinder->SetWrap(wasWrapX, wasWrapY);
}

} // namespace GameCore::Map::Region

namespace Types {

// Linux XP2 RVA 0x2d06d30
template ArrayWrapper<GameCore::Map::Region::AreaContinentPair> Vector<GameCore::Map::Region::AreaContinentPair, LinearAlloc::Default<1, 0>>::to_array();

// Linux XP2 RVA 0x2d08e30
template unsigned Vector<GameCore::Map::Region::ContinentMarking, LinearAlloc::Default<1, 0>>::push_back();

} // namespace Types

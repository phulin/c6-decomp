#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Region { struct AreaContinentPair; }

#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentList.hpp"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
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

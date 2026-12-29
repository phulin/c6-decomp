#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class IInstance; }
namespace GameCore::Map::Territory { class Builder; }

#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint8.hpp"

namespace GameCore::Map::Territory {

class OceanSplitter {
    struct MarkData;
public:
    struct FloodFillNode;
private:
    using MarkGrid = ::Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, ::Hex::SquareGridPolicyX_OptionalWrapX>;
    using DynamicMarkGrid = ::Hex::DynamicHexGrid<::Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, ::Hex::SquareGridPolicyX_OptionalWrapX>, ::Platform::HeapAllocator<0, 0> >;
    struct MarkData {
        uint8 mMark;
        // XP2 declaration 0x2d1cf70
        MarkData();
        // XP2 declaration 0x2d1d090
        MarkData(uint8 m);
    };
    GameCore::Map::Territory::Builder * m_pBuilder;
    GameCore::Map::IInstance * m_pMap;
    GameCore::Map::Territory::OceanSplitter::DynamicMarkGrid m_kTerrainGrid;
    GameCore::Map::Territory::OceanSplitter::DynamicMarkGrid m_kTempGridA;
    GameCore::Map::Territory::OceanSplitter::DynamicMarkGrid m_kTempGridB;
public:
    struct FloodFillNode {
        HEXVec_i hiPos;
        int iDistance;
    };
private:
    ::Types::DynamicArray<GameCore::Map::Territory::OceanSplitter::FloodFillNode, ::Platform::HeapAllocator<0, 0>, false> m_aStack;
    ::Types::DynamicArray<GameCore::Map::Territory::OceanSplitter::FloodFillNode, ::Platform::HeapAllocator<0, 0>, false> m_aSingularPoints;
public:
    // XP2 declaration 0x2d1bfc0
    OceanSplitter(GameCore::Map::Territory::Builder * pBuilder);
    // XP2 declaration 0x2d1cca0
    ~OceanSplitter();
    // XP2 declaration 0x2d1c140
    bool SubdivideLandmassIntoTerritories(int iLandmassID);
private:
    // XP2 declaration 0x2d1d1b0
    uint AppendFloodfillSeedLocationsFromMarkBoundary(uint nStartPosition, uint8 mFirstMark, uint8 mSecondMark, GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark);
    // XP2 declaration 0x2d1d600
    void SetFloodfillSeedLocation(uint nPosition, HEXVec_i hiSeed, GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark);
    // XP2 declaration 0x2d1d660
    uint ExecuteFloodfill(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint nSeedLocations, uint8 mOld);
    // XP2 declaration 0x2d1d390
    uint ExecuteFloodfillWithRange(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint nSeedLocations, int iMaxDistance, uint8 mOld);
    // XP2 declaration 0x2d1db60
    uint FindSingularPoints(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint nSeedLocations, uint8 mOld);
    // XP2 declaration 0x2d1d540
    bool FindMark(HEXVec_i & hOut, const GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark);
    // XP2 declaration 0x2d1da10
    uint CountMark(const GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint mMark);
    // XP2 declaration 0x2d1d160
    void CopyMarkGrid(GameCore::Map::Territory::OceanSplitter::MarkGrid & kDst, GameCore::Map::Territory::OceanSplitter::MarkGrid & kSrc);
    // XP2 declaration 0x2d1d950
    uint ReplaceMark(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mOldMark, uint8 mNewMark);
    // XP2 declaration 0x2d1d820
    void BuildTerritoryFromMark(const GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark, bool bIsSea);
    // XP2 declaration 0x2d1d0a0
    // XP2 declaration 0x2d1dab0
    template<class MethodT0>
    uint MarkTiles(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mOutMark, const MethodT0 kPredicate);
};

} // namespace GameCore::Map::Territory

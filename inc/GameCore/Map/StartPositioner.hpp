#pragma once

#include "Libraries.hpp"

namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Map { struct StartPosInfo; }

#include "GameCore/CivilizationTypes.hpp"
#include "GameCore/ContinentStartInfo.hpp"
#include "GameCore/ContinentStartInfoList.hpp"
#include "GameCore/ContinentTypes.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/LeaderTypes.hpp"
#include "GameCore/Map/StartPosType.hpp"
#include "GameCore/Map/StartRegion/Instance.hpp"
#include "GameCore/Map/StartRegion/StartRegionVector.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Map {

class StartPositioner {
    using StartPosMap = eastl::map<int, GameCore::Map::StartPosInfo, eastl::less<int>, eastl::allocator>;
protected:
    GameCore::Map::Instance * m_map;
    GameCore::ContinentStartInfoList m_ContinentInfo;
    GameCore::Map::StartRegion::StartRegionVector m_MajorStartRegions;
    GameCore::Map::StartRegion::StartRegionVector m_MinorStartRegions;
    int m_iNumMajorCivs;
    int m_iNumMinorCivs;
    GameCore::Map::StartPositioner::StartPosMap m_StartPositions;
    eastl::vector<int, eastl::allocator> m_aOceanStartTiles;
public:
    // XP2 declaration 0x2d0cd10
    StartPositioner(GameCore::Map::Instance * map);
    // XP2 declaration 0x2d0cf00
    ~StartPositioner() = default;
    // XP2 declaration 0x2d0cf40
    void Initialize();
    // XP2 declaration 0x2d0cde0
    void Uninitialize();
    // XP2 declaration 0x2d0d140
    void DivideMapIntoMajorRegions(int iNumMajorCivs, unsigned int uiMinMajorCivFertility, unsigned int uiMinMinorCivFertility, bool bStartLargestLandmassOnly);
    // XP2 declaration 0x2d0d660
    void DivideMapIntoMinorRegions(int iNumMinorCivs);
    // XP2 declaration 0x2d0da20
    void MarkMajorRegionUsed(int iIndex);
    // XP2 declaration 0x2d0da40
    int PlaceOceanStartCivs(bool bWaterMap, int iNumOceanCivs, eastl::vector<int, eastl::allocator> & aLandStartIndices);
    // XP2 declaration 0x2d0e020
    int GetTotalOceanStartCandidates(bool bWaterMap) const;
    // XP2 declaration 0x2ccd700
    int GetOceanStartTile(int iIndex) const;
    // XP2 declaration 0x2d0e110
    unsigned int GetTotalMapFertility() const;
    // XP2 declaration 0x2d0e160
    unsigned int GetTotalMajorRegionFertility() const;
    // XP2 declaration 0x2d0e1b0
    int GetNumDivisionsPlanned(bool bMajor) const;
    // XP2 declaration 0x2ccd690
    GameCore::Map::StartRegion::StartRegionVector & GetMajorStartRegions();
    // XP2 declaration 0x2ccd6c0
    GameCore::Map::StartRegion::StartRegionVector & GetMinorStartRegions();
    // XP2 declaration 0x2d0e240
    unsigned int GetPlotFertility(const GameCore::Map::Plot::Instance * pkPlot, int iMajorIndex, bool bCheckOthers) const;
    // XP2 declaration 0x2d0f2e0
    void SetStartPosition(int iPlot, const GameCore::Map::StartPosInfo & kInfo);
    // XP2 declaration 0x2b32f20
    void SetStartPosition(int iPlot, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d670f0
    void SetStartPosition(int iPlot, GameCore::LeaderTypes eLeader);
    // XP2 declaration 0x2d67130
    void SetStartPosition(int iPlot, GameCore::CivilizationTypes eCiv);
    // XP2 declaration 0x2d0f430
    void ClearStartPosition(int iPlot);
    // XP2 declaration 0x2d0f550
    GameCore::Map::StartPosInfo GetStartPosInfo(int iPlot) const;
    // XP2 declaration 0x2d0f5b0
    GameCore::Map::StartPosType GetStartPosType(int iPlot) const;
    bool IsStartPos(int) const;
    // XP2 declaration 0x2d0f390
    int GetStartPosition(const GameCore::Map::StartPosInfo & kInfo) const;
    // XP2 declaration 0x2d0f610
    int GetStartPositionCount(const GameCore::Map::StartPosInfo & kInfo) const;
    // XP2 declaration 0x2d0f6a0
    int GetStartPositionByIndex(int iIndex, const GameCore::Map::StartPosInfo & kInfo) const;
    int GetStartPosition(GameCore::PlayerTypes) const;
    int GetStartPositionCount(GameCore::PlayerTypes) const;
    int GetStartPositionByIndex(int, GameCore::PlayerTypes) const;
    int GetStartPosition(GameCore::LeaderTypes) const;
    // XP2 declaration 0x29fb770
    int GetStartPositionCount(GameCore::LeaderTypes eLeader) const;
    // XP2 declaration 0x29fb7a0
    int GetStartPositionByIndex(int iIndex, GameCore::LeaderTypes eLeader) const;
    int GetStartPosition(GameCore::CivilizationTypes) const;
    // XP2 declaration 0x29fb7e0
    int GetStartPositionCount(GameCore::CivilizationTypes eCiv) const;
    // XP2 declaration 0x29fb810
    int GetStartPositionByIndex(int iIndex, GameCore::CivilizationTypes eCiv) const;
    // XP2 declaration 0x29fb750
    const GameCore::Map::StartPositioner::StartPosMap & GetStartPositions() const;
    // XP2 declaration 0x2d0f750
    bool RestoreVisualState();
protected:
    // XP2 declaration 0x2d0d1d0
    void ComputeTileFertilityValues();
    // XP2 declaration 0x2d0d750
    void RecomputeRegionFertility();
    // XP2 declaration 0x2d0d3e0
    void CreateMajorRegions(unsigned int uiMinMajorCivFertility, unsigned int uiMinMinorCivFertility, int iLargestLandmass);
    // XP2 declaration 0x2d0d540
    void ComputeNumMajorDivisionsNeeded(int iMajorRegionsNeeded);
    // XP2 declaration 0x2d0d900
    void ComputeNumMinorDivisionsNeeded(int iMinorRegionsNeeded);
    // XP2 declaration 0x2d0d5c0
    void DivideMajorRegions();
    // XP2 declaration 0x2d0d980
    void DivideMinorRegions();
    // XP2 declaration 0x2d0e820
    void DivideContinentIntoRegions(GameCore::Map::StartRegion::Instance & region, bool bMajor);
    // XP2 declaration 0x2d0e830
    void SubdivideRegion(GameCore::Map::StartRegion::Instance & region, bool bMajor);
    // XP2 declaration 0x2d0ea50
    void ChopIntoTwoRegions(bool bTaller, GameCore::Map::StartRegion::Instance & region, GameCore::Map::StartRegion::Instance & secondRegion, int iChopPercent);
    // XP2 declaration 0x2d0ec90
    void ChopIntoThreeRegions(bool bTaller, GameCore::Map::StartRegion::Instance & region, GameCore::Map::StartRegion::Instance & secondRegion, GameCore::Map::StartRegion::Instance & thirdRegion);
    // XP2 declaration 0x2d0ecd0
    unsigned int ComputeRowFertility(GameCore::ContinentTypes eContinent, GameCore::IDType iLandmassID, int xMin, int xMax, int yMin, int yMax);
    // XP2 declaration 0x2d0e6d0
    void AddAreaInfo(const GameCore::Map::Plot::Instance * pkPlot, unsigned int uiFertility);
    // XP2 declaration 0x2d0f4e0
    void SetPlotStartPositionState(int iPlot, bool bIsStartPos);
    // XP2 declaration 0x2d0edd0
    bool IsTooCloseToRegionEdge(const GameCore::Map::Plot::Instance * pkPlot, int iMajorIndex, int iTolerance) const;
    // XP2 declaration 0x2d0f040
    int GetTooCloseFertilityPenalty(const GameCore::Map::Plot::Instance * pkPlot, int iMajorIndex) const;
    // XP2 declaration 0x2d0eee0
    int GetRegionEdgePenalty(const GameCore::Map::Plot::Instance * pkPlot, int iMajorIndex) const;
    // XP2 declaration 0x2d0def0
    int FindNearestCiv(int iTileIndex, eastl::vector<int, eastl::allocator> & aLandStartIndices, eastl::vector<int, eastl::allocator> & aSelectedWaterIndices);
    // XP2 declaration 0x2d0d310
    int FindLargestLandmass() const;
};

} // namespace GameCore::Map

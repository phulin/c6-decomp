#pragma once

#include <cstring>
#include <EASTL/functional.h>
#include <EASTL/map.h>
#include <EASTL/vector.h>

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore {

struct ContinentStartInfo {
    GameCore::ContinentTypes m_eContinent;
    GameCore::IDType m_iLandmassID;
    unsigned int m_uiFertility;
    int m_iPlotCount;
    GameCore::Map::Area::Boundaries m_Boundaries;
    // XP2 declaration 0x2d130f0
    ContinentStartInfo();
};

} // namespace GameCore

namespace GameCore { struct ContinentStartInfo; }

namespace GameCore {

using ContinentStartInfoList = eastl::vector<GameCore::ContinentStartInfo, eastl::allocator>;

} // namespace GameCore

namespace GameCore::Map {

enum class StartPosType : int { NONE = 0, PLAYER = 1, LEADER = 2, CIV = 3, RANDOM_MAJOR = 4, RANDOM_MINOR = 5, };

struct StartPosInfo {
    GameCore::Map::StartPosType m_eType;
    union {
        GameCore::PlayerTypes m_ePlayer;
        GameCore::LeaderTypes m_eLeader;
        GameCore::CivilizationTypes m_eCiv;
    };
    // XP2 declaration 0x2d14250
    StartPosInfo();
    // XP2 declaration 0x2b35b50
    StartPosInfo(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d0f800
    StartPosInfo(GameCore::LeaderTypes eLeader);
    // XP2 declaration 0x2d0f820
    StartPosInfo(GameCore::CivilizationTypes eCiv);
    // XP2 declaration 0x29fb850
    static GameCore::Map::StartPosInfo RandomMajor();
    // XP2 declaration 0x29fb870
    static GameCore::Map::StartPosInfo RandomMinor();
    // XP2 declaration 0x2d134e0
    static GameCore::Map::StartPosInfo None();
    // XP2 declaration 0x2d13500
    bool operator==(const GameCore::Map::StartPosInfo & rhs) const;
    bool operator!=(const GameCore::Map::StartPosInfo &) const;
private:
    // XP2 declaration 0x29fbe20
    StartPosInfo(GameCore::Map::StartPosType eType);
};

} // namespace GameCore::Map

namespace GameCore::Map { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Map { struct StartPosInfo; }

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"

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
    ~StartPositioner();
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

namespace GameCore {
inline ContinentStartInfo::ContinentStartInfo()
    : m_eContinent(static_cast<ContinentTypes>(-1)), m_iLandmassID(~0u), m_uiFertility(0), m_iPlotCount(0) {}
}

namespace GameCore::Map {
inline StartPosInfo::StartPosInfo() : m_eType(StartPosType::NONE), m_ePlayer(static_cast<PlayerTypes>(-1)) {}
}
namespace GameCore::Map {
inline GameCore::Map::StartPosInfo StartPosInfo::RandomMajor() {
    return StartPosInfo(StartPosType::RANDOM_MAJOR);
}
}
namespace GameCore::Map {
inline GameCore::Map::StartPosInfo StartPosInfo::RandomMinor() {
    return StartPosInfo(StartPosType::RANDOM_MINOR);
}
}
namespace GameCore::Map {
inline GameCore::Map::StartPosInfo StartPosInfo::None() {
    return StartPosInfo(StartPosType::NONE);
}
}
namespace GameCore::Map {
inline bool StartPosInfo::operator==(const GameCore::Map::StartPosInfo & rhs) const {
    return m_eType == rhs.m_eType && std::memcmp(&m_ePlayer, &rhs.m_ePlayer, sizeof(m_ePlayer)) == 0;
}
}
namespace GameCore::Map {
inline StartPosInfo::StartPosInfo(GameCore::PlayerTypes ePlayer) : m_eType(StartPosType::PLAYER), m_ePlayer(ePlayer) {}
}
namespace GameCore::Map {
inline StartPosInfo::StartPosInfo(GameCore::Map::StartPosType eType) : m_eType(eType), m_ePlayer(static_cast<PlayerTypes>(-1)) {}
}

#include "EASTL/sort.h"
namespace GameCore::Map {
inline int StartPositioner::GetOceanStartTile(int iIndex) const {
    return m_aOceanStartTiles[iIndex];
}
}
namespace GameCore::Map {
inline GameCore::Map::StartRegion::StartRegionVector & StartPositioner::GetMajorStartRegions() {
    return m_MajorStartRegions;
}
}
namespace GameCore::Map {
inline GameCore::Map::StartRegion::StartRegionVector & StartPositioner::GetMinorStartRegions() {
    return m_MinorStartRegions;
}
}
namespace GameCore::Map {
inline const GameCore::Map::StartPositioner::StartPosMap & StartPositioner::GetStartPositions() const {
    return m_StartPositions;
}
}

#include "EASTL/algorithm.h"

namespace GameCore::Map {
inline int StartPositioner::GetStartPositionCount(GameCore::LeaderTypes eLeader) const {
    const GameCore::Map::StartPosInfo info(eLeader);
    return GetStartPositionCount(info);
}
}
namespace GameCore::Map {
inline int StartPositioner::GetStartPositionByIndex(int iIndex, GameCore::LeaderTypes eLeader) const {
    const GameCore::Map::StartPosInfo info(eLeader);
    return GetStartPositionByIndex(iIndex, info);
}
}
namespace GameCore::Map {
inline int StartPositioner::GetStartPositionCount(GameCore::CivilizationTypes eCiv) const {
    const GameCore::Map::StartPosInfo info(eCiv);
    return GetStartPositionCount(info);
}
}
namespace GameCore::Map {
inline int StartPositioner::GetStartPositionByIndex(int iIndex, GameCore::CivilizationTypes eCiv) const {
    const GameCore::Map::StartPosInfo info(eCiv);
    return GetStartPositionByIndex(iIndex, info);
}
}
namespace GameCore::Map {
inline void StartPositioner::SetStartPosition(int iPlot, GameCore::PlayerTypes ePlayer) {
    const GameCore::Map::StartPosInfo info(ePlayer);
    SetStartPosition(iPlot, info);
}
}
namespace GameCore::Map {
inline void StartPositioner::SetStartPosition(int iPlot, GameCore::LeaderTypes eLeader) {
    const GameCore::Map::StartPosInfo info(eLeader);
    SetStartPosition(iPlot, info);
}
}
namespace GameCore::Map {
inline void StartPositioner::SetStartPosition(int iPlot, GameCore::CivilizationTypes eCiv) {
    const GameCore::Map::StartPosInfo info(eCiv);
    SetStartPosition(iPlot, info);
}
}

namespace GameCore::Interfaces { class ICore; }
namespace GameCore::Map { class IInstance; }
namespace GameCore::Map { class Instance; }
namespace GameCore { struct PlotCoord; }
struct HEXVec;

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

namespace GameCore::Map {

// XP2 declaration 0x2d132f0
void ClearPlayerStartPositionConfig(GameCore::PlayerTypes ePlayer);
// XP2 declaration 0x2d0f1d0
void SetPlayerStartPositionConfig(GameCore::PlayerTypes ePlayer, int iPlot);

} // namespace GameCore::Map

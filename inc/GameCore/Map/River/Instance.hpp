#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::Map::River { class Manager; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/CivilizationTypes.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/Map/River/Flood.hpp"
#include "GameCore/Map/River/FloodChanceVector.hpp"
#include "GameCore/Map/River/FloodInfo.hpp"
#include "GameCore/Map/River/FloodList.hpp"
#include "GameCore/Map/River/FloodPeriodVector.hpp"
#include "GameCore/Map/River/PlotIndexPairVector.hpp"
#include "GameCore/Map/River/PlotIndexVector.hpp"
#include "GameCore/NamedRiverTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/RandomEventSeverityTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "uint.hpp"

namespace GameCore::Map::River {

class Instance {
    friend class Manager;
protected:
    GameCore::NamedRiverTypes m_eRiver;
    int m_iRiverID;
    GameCore::Map::River::PlotIndexVector m_aPlotIndices;
    GameCore::Map::River::PlotIndexVector m_aFloodplainIndices;
    uint m_uiDiscoveringCivHash;
    ::String::Basic m_szCustomName;
    GameCore::Map::River::PlotIndexPairVector m_aRiverEdgeList;
    GameCore::Map::River::FloodList m_aFloods;
    GameCore::Map::River::FloodPeriodVector m_floodPeriodsBySeverity;
    GameCore::Map::River::FloodChanceVector m_floodChanceBySeverity;
public:
    // XP2 declaration 0x2d61470
    int GetID() const;
    // XP2 declaration 0x2d66ff0
    GameCore::NamedRiverTypes GetType() const;
    // XP2 declaration 0x2d67020
    void SetType(GameCore::NamedRiverTypes eType);
    // XP2 declaration 0x2de4080
    int GetFloods(GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2de9d00
    bool IsFloodable() const;
    // XP2 declaration 0x2de9d30
    bool IsPlotFloodable(int plotIndex) const;
    // XP2 declaration 0x2de4290
    void SetFlooded(const GameCore::Map::River::Flood & kFlood);
    // XP2 declaration 0x2de4450
    bool IsFlooded(GameCore::Map::River::FloodInfo * pkFloodInfo) const;
    // XP2 declaration 0x2de9d20
    uint GetNumFloods() const;
    // XP2 declaration 0x2d67000
    GameCore::CivilizationTypes GetDiscoveringCiv() const;
    // XP2 declaration 0x2d67030
    void SetDiscoveringCiv(GameCore::CivilizationTypes eCiv);
    // XP2 declaration 0x2d67010
    const ::String::Basic & GetCustomName() const;
    // XP2 declaration 0x2d67040
    void SetCustomName(const ::String::Basic & kStr);
    // XP2 declaration 0x2de40d0
    void StoreRiverFloodingData();
    // XP2 declaration 0x2de9d90
    const GameCore::Map::River::FloodPeriodVector & GetFloodPeriods() const;
    const GameCore::Map::River::PlotIndexVector & GetRiverPlots() const;
    // XP2 declaration 0x2d724f0
    const GameCore::Map::River::PlotIndexVector & GetPlots() const;
    int GetPlotCount() const;
    // XP2 declaration 0x2d72510
    GameCore::Map::River::PlotIndexVector & EditPlots();
    // XP2 declaration 0x21d5a00
    const GameCore::Map::River::PlotIndexVector & GetRiverFloodplains() const;
    // XP2 declaration 0x2a13660
    const GameCore::Map::River::PlotIndexVector & GetFloodplains() const;
    // XP2 declaration 0x2de9cf0
    const GameCore::Map::River::PlotIndexPairVector & GetEdges() const;
    // XP2 declaration 0x2d61460
    int GetEdgeCount() const;
    // XP2 declaration 0x2de4690
    bool IsPlotInRiver(int iPlotIndex) const;
    // XP2 declaration 0x2de4730
    bool IsEdgeInRiver(int iPlotIndex, GameCore::DirectionTypes eDirection) const;
    // XP2 declaration 0x2de4760
    bool IsEdgeInRiver(int iPlotIndex1, int iPlotIndex2) const;
    // XP2 declaration 0x2de4800
    int GetRiverEdgeIndex(int iPlotIndex, GameCore::DirectionTypes eDirection) const;
    // XP2 declaration 0x2de4830
    int GetRiverEdgeIndex(int iPlotIndex1, int iPlotIndex2) const;
    // XP2 declaration 0x2de4640
    bool IsPlotInFloodplain(int iPlotIndex) const;
    // XP2 declaration 0x2de48d0
    int ValidatePlotInRiver(int iPlotIndex) const;
    // XP2 declaration 0x2de3fa0
    void Read(::Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x2de3ee0
    void Write(::Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x2de44b0
    void DoTurn(int iCurrentTurn);
    // XP2 declaration 0x2dea3e0
    AutoVariableString toString() const;
protected:
    // XP2 declaration 0x2de4920
    bool InsertEdge(int iPlotIndex, GameCore::DirectionTypes eDirection, int iIndex);
    // XP2 declaration 0x2de4960
    bool InsertEdge(int iPlotIndex1, int iPlotIndex2, int iIndex);
    // XP2 declaration 0x2de4b10
    bool RemoveEdge(int iPlotIndex, GameCore::DirectionTypes eDirection);
    // XP2 declaration 0x2de4a90
    bool RemoveEdge(int iPlotIndex1, int iPlotIndex2);
    // XP2 declaration 0x2de4b40
    bool AddPlot(int iPlotIndex);
    // XP2 declaration 0x2de4ba0
    bool RemovePlot(int iPlotIndex);
    // XP2 declaration 0x2de4a10
    void RebuildPlotList();
};

} // namespace GameCore::Map::River

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class UnitID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Trade { class Graph; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int16.hpp"

namespace GameCore::Trade {

struct Vertex {
    friend class Graph;
    enum class VertexTypes : int16 { NO_VERTEX = -1, VERTEX_CITY = 0, VERTEX_UNIT = 1, VERTEX_PLOT = 2, };
private:
    GameCore::Trade::Vertex::VertexTypes m_eType;
    int m_iData1;
    int m_iData2;
public:
    // XP2 declaration 0x2bf8520
    Vertex();
    // XP2 declaration 0x2bfe340
    bool operator==(const GameCore::Trade::Vertex & rhs) const;
    bool operator!=(const GameCore::Trade::Vertex &) const;
    // XP2 declaration 0x2bf7f10
    void Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2bf7f90
    void Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2bf8530
    bool IsValid() const;
    // XP2 declaration 0x2bf8540
    size_t GetHash() const;
    // XP2 declaration 0x2bf8580
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x2bf85e0
    Vertex(GameCore::Trade::Vertex::VertexTypes eType);
    // XP2 declaration 0x2bf85f0
    Vertex(GameCore::Player::CityID kCityID);
    // XP2 declaration 0x2bf8620
    Vertex(GameCore::Player::UnitID kUnitID);
    // XP2 declaration 0x2bf8650
    Vertex(GameCore::PlotCoord kPlotCoord);
    // XP2 declaration 0x2bf8670
    Vertex(GameCore::Trade::Vertex::VertexTypes eType, int iData1, int iData2);
    // XP2 declaration 0x2bf8680
    GameCore::PlayerTypes GetPlayer() const;
    // XP2 declaration 0x2bf86d0
    GameCore::Player::CityID AsCityID() const;
    // XP2 declaration 0x2bf86f0
    GameCore::Player::UnitID AsUnitID() const;
    // XP2 declaration 0x2bf8710
    GameCore::PlotCoord AsPlotCoord() const;
    // XP2 declaration 0x2bf8730
    bool HasActiveTradingPost(GameCore::PlayerTypes ePlayer) const;
};

} // namespace GameCore::Trade

class FAutoArchive;
namespace GameCore::Pathfinder { class ResultNodeArray; }
namespace GameCore::Trade { class Graph; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"

namespace GameCore::Trade {

struct Edge {
    friend class Graph;
private:
    FAutoArchiveClassContainer<GameCore::Trade::Edge> m_syncArchive;
    FAutoVariable<int, GameCore::Trade::Edge> m_iID;
    FAutoVariable<GameCore::Trade::Route, GameCore::Trade::Edge> m_kMostRecentRoute;
    FAutoVariable<bool, GameCore::Trade::Edge> m_bHasActiveRoute;
    FAutoVariable<int, GameCore::Trade::Edge> m_iRoutesStarted;
    FAutoVariable<int, GameCore::Trade::Edge> m_iRoutesCompleted;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Trade::Edge> m_vMostRecentPath;
    FAutoVariable<int, GameCore::Trade::Edge> m_iPathTraversalIndex;
    FAutoVariable<bool, GameCore::Trade::Edge> m_bPathTraversalGoingForward;
    FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge> m_kFromVertex;
    FAutoVariable<GameCore::Trade::Vertex, GameCore::Trade::Edge> m_kToVertex;
public:
    // XP2 declaration 0x2bf8780
    Edge();
    // XP2 declaration 0x2bf8c30
    ~Edge();
    // XP2 declaration 0x2bf8cc0
    Edge(const GameCore::Trade::Edge & rhs);
    // XP2 declaration 0x2bf9100
    GameCore::Trade::Edge & operator=(const GameCore::Trade::Edge & rhs);
    // XP2 declaration 0x2bf9110
    GameCore::Trade::Edge & Assign(const GameCore::Trade::Edge & rhs);
    // XP2 declaration 0x2bf8150
    void Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2bf83c0
    void Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2bf91c0
    bool IsValid() const;
    // XP2 declaration 0x2bf9210
    int AdvancePathToNextPlot();
    // XP2 declaration 0x2bf84e0
    void AttachAutoArchive();
    // XP2 declaration 0x2bfcc80
    int GetID();
    // XP2 declaration 0x2bf94a0
    void AddNewPathFromCacheResult(const GameCore::Pathfinder::ResultNodeArray & kReversePath);
private:
    // XP2 declaration 0x2bf92f0
    void Initialize(int iID, const GameCore::Trade::Vertex & fromVertex, const GameCore::Trade::Vertex & toVertex);
    // XP2 declaration 0x2bf9350
    void AddNewRoute(const GameCore::Trade::Route & tradeRoute);
    // XP2 declaration 0x2bf9400
    void RemoveCurrentRoute();
    // XP2 declaration 0x2bf9460
    void AddNewPath(const GameCore::Trade::PlotIndexArray & pathPlots);
    // XP2 declaration 0x2bf9570
    FAutoArchive & GetAutoArchive();
};

} // namespace GameCore::Trade

namespace GameCore::Trade { struct Edge; }
namespace GameCore::Trade { class MovementPathFinder; }

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Trade {

class PathfinderCachingJob : public ::Platform::Job {
public:
    struct WorkEntry;
private:
    using WorkEntryArray = ::Types::Vector<GameCore::Trade::PathfinderCachingJob::WorkEntry, ::Types::LinearAlloc::Default<1, 0> >;
    using WorkEntryInUseArray = ::Types::Vector<std::int64_t, ::Types::LinearAlloc::Default<1, 0> >;
public:
    struct WorkEntry {
        GameCore::PlayerTypes m_eOriginPlayer;
        GameCore::PlotCoord m_kOrigin;
        GameCore::PlotCoord m_kDestination;
        GameCore::Trade::Edge * m_pkEdge;
    };
private:
    GameCore::Trade::PathfinderCachingJob::WorkEntryArray * m_pkWorkEntries;
    GameCore::Trade::PathfinderCachingJob::WorkEntryInUseArray * m_pkWorkInUseEntries;
    GameCore::Pathfinder::ResultNodeArray m_kResults;
public:
    // XP2 declaration 0x2bf9580
    PathfinderCachingJob();
    // XP2 declaration 0x2bf95d0
    // XP2 declaration 0x2bf9600
    virtual ~PathfinderCachingJob() {}
    // XP2 declaration 0x2bf9620
    void Initialize(GameCore::Trade::PathfinderCachingJob::WorkEntryArray * pkWorkEntries, GameCore::Trade::PathfinderCachingJob::WorkEntryInUseArray * pkInUseEntries);
    // XP2 declaration 0x2bf9630
    virtual void Execute(const uint32 threadID);
    // XP2 declaration 0x2bf96e0
    void Execute(GameCore::Trade::MovementPathFinder * pkPathfinder, GameCore::Trade::PathfinderCachingJob::WorkEntry & kEntry);
};

} // namespace GameCore::Trade

namespace GameCore::Trade { struct Vertex; }

struct VertexToIndex {
    // XP2 declaration 0x2bfed20
    static uint32 Hash(const GameCore::Trade::Vertex & kVert);
};

class FAutoArchive;
class FAutoArchiveHeader;
class FAutoVariableBase;
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class UnitID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Trade { struct CityRouteInfo; }
namespace GameCore::Trade { struct Edge; }
namespace GameCore::Trade { class Route; }
namespace GameCore::Unit::Operations { class MakeTradeRoute; }
namespace Platform { class Job; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }
struct VertexToIndex;

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Trade { class Graph; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Trade::Graph &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Trade::Graph &);
}

namespace GameCore::Trade {

class Graph {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Trade::Graph &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Trade::Graph &);
    friend class GameCore::Unit::Operations::MakeTradeRoute;
    using InnerMap = ::Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge *, VertexToIndex, 51, 0>;
    using OuterMap = eastl::hash_map<GameCore::Trade::Vertex, ::Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge *, VertexToIndex, 51, 0>, eastl::hash<GameCore::Trade::Vertex>, eastl::equal_to<GameCore::Trade::Vertex>, eastl::allocator, false>;
    using IDMap = ::Types::HashTable<GameCore::Trade::Edge *, 51, 0>;
    FAutoArchiveClassContainer<GameCore::Trade::Graph> m_syncArchive;
    FAutoVariable<int, GameCore::Trade::Graph> m_iTotalEdgesCreated;
    ::Types::BlockAllocator<GameCore::Trade::Edge, 4096, ::Platform::StaticHeapAllocator<51, 0>, 8> m_kEdgeAlloc;
    GameCore::Trade::Graph::IDMap m_kEdgeMap;
    GameCore::Trade::Graph::OuterMap m_kOriginMap;
    GameCore::Trade::Graph::OuterMap m_kDestinationMap;
    ::Platform::JobSet m_kJobs;
    ::Platform::JobListHandle m_kJobList;
public:
    // XP2 declaration 0x2bf9740
    Graph();
    // XP2 declaration 0x2bf9940
    ~Graph();
    Graph(const GameCore::Trade::Graph &);
    GameCore::Trade::Graph & operator=(const GameCore::Trade::Graph &);
    // XP2 declaration 0x2bf99a0
    void Initialize();
    // XP2 declaration 0x2bf9aa0
    void Uninitialize();
    // XP2 declaration 0x2bf9ad0
    void RemoveRouteByCityPair(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity, GameCore::Trade::CityRouteInfo & removedRoute);
    // XP2 declaration 0x2bf9c20
    void RemoveRoutesByPlayerPair(GameCore::PlayerTypes fromPlayer, GameCore::PlayerTypes toPlayer, GameCore::Trade::CityRouteInfoArray & removedRoutes);
    // XP2 declaration 0x2bf9dc0
    void RemoveRouteByUnit(GameCore::Player::UnitID unit, GameCore::Trade::CityRouteInfo & removedRoute);
    // XP2 declaration 0x2bf9f00
    void RemoveRoutesByCity(GameCore::Player::CityID city, GameCore::Trade::CityRouteInfoArray & removedRoutes);
    // XP2 declaration 0x2bfa0c0
    void RemoveRoutesByPlayer(GameCore::PlayerTypes player, GameCore::Trade::CityRouteInfoArray & removedRoutes);
    // XP2 declaration 0x2bfa270
    bool HasActiveRoute(int plotIndex) const;
    // XP2 declaration 0x2bfa340
    uint64 GetPlotRouteConnectivity(GameCore::PlotCoord kPlot) const;
    // XP2 declaration 0x2bfa860
    void IterateRoutes(const std::function<void (const GameCore::Trade::Route &)> & fnCallback) const;
    // XP2 declaration 0x2bfa910
    void IterateOutgoingRoutes(GameCore::Player::CityID fromCity, const std::function<void (const GameCore::Trade::Route &)> & fnCallback) const;
    // XP2 declaration 0x2bfaa70
    void IterateIncomingRoutes(GameCore::Player::CityID toCity, const std::function<void (const GameCore::Trade::Route &)> & fnCallback) const;
    // XP2 declaration 0x2bfabd0
    int CountOutgoingRoutes(GameCore::Player::CityID fromCity) const;
    // XP2 declaration 0x2bfad00
    int CountIncomingRoutes(GameCore::Player::CityID toCity) const;
    // XP2 declaration 0x2bfae30
    GameCore::FixedPoint CountOutgoingRoutesYield(GameCore::Player::CityID fromCity, GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2bfafb0
    GameCore::FixedPoint CountIncomingRoutesYield(GameCore::Player::CityID toCity, GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2bfb130
    void UpdatePathsFromCity(GameCore::Player::CityID fromCity);
    // XP2 declaration 0x2bfb680
    void AddRouteToCity(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity, const GameCore::Trade::Route & tradeRoute);
    // XP2 declaration 0x2bfb740
    bool HasRouteToCity(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity) const;
    // XP2 declaration 0x2bfb7c0
    bool HasRouteToCity(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity, GameCore::Player::UnitID traderUnit) const;
    // XP2 declaration 0x2bfb890
    GameCore::Trade::Route * EditRoute(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity);
    // XP2 declaration 0x2bfb930
    const GameCore::Trade::Route * GetRoute(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity) const;
    // XP2 declaration 0x2bfb9d0
    int CountRouteToCityStarts(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity) const;
    // XP2 declaration 0x2bfba60
    int CountRouteToCityCompletions(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity) const;
    // XP2 declaration 0x2bfbaf0
    void AddPathToCity(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity, const GameCore::Trade::PlotIndexArray & pathPlots);
    // XP2 declaration 0x2bfbbe0
    const GameCore::Trade::PlotIndexArray * GetPathToCity(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity) const;
    // XP2 declaration 0x2bfbc80
    FAutoArchive * CreateEdge(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData);
    // XP2 declaration 0x2bfbdc0
    bool DestroyEdge(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x2bfbec0
    void EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase);
private:
    // XP2 declaration 0x2bfc1d0
    const GameCore::Trade::Edge * GetEdge(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity) const;
    // XP2 declaration 0x2bfc2d0
    GameCore::Trade::Edge * EditEdge(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity);
    // XP2 declaration 0x2bfc3d0
    GameCore::Trade::Edge * AddEdge(GameCore::Player::CityID fromCity, GameCore::Player::CityID toCity);
    // XP2 declaration 0x2bfc240
    const GameCore::Trade::Edge * GetEdge(GameCore::Trade::Vertex fromVertex, GameCore::Trade::Vertex toVertex) const;
    // XP2 declaration 0x2bfc340
    GameCore::Trade::Edge * EditEdge(GameCore::Trade::Vertex fromVertex, GameCore::Trade::Vertex toVertex);
    // XP2 declaration 0x2bfc5f0
    GameCore::Trade::Edge * EditEdge(int iID);
    // XP2 declaration 0x2bfc440
    GameCore::Trade::Edge * AddEdge(GameCore::Trade::Vertex fromVertex, GameCore::Trade::Vertex toVertex);
    // XP2 declaration 0x2bfbe00
    bool RemoveEdgeByID(int iID);
    // XP2 declaration 0x2bf99c0
    void Clear();
    // XP2 declaration 0x2bfac10
    int CountOutgoingRoutes(GameCore::Trade::Vertex fromVertex) const;
    // XP2 declaration 0x2bfad40
    int CountIncomingRoutes(GameCore::Trade::Vertex toVertex) const;
    // XP2 declaration 0x2bfae90
    GameCore::FixedPoint CountOutgoingRoutesYield(GameCore::Trade::Vertex fromVertex, GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2bfb010
    GameCore::FixedPoint CountIncomingRoutesYield(GameCore::Trade::Vertex toVertex, GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2bfb180
    void UpdatePaths(GameCore::Trade::Vertex fromVertex, GameCore::PlayerTypes fromPlayer);
    // XP2 declaration 0x2bfb700
    void AddRoute(GameCore::Trade::Vertex fromVertex, GameCore::Trade::Vertex toVertex, const GameCore::Trade::Route & tradeRoute);
    // XP2 declaration 0x2bfb900
    GameCore::Trade::Route * EditRoute(GameCore::Trade::Vertex fromVertex, GameCore::Trade::Vertex toVertex);
    // XP2 declaration 0x2bfb9a0
    const GameCore::Trade::Route * GetRoute(GameCore::Trade::Vertex fromVertex, GameCore::Trade::Vertex toVertex) const;
    // XP2 declaration 0x2bfb7b0
    bool HasRoute(GameCore::Trade::Vertex fromVertex, GameCore::Trade::Vertex toVertex) const;
    // XP2 declaration 0x2bfb850
    bool HasRoute(GameCore::Trade::Vertex fromVertex, GameCore::Trade::Vertex toVertex, GameCore::Player::UnitID traderUnit) const;
    // XP2 declaration 0x2bfba40
    int CountRouteStarts(GameCore::Trade::Vertex fromVertex, GameCore::Trade::Vertex toVertex) const;
    // XP2 declaration 0x2bfbad0
    int CountRouteCompletions(GameCore::Trade::Vertex fromVertex, GameCore::Trade::Vertex toVertex) const;
    // XP2 declaration 0x2bfbb70
    void AddPath(GameCore::Trade::Vertex fromVertex, GameCore::Trade::Vertex toVertex, const GameCore::Trade::PlotIndexArray & pathPlots);
    // XP2 declaration 0x2bfbc50
    const GameCore::Trade::PlotIndexArray * GetPath(GameCore::Trade::Vertex fromVertex, GameCore::Trade::Vertex toVertex) const;
    // XP2 declaration 0x2bfc680
    bool HasPath(GameCore::Trade::Vertex fromVertex, GameCore::Trade::Vertex toVertex) const;
    // XP2 declaration 0x2bfc690
    bool Validate() const;
    // XP2 declaration 0x2bfc610
    void SubmitJob(::Platform::Job & job, const char * pszJobName);
    // XP2 declaration 0x2bfc660
    void RunJobs();
    // XP2 declaration 0x2bfc670
    void WaitForJobs();
};

inline Vertex::Vertex() : m_eType(VertexTypes::NO_VERTEX) {}
}

namespace GameCore::Trade {
inline bool Vertex::operator==(const Vertex & rhs) const {
    return m_eType == rhs.m_eType && m_iData1 == rhs.m_iData1 && m_iData2 == rhs.m_iData2;
}
}
namespace GameCore::Trade {
inline Vertex::Vertex(Vertex::VertexTypes eType)
    : m_eType(eType), m_iData1(-1), m_iData2(-1) {}
}
namespace GameCore::Trade {
inline Vertex::Vertex(Player::CityID kCityID)
    : m_eType(VertexTypes::VERTEX_CITY), m_iData1(static_cast<int>(kCityID.GetPlayer())), m_iData2(kCityID.GetID()) {}
}
namespace GameCore::Trade {
inline Vertex::Vertex(Player::UnitID kUnitID)
    : m_eType(VertexTypes::VERTEX_UNIT), m_iData1(static_cast<int>(kUnitID.GetPlayer())), m_iData2(kUnitID.GetID()) {}
}
namespace GameCore::Trade {
inline Vertex::Vertex(PlotCoord kPlotCoord)
    : m_eType(VertexTypes::VERTEX_PLOT), m_iData1(kPlotCoord.x), m_iData2(kPlotCoord.y) {}
}
namespace GameCore::Trade {
inline Vertex::Vertex(Vertex::VertexTypes eType, int iData1, int iData2)
    : m_eType(eType), m_iData1(iData1), m_iData2(iData2) {}
}

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

inline int GameCore::Trade::Edge::GetID() { return m_iID.get(); }

namespace GameCore::Trade {
inline GameCore::Trade::Edge & Edge::operator=(const GameCore::Trade::Edge & other) { return Assign(other); }
}

namespace GameCore::Trade {
inline PathfinderCachingJob::PathfinderCachingJob() : m_pkWorkEntries(nullptr), m_pkWorkInUseEntries(nullptr) {}
}

#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Trade_MovementPathfinder.h"
namespace GameCore::Trade {
inline void PathfinderCachingJob::Execute(MovementPathFinder * pkPathfinder, PathfinderCachingJob::WorkEntry & kEntry) {
    if (pkPathfinder && Movement::TestPath(pkPathfinder, kEntry.m_eOriginPlayer, kEntry.m_kOrigin,
                                           kEntry.m_kDestination, 0, &m_kResults) && kEntry.m_pkEdge)
        kEntry.m_pkEdge->AddNewPathFromCacheResult(m_kResults);
}
}

// Linux XP2 RVA 0x2bfed20
inline uint32 VertexToIndex::Hash(const GameCore::Trade::Vertex& kVert) {
    return Types::Indexing::uint64ToIndex::Hash(kVert.GetHash());
}

// Linux XP2 RVA 0x2bfe2e0
inline std::size_t eastl::hash<GameCore::Trade::Vertex>::operator()(
    const GameCore::Trade::Vertex& kVert) const {
    return kVert.GetHash();
}

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::Trade {
inline Edge * Graph::AddEdge(Player::CityID fromCity, Player::CityID toCity) {
    return AddEdge(Vertex(fromCity), Vertex(toCity));
}
}
namespace GameCore::Trade {
inline Edge * Graph::EditEdge(int iID) {
    Edge* edge = nullptr;
    m_kEdgeMap.Find(iID, &edge);
    return edge;
}
}
namespace GameCore::Trade {
inline Edge * Graph::EditEdge(Vertex fromVertex, Vertex toVertex) {
    auto it = m_kOriginMap.find(fromVertex);
    if (it != m_kOriginMap.end()) {
        Edge* edge = nullptr;
        it->second.Find(toVertex, &edge);
        return edge;
    }
    return nullptr;
}
}

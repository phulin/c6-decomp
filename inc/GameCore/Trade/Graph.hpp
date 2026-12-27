#pragma once

#include "Libraries.hpp"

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

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Trade/CityRouteInfoArray.hpp"
#include "GameCore/Trade/PlotIndexArray.hpp"
#include "GameCore/Trade/Vertex.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Platform/JobListHandle.hpp"
#include "Platform/JobSet.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "Types/BlockAllocator.hpp"
#include "Types/HashMap.hpp"
#include "Types/HashTable.hpp"
#include "uint64.hpp"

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
    ~Graph() = default;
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

} // namespace GameCore::Trade

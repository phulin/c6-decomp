#include "CivTech/Libs/Serialization/Common/Serialization_HeapStreams.parts/HeapMemoryOStream.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Reconstruction/inc/Serialization/MemoryIStream.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Trade/Edge.cpp.h"
#include "au/Serialization/GameCore/Trade/Graph.cpp.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/src/Types/BitwiseHash.inl"
#include "au/GameCore/Trade/Vertex.cpp.h"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.parts/JobSet.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "Reconstruction/inc/FAutoVariableBase.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Trade_MovementPathfinder.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/VertexToIndex.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "au/GameCore/Trade/Graph.cpp.h"
#include "Reconstruction/src/Platform/JobManager.hpp"
#include "au/GameCore/Trade/PathfinderCachingJob.cpp.h"
#include "Reconstruction/src/Platform/CompareExchange.hpp"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "au/Types/HashInstances.cpp.h"

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf83c0
void Edge::Read(Serialization::IStream& loadFrom) {
    int iVersion;
    loadFrom >> iVersion;
    loadFrom >> m_iID;
    loadFrom >> m_kMostRecentRoute;
    loadFrom >> m_bHasActiveRoute;
    loadFrom >> m_iRoutesStarted;
    loadFrom >> m_iRoutesCompleted;
    loadFrom >> m_vMostRecentPath;
    if (iVersion == 2) {
        PlotIndexFixedArray kCachingJobResult;
        Serialization::ReadVersioned(loadFrom, kCachingJobResult, iVersion, 2, kCachingJobResult);
    }
    loadFrom >> m_iPathTraversalIndex;
    loadFrom >> m_bPathTraversalGoingForward;
    loadFrom >> m_kFromVertex;
    loadFrom >> m_kToVertex;
}

// Linux XP2 RVA 0x2bf8780
Edge::Edge()
    : m_syncArchive(*this, AutoVariableString("Trade::Edge"), AutoVariable::GetSyncManager()),
      m_iID(AutoVariableString("m_iID"), m_syncArchive, -1, false),
      m_kMostRecentRoute(AutoVariableString("m_kMostRecentRoute"), m_syncArchive),
      m_bHasActiveRoute(AutoVariableString("m_bHasActiveRoute"), m_syncArchive, false, false),
      m_iRoutesStarted(AutoVariableString("m_iRoutesStarted"), m_syncArchive, 0, false),
      m_iRoutesCompleted(AutoVariableString("m_iRoutesCompleted"), m_syncArchive, 0, false),
      m_vMostRecentPath(AutoVariableString("m_vMostRecentPath"), m_syncArchive),
      m_iPathTraversalIndex(AutoVariableString("m_iPathTraversalIndex"), m_syncArchive, 0, false),
      m_bPathTraversalGoingForward(AutoVariableString("m_bPathTraversalGoingForward"), m_syncArchive, false, false),
      m_kFromVertex(AutoVariableString("m_kFromVertex"), m_syncArchive),
      m_kToVertex(AutoVariableString("m_kToVertex"), m_syncArchive) {
    m_kFromVertex.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(&Manager::EdgeVertexesChanged));
    m_kToVertex.SetDeltaDesyncCallback(
        fastdelegate::FastDelegate1<FAutoVariableBase*, void>(&Manager::EdgeVertexesChanged));
}

// Linux XP2 RVA 0x2bf8cc0
Edge::Edge(const GameCore::Trade::Edge& rhs)
    : m_syncArchive(*this, AutoVariableString("Trade::Edge"), AutoVariable::GetSyncManager()),
      m_iID(AutoVariableString("m_iID"), m_syncArchive, -1, false),
      m_kMostRecentRoute(AutoVariableString("m_kMostRecentRoute"), m_syncArchive),
      m_bHasActiveRoute(AutoVariableString("m_bHasActiveRoute"), m_syncArchive, false, false),
      m_iRoutesStarted(AutoVariableString("m_iRoutesStarted"), m_syncArchive, 0, false),
      m_iRoutesCompleted(AutoVariableString("m_iRoutesCompleted"), m_syncArchive, 0, false),
      m_vMostRecentPath(AutoVariableString("m_vMostRecentPath"), m_syncArchive),
      m_iPathTraversalIndex(AutoVariableString("m_iPathTraversalIndex"), m_syncArchive, 0, false),
      m_bPathTraversalGoingForward(AutoVariableString("m_bPathTraversalGoingForward"), m_syncArchive, false, false),
      m_kFromVertex(AutoVariableString("m_kFromVertex"), m_syncArchive),
      m_kToVertex(AutoVariableString("m_kToVertex"), m_syncArchive) {
    *this = rhs;
}

// Linux XP2 RVA 0x2bf92f0
void Edge::Initialize(int iID, const Vertex & fromVertex, const Vertex & toVertex) {
    m_iID = iID;
    m_kFromVertex = fromVertex;
    m_kToVertex = toVertex;
    AttachAutoArchive();
}

// Linux XP2 RVA 0x2bf9350
void Edge::AddNewRoute(const Route & tradeRoute) {
    if (m_bHasActiveRoute.get()) return;
    m_kMostRecentRoute = tradeRoute;
    m_iPathTraversalIndex = 0;
    m_bHasActiveRoute = true;
    m_bPathTraversalGoingForward = true;
    ++m_iRoutesStarted;
}

// Linux XP2 RVA 0x2bf9400
void Edge::RemoveCurrentRoute() {
    if (!m_bHasActiveRoute.get()) return;
    m_bHasActiveRoute = false;
    ++m_iRoutesCompleted;
}

// Linux XP2 RVA 0x2bf94a0
void Edge::AddNewPathFromCacheResult(const Pathfinder::ResultNodeArray & kReversePath) {
    auto& path = m_vMostRecentPath.edit();
    path.clear();
    if (kReversePath.size() <= 1) return;
    path.reserve(kReversePath.size() - 1);
    const auto& map = Map::GetInstance();
    for (int i = static_cast<int>(kReversePath.size() - 1); i >= 0; --i) {
        const auto location = kReversePath.at(i).GetLocation();
        if (map.IsPlot(location)) path.push_back(map.GetPlotIndex(location));
    }
}

// Linux XP2 RVA 0x2bf9210
int Edge::AdvancePathToNextPlot() {
    if (!IsValid() || !m_bHasActiveRoute.get()) return -1;
    if (m_vMostRecentPath.get().empty() || m_iPathTraversalIndex.get() < 0) return -1;
    if (static_cast<unsigned>(m_iPathTraversalIndex.get()) == m_vMostRecentPath.get().size() - 1)
        m_bPathTraversalGoingForward = false;
    if (!m_iPathTraversalIndex.get()) m_bPathTraversalGoingForward = true;
    const int pathDelta = m_bPathTraversalGoingForward.get() ? 1 : -1;
    m_iPathTraversalIndex += pathDelta;
    return m_vMostRecentPath.get().at(m_iPathTraversalIndex.get());
}

// Linux XP2 RVA 0x2bf8150
void Edge::Write(Serialization::OStream& out) const {
    const int version = 3;
    out << version;
    out << m_iID;
    out << m_kMostRecentRoute;
    out << m_bHasActiveRoute;
    out << m_iRoutesStarted;
    out << m_iRoutesCompleted;
    out << m_vMostRecentPath;
    out << m_iPathTraversalIndex;
    out << m_bPathTraversalGoingForward;
    out << m_kFromVertex;
    out << m_kToVertex;
}

// Linux XP2 RVA 0x2bf9110
Edge& Edge::Assign(const Edge& rhs) {
    Serialization::HeapMemoryOStream<Platform::c_eMPoolGameCore, 0, 1024> out;
    rhs.Write(out);
    Serialization::MemoryIStream in;
    in.Open(out.GetBytes(), out.GetOffset());
    Read(in);
    return *this;
}

} // namespace GameCore::Trade

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Trade {
Edge::~Edge() = default;
}

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2bf7fe0
OStream& operator<<(OStream& stream, const GameCore::Trade::Graph& value) {
    stream << CurrentVersion;
    stream << value.m_iTotalEdgesCreated;
    stream << static_cast<int>(value.m_kOriginMap.size());

    for (auto outer = value.m_kOriginMap.begin(); outer != value.m_kOriginMap.end(); ++outer) {
        outer->first.Write(stream);
        stream << static_cast<int>(outer->second.size());
        for (auto edge = outer->second.begin(); edge != outer->second.end(); ++edge) {
            edge.key().Write(stream);
            edge.value()->Write(stream);
        }
    }
    return stream;
}

// Linux XP2 RVA 0x2bf8210
IStream& operator>>(IStream& stream, GameCore::Trade::Graph& value) {
    int version;
    stream >> version;
    stream >> value.m_iTotalEdgesCreated;

    int outerCount;
    stream >> outerCount;
    for (int i = 0; i < outerCount; ++i) {
        GameCore::Trade::Vertex origin;
        origin.Read(stream);
        auto* originEntry = value.m_kOriginMap.insert(origin).first.operator->();

        int edgeCount;
        stream >> edgeCount;
        for (int j = 0; j < edgeCount; ++j) {
            GameCore::Trade::Vertex destination;
            destination.Read(stream);

            GameCore::Trade::Edge* edge = value.m_kEdgeAlloc.Alloc();
            edge->Read(stream);
            edge->AttachAutoArchive();
            value.m_kEdgeMap.Set(edge->GetID(), edge);
            originEntry->second.Set(destination, edge);
            value.m_kDestinationMap.insert(destination).first->second.Set(origin, edge);
        }
    }
    return stream;
}

} // namespace Serialization

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf8680
PlayerTypes Vertex::GetPlayer() const {
    if (m_eType == VertexTypes::VERTEX_CITY || m_eType == VertexTypes::VERTEX_UNIT)
        return static_cast<PlayerTypes>(m_iData1);
    if (m_eType == VertexTypes::VERTEX_PLOT) {
        const auto* plot = Context::Globals::GetMap()->GetPlotAtHex(m_iData1, m_iData2);
        if (plot) return plot->GetOwner();
    }
    return PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2bf86d0
Player::CityID Vertex::AsCityID() const {
    return Player::CityID(static_cast<PlayerTypes>(m_iData1), m_iData2);
}

// Linux XP2 RVA 0x2bf86f0
Player::UnitID Vertex::AsUnitID() const {
    return Player::UnitID(static_cast<PlayerTypes>(m_iData1), m_iData2);
}

// Linux XP2 RVA 0x2bf8710
PlotCoord Vertex::AsPlotCoord() const {
    return PlotCoord(m_iData1, m_iData2);
}

// Linux XP2 RVA 0x2bf8730
bool Vertex::HasActiveTradingPost(PlayerTypes ePlayer) const {
    if (m_eType != VertexTypes::VERTEX_CITY) return false;
    const auto* city = City::CManager::GetCity(AsCityID());
    return city && city->GetTrade().HasActiveTradingPost(ePlayer);
}

// Linux XP2 RVA 0x2bf7f10
void Vertex::Write(::Serialization::OStream & saveTo) const {
    const int version = 1;
    saveTo << version;
    saveTo << static_cast<int>(m_eType);
    saveTo << m_iData1;
    saveTo << m_iData2;
}

// Linux XP2 RVA 0x2bf7f90
void Vertex::Read(::Serialization::IStream & loadFrom) {
    int version, type;
    loadFrom >> version;
    loadFrom >> type;
    m_eType = static_cast<VertexTypes>(type);
    loadFrom >> m_iData1;
    loadFrom >> m_iData2;
}

} // namespace GameCore::Trade

// Linux XP2 RVA 0x2bfc9c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Trade::Vertex & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#ifdef _MSC_VER
namespace Types {

// Linux XP2 0x2c04380. Preserve the probe sequence, including empty slots.
// The graph owns the edges, so copies of the index share their edge pointers.
template<>
HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0>::HashMap(
    const HashMap& rhs) : BASE_TYPE(), m_fMaxLoadFactor(rhs.m_fMaxLoadFactor) {
    m_nCapacity = rhs.m_nCapacity;
    m_nElements = rhs.m_nElements;
    m_nMaxProbe = rhs.m_nMaxProbe;
    if (!m_nCapacity) return;
    const char* file = C6_SRC_TYPES("Types_HashTable.h");
    std::unique_ptr<INTERNAL_VALUE_T[]> values(new (Platform::GetMemBlockType(), file,
        1793, 51, 0) INTERNAL_VALUE_T[m_nCapacity]);
    m_pHashes = new (Platform::GetMemBlockType(), file, 1794, 51, 0) uint[m_nCapacity];
    m_pValues = values.release();
    for (uint j = 0; j < m_nCapacity; ++j) m_pHashes[j] = rhs.m_pHashes[j];
    for (uint j = 0; j < m_nCapacity; ++j) m_pValues[j] = rhs.m_pValues[j];
}

} // namespace Types
#endif

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf9740
Graph::Graph()
    : m_syncArchive(*this, AutoVariableString("Trade::Graph"), AutoVariable::GetSyncManager()),
      m_iTotalEdgesCreated(AutoVariableString("m_iTotalEdgesCreated"), m_syncArchive, 0, false),
      m_kEdgeAlloc(Platform::StaticHeapAllocator<51, 0>()),
      m_kEdgeMap(),
      m_kOriginMap(51, eastl::hash<Vertex>(), eastl::equal_to<Vertex>(), eastl::allocator("EASTL hash_map")),
      m_kDestinationMap(51, eastl::hash<Vertex>(), eastl::equal_to<Vertex>(), eastl::allocator("EASTL hash_map")),
      m_kJobs(),
      m_kJobList(0) {
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes(-1), 0, Player::ComponentID::GAME_TRADEGRAPH).GetBits());
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x2bf99a0
void Graph::Initialize() {
    Clear();
    m_kJobList = Platform::JobManager::CreateJobList();
}

// Linux XP2 RVA 0x2bf9aa0
void Graph::Uninitialize() {
    Clear();
    Platform::JobManager::FreeJobList(m_kJobList);
    m_kJobList = 0;
}

// Linux XP2 RVA 0x2bfa910
void Graph::IterateOutgoingRoutes(Player::CityID fromCity, const std::function<void (const Route &)> & fnCallback) const {
    auto it = m_kOriginMap.find(Vertex(fromCity));
    if (!(it != m_kOriginMap.end())) return;
    for (auto entry = it->second.begin(); entry != it->second.end(); ++entry) {
        const auto* edge = entry.value();
        if (edge->m_bHasActiveRoute.get() && it->first.m_eType == Vertex::VertexTypes::VERTEX_CITY &&
            entry.key().m_eType == Vertex::VertexTypes::VERTEX_CITY)
            fnCallback(edge->m_kMostRecentRoute.get());
    }
}

// Linux XP2 RVA 0x2bfaa70
void Graph::IterateIncomingRoutes(Player::CityID toCity, const std::function<void (const Route &)> & fnCallback) const {
    auto it = m_kDestinationMap.find(Vertex(toCity));
    if (!(it != m_kDestinationMap.end())) return;
    for (auto entry = it->second.begin(); entry != it->second.end(); ++entry) {
        const auto* edge = entry.value();
        if (edge->m_bHasActiveRoute.get() && it->first.m_eType == Vertex::VertexTypes::VERTEX_CITY &&
            entry.key().m_eType == Vertex::VertexTypes::VERTEX_CITY)
            fnCallback(edge->m_kMostRecentRoute.get());
    }
}

// Linux XP2 RVA 0x2bfabd0
int Graph::CountOutgoingRoutes(Player::CityID fromCity) const {
    return CountOutgoingRoutes(Vertex(fromCity));
}

// Linux XP2 RVA 0x2bfad00
int Graph::CountIncomingRoutes(Player::CityID toCity) const {
    return CountIncomingRoutes(Vertex(toCity));
}

// Linux XP2 RVA 0x2bfae30
FixedPoint Graph::CountOutgoingRoutesYield(Player::CityID fromCity, YieldTypes yield) const {
    return CountOutgoingRoutesYield(Vertex(fromCity), yield);
}

// Linux XP2 RVA 0x2bfafb0
FixedPoint Graph::CountIncomingRoutesYield(Player::CityID toCity, YieldTypes yield) const {
    return CountIncomingRoutesYield(Vertex(toCity), yield);
}

// Linux XP2 RVA 0x2bfb130
void Graph::UpdatePathsFromCity(Player::CityID fromCity) {
    UpdatePaths(Vertex(fromCity), fromCity.GetOwner());
}

// Linux XP2 RVA 0x2bfa340
uint64 Graph::GetPlotRouteConnectivity(PlotCoord kPlot) const {
    uint64 nConnectivityMask = 0;
    const Map::Instance * pkMap = Context::Globals::GetMap();
    int iMapWidth = pkMap->GetGridWidth();
    int iMapHeight = pkMap->GetGridHeight();
    bool bMapWrapX = pkMap->IsWrapX();
    bool bMapWrapY = pkMap->IsWrapY();
    int nPlotIndex = Context::Globals::GetMap()->GetPlotIndex(kPlot);

    for (Edge * pEdge : m_kEdgeMap) {
        const PlotIndexArray & path = pEdge->m_vMostRecentPath.get();
        for (uint iPlot = 0; iPlot < path.size(); ++iPlot) {
            if (path[iPlot] != nPlotIndex) continue;
            if (pEdge->m_iRoutesCompleted == 0) {
                if (!pEdge->m_bHasActiveRoute.get()) continue;
                if (pEdge->m_bPathTraversalGoingForward.get() &&
                    iPlot >= static_cast<uint>(pEdge->m_iPathTraversalIndex.get())) continue;
            }

            if (iPlot == 0 && path.size() != 1) {
                PlotCoord kNextCoord = pkMap->GetPlotXY(path[iPlot + 1]);
                const DirectionTypes eDirOut = pkMap->GetDirectionToPlot(kPlot, kNextCoord);
                nConnectivityMask |= static_cast<uint64>((static_cast<int>(eDirOut) + 1) & 7) << 60;
                if (pEdge->m_bHasActiveRoute.get()) nConnectivityMask |= uint64(1) << 63;
            } else if (iPlot == path.size() - 1 && path.size() != 1) {
                PlotCoord kNextCoord = pkMap->GetPlotXY(path[iPlot - 1]);
                const DirectionTypes eDirOut = pkMap->GetDirectionToPlot(kPlot, kNextCoord);
                nConnectivityMask |= static_cast<uint64>((static_cast<int>(eDirOut) + 1) & 7) << 60;
                if (pEdge->m_bHasActiveRoute.get()) nConnectivityMask |= uint64(1) << 63;
            } else {
                // XP2 assumes a matching path contains at least two plots.
                PlotCoord kPrevCoord = pkMap->GetPlotXY(path[iPlot - 1]);
                PlotCoord kNextCoord = pkMap->GetPlotXY(path[iPlot + 1]);
                DirectionTypes eDirIn = pkMap->GetDirectionToPlot(kPlot, kPrevCoord);
                DirectionTypes eDirOut = pkMap->GetDirectionToPlot(kPlot, kNextCoord);
                const bool bPrevAdjacent = Map::IsAdjacentPlotCoord(
                    kPrevCoord, kPlot, iMapWidth, iMapHeight, bMapWrapX, bMapWrapY);
                const bool bNextAdjacent = Map::IsAdjacentPlotCoord(
                    kPlot, kNextCoord, iMapWidth, iMapHeight, bMapWrapX, bMapWrapY);
                const Map::Route::Manager & kRouteManager = Map::Route::Manager::Get();

                if (!bPrevAdjacent) {
                    const Map::Route::Portal::Instance * pkFromPortal = kRouteManager.GetPortalAtPlot(kPrevCoord);
                    const Map::Route::Portal::Instance * pkToPortal = kRouteManager.GetPortalAtPlot(kPlot);
                    if (pkFromPortal && pkToPortal) {
                        const Map::Area::Instance * pkArea = kRouteManager.GetSharedArea(kPrevCoord, kPlot);
                        if (pkArea) {
                            const int srcplot = kRouteManager.GetSourcePlotInArea(pkArea, pkFromPortal->GetSourcePlots());
                            const PlotCoord kTunnelCoord = pkMap->GetPlotXY(srcplot);
                            eDirIn = pkMap->GetDirectionToPlot(kPlot, kTunnelCoord);
                        }
                    }
                }

                if (!bNextAdjacent) {
                    const Map::Route::Portal::Instance * pkFromPortal = kRouteManager.GetPortalAtPlot(kPlot);
                    if (pkFromPortal && kRouteManager.GetPortalAtPlot(kNextCoord)) {
                        const Map::Area::Instance * pkArea = kRouteManager.GetSharedArea(kPlot, kNextCoord);
                        if (pkArea) {
                            const int srcplot = kRouteManager.GetSourcePlotInArea(pkArea, pkFromPortal->GetSourcePlots());
                            const PlotCoord kTunnelCoord = pkMap->GetPlotXY(srcplot);
                            eDirOut = pkMap->GetDirectionToPlot(kPlot, kTunnelCoord);
                        }
                    }
                }

                if (eDirIn != eDirOut) {
                    const uint64 nFlag = pEdge->m_bHasActiveRoute.get() ? 1u : 3u;
                    const uint nDirInOffset = static_cast<uint>(eDirIn) * 10;
                    const uint nDirOutOffset = (static_cast<uint>(eDirOut) - (eDirIn < eDirOut)) * 2;
                    // With two distinct hex directions the offset is at most 58.
                    nConnectivityMask |= nFlag << (nDirInOffset + nDirOutOffset);
                }
            }
        }
    }
    return nConnectivityMask;
}

// Linux XP2 RVA 0x2bfb180
void Graph::UpdatePaths(Vertex fromVertex, PlayerTypes fromPlayer) {
    if (fromVertex.m_eType != Vertex::VertexTypes::VERTEX_CITY || fromPlayer == PlayerTypes::NO_PLAYER) return;

    Player::CityID kOriginCityID = fromVertex.AsCityID();
    const City::Instance *const pkOriginCity = City::CManager::GetCity(kOriginCityID);
    if (!pkOriginCity) return;

    Movement & kTradeMovement = Movement::Edit();
    uint uiPathFinderCount = kTradeMovement.GetMaxPathFinders();
    using WorkEntryArray = ::Types::Vector<PathfinderCachingJob::WorkEntry, ::Types::LinearAlloc::Default<1, 0>>;
    using WorkEntryInUseArray = ::Types::Vector<std::int64_t, ::Types::LinearAlloc::Default<1, 0>>;
    using PathfinderCachingJobVector = ::Types::Vector<PathfinderCachingJob, ::Types::LinearAlloc::Default<1, 0>>;
    WorkEntryArray aWorkEntries;
    WorkEntryInUseArray aAvailableEntries;
    PathfinderCachingJob kThisThreadJob;
    kThisThreadJob.Initialize(&aWorkEntries, &aAvailableEntries);

    for (Player::Instance *const pkDestinationPlayer : Context::Globals::GetPlayerManager().GetAlive()) {
        if (pkDestinationPlayer) {
            for (const City::Instance & kDestinationCity : pkDestinationPlayer->GetCities().GetList()) {
                const Player::CityID kDestinationCityID = kDestinationCity.GetComponentID();
                if (kOriginCityID != kDestinationCityID) {
                    Edge * pkEdge = EditEdge(kOriginCityID, kDestinationCityID);
                    if (!pkEdge) {
                        pkEdge = AddEdge(kOriginCityID, kDestinationCityID);
                        if (!pkEdge) continue;
                    }
                    if (!pkEdge->m_bHasActiveRoute.get()) {
                        PathfinderCachingJob::WorkEntry kEntry;
                        kEntry.m_eOriginPlayer = fromPlayer;
                        kEntry.m_kOrigin = pkOriginCity->GetLocation();
                        kEntry.m_kDestination = kDestinationCity.GetLocation();
                        kEntry.m_pkEdge = pkEdge;
                        if (uiPathFinderCount == 1) {
                            MovementPathFinder * pkPathfinder = kTradeMovement.AcquirePathFinder();
                            if (pkPathfinder) {
                                kThisThreadJob.Execute(pkPathfinder, kEntry);
                                pkPathfinder->ReleaseLock();
                            }
                        } else {
                            aWorkEntries.push_back(kEntry);
                        }
                    }
                }
            }
        }
    }

    const uint uiWorkSize = aWorkEntries.size();
    if (!uiWorkSize) return;
    if (uiWorkSize > 1) {
        aAvailableEntries.resize(uiWorkSize, 0L);
        PathfinderCachingJobVector aJobs;
        const uint uiJobCount = std::min(uiPathFinderCount - 1, uiWorkSize - 1);
        aJobs.resize(uiJobCount);
        for (auto & kJob : aJobs) kJob.Initialize(&aWorkEntries, &aAvailableEntries);
        for (auto & kJob : aJobs) SubmitJob(kJob, "Trade Graph Update");
        RunJobs();
        kThisThreadJob.Execute(0);
        WaitForJobs();
    } else {
        MovementPathFinder * pkPathfinder = kTradeMovement.AcquirePathFinder();
        if (pkPathfinder && aAvailableEntries.size()) {
            (void)aAvailableEntries[0];
            kThisThreadJob.Execute(0);
            pkPathfinder->ReleaseLock();
        }
    }
}

// Linux XP2 RVA 0x2bfb680
void Graph::AddRouteToCity(Player::CityID fromCity, Player::CityID toCity, const Route & tradeRoute) {
    AddRoute(Vertex(fromCity), Vertex(toCity), tradeRoute);
}

// Linux XP2 RVA 0x2bfb740
bool Graph::HasRouteToCity(Player::CityID fromCity, Player::CityID toCity) const {
    return HasRoute(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfb7c0
bool Graph::HasRouteToCity(Player::CityID fromCity, Player::CityID toCity, Player::UnitID traderUnit) const {
    return HasRoute(Vertex(fromCity), Vertex(toCity), traderUnit);
}

// Linux XP2 RVA 0x2bfb890
Route * Graph::EditRoute(Player::CityID fromCity, Player::CityID toCity) {
    return EditRoute(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfb930
const Route * Graph::GetRoute(Player::CityID fromCity, Player::CityID toCity) const {
    return GetRoute(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfbaf0
void Graph::AddPathToCity(Player::CityID fromCity, Player::CityID toCity, const PlotIndexArray & pathPlots) {
    AddPath(Vertex(fromCity), Vertex(toCity), pathPlots);
}

// Linux XP2 RVA 0x2bfbbe0
const PlotIndexArray * Graph::GetPathToCity(Player::CityID fromCity, Player::CityID toCity) const {
    return GetPath(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfbc80
FAutoArchive * Graph::CreateEdge(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    Edge edge;
    edge.GetAutoArchive().load(archiveData);
    const Vertex originVertex = edge.m_kFromVertex.get();
    const Vertex destinationVertex = edge.m_kToVertex.get();
    InnerMap & innerOriginMap = m_kOriginMap[originVertex];
    InnerMap & innerDestMap = m_kDestinationMap[destinationVertex];
    innerOriginMap.Find(destinationVertex);
    innerDestMap.Find(originVertex);
    Edge * pEdge = m_kEdgeAlloc.Alloc();
    pEdge->Assign(edge);
    innerOriginMap.Set(destinationVertex, pEdge);
    innerDestMap.Set(originVertex, pEdge);
    m_kEdgeMap.Set(pEdge->GetID(), pEdge);
    (void)archiveHeader;
    return &pEdge->GetAutoArchive();
}

// Linux XP2 RVA 0x2bfc1d0
const Edge * Graph::GetEdge(Player::CityID fromCity, Player::CityID toCity) const {
    return GetEdge(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfc2d0
Edge * Graph::EditEdge(Player::CityID fromCity, Player::CityID toCity) {
    return EditEdge(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bf99c0
void Graph::Clear() {
    for (auto* edge : m_kEdgeMap) m_kEdgeAlloc.Free(edge);
    m_kEdgeMap.Clear();
    m_kOriginMap.clear();
    m_kDestinationMap.clear();
    m_iTotalEdgesCreated = 0;
}

// Linux XP2 RVA 0x2bfbdc0
bool Graph::DestroyEdge(FAutoArchiveHeader & destroyArchive) {
    return RemoveEdgeByID(Player::ComponentID(destroyArchive.GetID()).GetID());
}

// Linux XP2 RVA 0x2bfbec0
void Graph::EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase) {
    FAutoVariable<Vertex, Edge> * autoVariable = static_cast<FAutoVariable<Vertex, Edge> *>(desyncedVariableBase);
    Player::ComponentID edgeCompID(autoVariable->GetOwnerID());
    m_kOriginMap.clear();
    m_kDestinationMap.clear();
    for (auto * pEdge : m_kEdgeMap) {
        m_kOriginMap[pEdge->m_kFromVertex.get()].Set(pEdge->m_kToVertex.get(), pEdge);
        m_kDestinationMap[pEdge->m_kToVertex.get()].Set(pEdge->m_kFromVertex.get(), pEdge);
    }

    std::uint64_t globalTimestampEnable = 1;
    std::uint64_t globalDisplayAssertEnable = 1;
    char szTmp[0x117];
    const uint uiMaxBufferSize = 0x117;
    Platform::DateTime time;
    Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable);
    if (globalTimestampEnable) {
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
        const uint uiLen = Platform::vscprintf_dargs(
            "EdgeVertexesChanged couldn't find edge (%llu)\r\n", edgeCompID.GetBits());
        const uint uiTimestampLength = Platform::snprintf(
            szTmp, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", time.Year,
            time.Month, time.Day, time.Hour, time.Minute, time.Second);
        const uint uiFullLength = uiLen + uiTimestampLength;
        if (uiFullLength >= 0x118) {
            const uint uiTotalLength = uiFullLength + 1;
            const std::uint64_t bufferSize = uiTotalLength;
            char * szHeapTmp = static_cast<char *>(Platform::Malloc(
                bufferSize, C6_SRC_XP2_COMMON("Trade_Graph.cpp"),
                0x3e3, 3, 0));
            char * szHeapTmp2 = static_cast<char *>(Platform::Malloc(
                bufferSize, C6_SRC_XP2_COMMON("Trade_Graph.cpp"),
                0x3e3, 3, 0));
            Platform::memset(szHeapTmp, 0, bufferSize);
            Platform::memset(szHeapTmp2, 0, bufferSize);
            Platform::snprintf(szHeapTmp, uiFullLength,
                               "EdgeVertexesChanged couldn't find edge (%llu)\r\n", edgeCompID.GetBits());
            Platform::strncat(szHeapTmp2, szTmp, uiFullLength);
            Platform::strncat(szHeapTmp2, szHeapTmp, uiFullLength);
            Platform::LogEvent(L"net_message_debug.log", szHeapTmp2, uiFullLength);
            Platform::Free(szHeapTmp);
            Platform::Free(szHeapTmp2);
        } else {
            char szTmp2[0x100];
            Platform::snprintf(szTmp2, sizeof(szTmp2),
                               "EdgeVertexesChanged couldn't find edge (%llu)\r\n", edgeCompID.GetBits());
            Platform::strncat(szTmp, szTmp2, uiMaxBufferSize - uiTimestampLength);
            Platform::LogEvent(L"net_message_debug.log", szTmp, uiFullLength);
        }
    } else {
        const int uiLen = Platform::snprintf(
            szTmp, uiMaxBufferSize,
            "EdgeVertexesChanged couldn't find edge (%llu)\r\n", edgeCompID.GetBits());
        Platform::LogEvent(L"net_message_debug.log", szTmp, static_cast<uint>(uiLen));
    }
}

// Linux XP2 RVA 0x2bfc240
const Edge * Graph::GetEdge(Vertex fromVertex, Vertex toVertex) const {
    auto it = m_kOriginMap.find(fromVertex);
    if (it != m_kOriginMap.end()) {
        Edge* edge = nullptr;
        it->second.Find(toVertex, &edge);
        return edge;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2bfb700
void Graph::AddRoute(Vertex fromVertex, Vertex toVertex, const Route & tradeRoute) {
    auto* edge = EditEdge(fromVertex, toVertex);
    if (edge && !edge->m_vMostRecentPath.get().empty()) edge->AddNewRoute(tradeRoute);
}

// Linux XP2 RVA 0x2bfb900
Route * Graph::EditRoute(Vertex fromVertex, Vertex toVertex) {
    auto* edge = EditEdge(fromVertex, toVertex);
    return edge && edge->m_bHasActiveRoute.get() ? &edge->m_kMostRecentRoute.edit() : nullptr;
}

// Linux XP2 RVA 0x2bfb9a0
const Route * Graph::GetRoute(Vertex fromVertex, Vertex toVertex) const {
    const auto* edge = GetEdge(fromVertex, toVertex);
    return edge && edge->m_bHasActiveRoute.get() ? &edge->m_kMostRecentRoute.get() : nullptr;
}

// Linux XP2 RVA 0x2bfb7b0
bool Graph::HasRoute(Vertex fromVertex, Vertex toVertex) const {
    return GetRoute(fromVertex, toVertex) != nullptr;
}

// Linux XP2 RVA 0x2bfb850
bool Graph::HasRoute(Vertex fromVertex, Vertex toVertex, Player::UnitID traderUnit) const {
    const auto* route = GetRoute(fromVertex, toVertex);
    if (route && route->GetTraderUnit() == traderUnit) return true;
    return false;
}

// Linux XP2 RVA 0x2bfba40
int Graph::CountRouteStarts(Vertex fromVertex, Vertex toVertex) const {
    const auto* edge = GetEdge(fromVertex, toVertex);
    return edge ? edge->m_iRoutesStarted.get() : 0;
}

// Linux XP2 RVA 0x2bfbad0
int Graph::CountRouteCompletions(Vertex fromVertex, Vertex toVertex) const {
    const auto* edge = GetEdge(fromVertex, toVertex);
    return edge ? edge->m_iRoutesCompleted.get() : 0;
}

// Linux XP2 RVA 0x2bfbb70
void Graph::AddPath(Vertex fromVertex, Vertex toVertex, const PlotIndexArray & pathPlots) {
    auto* edge = EditEdge(fromVertex, toVertex);
    if (!edge) edge = AddEdge(fromVertex, toVertex);
    if (edge) edge->AddNewPath(pathPlots);
}

// Linux XP2 RVA 0x2bfbc50
const PlotIndexArray * Graph::GetPath(Vertex fromVertex, Vertex toVertex) const {
    const auto* edge = GetEdge(fromVertex, toVertex);
    if (!edge || edge->m_vMostRecentPath.get().empty()) return nullptr;
    return &edge->m_vMostRecentPath.get();
}

// Linux XP2 RVA 0x2bfc680
bool Graph::HasPath(Vertex fromVertex, Vertex toVertex) const {
    return GetPath(fromVertex, toVertex) != nullptr;
}

// Linux XP2 RVA 0x2bfa860
void Graph::IterateRoutes(const std::function<void (const Route &)> & fnCallback) const {
    for (const auto* edge : m_kEdgeMap)
        if (edge->m_bHasActiveRoute.get()) fnCallback(edge->m_kMostRecentRoute.get());
}

// Linux XP2 RVA 0x2bfa270
bool Graph::HasActiveRoute(int plotIndex) const {
    for (const auto* edge : m_kEdgeMap) {
        if (!edge->m_bHasActiveRoute.get()) continue;
        const auto& path = edge->m_vMostRecentPath.get();
        for (auto index = path.begin(); index != path.end(); ++index)
            if (*index == plotIndex) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bfac10
int Graph::CountOutgoingRoutes(Vertex fromVertex) const {
    int total(0);
    auto it = m_kOriginMap.find(fromVertex);
    if (it != m_kOriginMap.end()) {
        for (const auto* edge : it->second)
            if (edge->m_bHasActiveRoute.get()) ++total;
    }
    return total;
}

// Linux XP2 RVA 0x2bfae90
FixedPoint Graph::CountOutgoingRoutesYield(Vertex fromVertex, YieldTypes yield) const {
    FixedPoint total(0);
    auto it = m_kOriginMap.find(fromVertex);
    if (it != m_kOriginMap.end()) {
        for (const auto* edge : it->second)
            if (edge->m_bHasActiveRoute.get()) total += edge->m_kMostRecentRoute.get().GetOriginYieldAmount(yield);
    }
    return total;
}

// Linux XP2 RVA 0x2bfad40
int Graph::CountIncomingRoutes(Vertex toVertex) const {
    int total(0);
    auto it = m_kDestinationMap.find(toVertex);
    if (it != m_kDestinationMap.end()) {
        for (const auto* edge : it->second)
            if (edge->m_bHasActiveRoute.get()) ++total;
    }
    return total;
}

// Linux XP2 RVA 0x2bfb010
FixedPoint Graph::CountIncomingRoutesYield(Vertex toVertex, YieldTypes yield) const {
    FixedPoint total(0);
    auto it = m_kDestinationMap.find(toVertex);
    if (it != m_kDestinationMap.end()) {
        for (const auto* edge : it->second)
            if (edge->m_bHasActiveRoute.get()) total += edge->m_kMostRecentRoute.get().GetDestinationYieldAmount(yield);
    }
    return total;
}

// Linux XP2 RVA 0x2bfc610
void Graph::SubmitJob(Platform::Job & job, const char * pszJobName) {
    const Platform::JobListHandle jobList = m_kJobList;
    Platform::JobSet * pkJobSet = &m_kJobs;
    Platform::JobID jobID(pszJobName, 31);
    Platform::JobManager::PushJobOntoList(jobList, &job, pkJobSet, jobID);
}

// Linux XP2 RVA 0x2bfc660
void Graph::RunJobs() {
    Platform::JobManager::SpawnList(m_kJobList);
}

// Linux XP2 RVA 0x2bfc440
Edge * Graph::AddEdge(Vertex fromVertex, Vertex toVertex) {
    if (GetEdge(fromVertex, toVertex)) return nullptr;
    auto* edge = m_kEdgeAlloc.Alloc();
    edge->Initialize(++m_iTotalEdgesCreated - 1, fromVertex, toVertex);
    m_kEdgeMap.Set(edge->GetID(), edge);
    auto origin = m_kOriginMap.find(fromVertex);
    if (origin == m_kOriginMap.end()) origin = m_kOriginMap.insert(fromVertex).first;
    origin->second.Set(toVertex, edge);
    auto destination = m_kDestinationMap.find(toVertex);
    if (destination == m_kDestinationMap.end()) destination = m_kDestinationMap.insert(toVertex).first;
    destination->second.Set(fromVertex, edge);
    return edge;
}

// Linux XP2 RVA 0x2bfbe00
bool Graph::RemoveEdgeByID(int iID) {
    Edge* edge = nullptr;
    if (!m_kEdgeMap.Find(iID, &edge)) return false;
    m_kOriginMap[edge->m_kFromVertex.get()].Erase(edge->m_kToVertex.get());
    m_kDestinationMap[edge->m_kToVertex.get()].Erase(edge->m_kFromVertex.get());
    m_kEdgeMap.Erase(edge->GetID());
    m_kEdgeAlloc.Free(edge);
    return true;
}

// Linux XP2 RVA 0x2bf9ad0
void Graph::RemoveRouteByCityPair(Player::CityID fromCity, Player::CityID toCity, CityRouteInfo & removedRoute) {
    auto it = m_kOriginMap.find(Vertex(fromCity));
    if ((it != m_kOriginMap.end())) {
        Vertex destination(toCity);
        Edge* edge = nullptr;
        if (!it->second.Find(destination, &edge) || !edge->m_bHasActiveRoute.get()) return;
        if (it->first.m_eType != Vertex::VertexTypes::VERTEX_CITY ||
            destination.m_eType != Vertex::VertexTypes::VERTEX_CITY) return;
        removedRoute.m_kRoute = edge->m_kMostRecentRoute.get();
        removedRoute.m_kOriginCity = it->first.AsCityID();
        removedRoute.m_kDestinationCity = destination.AsCityID();
        edge->RemoveCurrentRoute();
    }
}

// Linux XP2 RVA 0x2bf9dc0
void Graph::RemoveRouteByUnit(Player::UnitID unit, CityRouteInfo & removedRoute) {
    for (auto* edge : m_kEdgeMap) {
        if (!edge->m_bHasActiveRoute.get() || !(edge->m_kMostRecentRoute.get().GetTraderUnit() == unit)) continue;
        const auto& from = edge->m_kFromVertex.get();
        const auto& to = edge->m_kToVertex.get();
        if (from.m_eType != Vertex::VertexTypes::VERTEX_CITY || to.m_eType != Vertex::VertexTypes::VERTEX_CITY) return;
        removedRoute.m_kRoute = edge->m_kMostRecentRoute.get();
        removedRoute.m_kOriginCity = from.AsCityID();
        removedRoute.m_kDestinationCity = to.AsCityID();
        edge->RemoveCurrentRoute();
        return;
    }
}

// Linux XP2 RVA 0x2bf9c20
void Graph::RemoveRoutesByPlayerPair(PlayerTypes fromPlayer, PlayerTypes toPlayer, CityRouteInfoArray & removedRoutes) {
    for (auto* edge : m_kEdgeMap) {
        const auto& from = edge->m_kFromVertex.get();
        const auto& to = edge->m_kToVertex.get();
        if (from.GetPlayer() != fromPlayer || to.GetPlayer() != toPlayer) continue;
        if (!edge->m_bHasActiveRoute.get() || from.m_eType != Vertex::VertexTypes::VERTEX_CITY ||
            to.m_eType != Vertex::VertexTypes::VERTEX_CITY) continue;
        CityRouteInfo removed;
        removed.m_kRoute = edge->m_kMostRecentRoute.get();
        removed.m_kOriginCity = from.AsCityID();
        removed.m_kDestinationCity = to.AsCityID();
        removedRoutes.push_back(removed);
        edge->RemoveCurrentRoute();
    }
}

// Linux XP2 RVA 0x2bf9f00
void Graph::RemoveRoutesByCity(Player::CityID city, CityRouteInfoArray & removedRoutes) {
    for (auto* edge : m_kEdgeMap) {
        if (edge->m_bHasActiveRoute.get()) {
            const auto& from = edge->m_kFromVertex.get();
            const auto& to = edge->m_kToVertex.get();
            if (from.m_eType == Vertex::VertexTypes::VERTEX_CITY &&
                to.m_eType == Vertex::VertexTypes::VERTEX_CITY &&
                (from.AsCityID() == city || to.AsCityID() == city)) {
                CityRouteInfo removed;
                removed.m_kRoute = edge->m_kMostRecentRoute.get();
                removed.m_kOriginCity = from.AsCityID();
                removed.m_kDestinationCity = to.AsCityID();
                removedRoutes.push_back(removed);
                edge->RemoveCurrentRoute();
            }
        }
    }
}

// Linux XP2 RVA 0x2bfa0c0
void Graph::RemoveRoutesByPlayer(PlayerTypes player, CityRouteInfoArray & removedRoutes) {
    for (auto* edge : m_kEdgeMap) {
        if (!edge->m_bHasActiveRoute.get()) continue;
        const auto& from = edge->m_kFromVertex.get();
        const auto& to = edge->m_kToVertex.get();
        if (from.m_eType != Vertex::VertexTypes::VERTEX_CITY ||
            to.m_eType != Vertex::VertexTypes::VERTEX_CITY) continue;
        if (from.GetPlayer() != player && to.GetPlayer() != player) continue;
        CityRouteInfo removed;
        removed.m_kRoute = edge->m_kMostRecentRoute.get();
        removed.m_kOriginCity = from.AsCityID();
        removed.m_kDestinationCity = to.AsCityID();
        removedRoutes.push_back(removed);
        edge->RemoveCurrentRoute();
    }
}

// Linux XP2 RVA 0x2bfc690
bool Graph::Validate() const {
    if (m_kEdgeMap.size() != m_kEdgeAlloc.size()) return false;
    for (auto* edge : m_kEdgeMap) {
        Edge* found = nullptr;
        m_kEdgeMap.Find(edge->GetID(), &found);
        if (found != edge) return false;
        auto origin = m_kOriginMap.find(edge->m_kFromVertex.get());
        if (!(origin != m_kOriginMap.end())) return false;
        origin->second.Find(edge->m_kToVertex.get(), &found);
        if (found != edge) return false;
        auto destination = m_kDestinationMap.find(edge->m_kToVertex.get());
        if (!(destination != m_kDestinationMap.end())) return false;
        destination->second.Find(edge->m_kFromVertex.get(), &found);
        if (found != edge) return false;
    }
    unsigned origins = 0;
    for (const auto& entry : m_kOriginMap) origins += entry.second.size();
    if (origins != m_kEdgeMap.size()) return false;
    unsigned destinations = 0;
    for (const auto& entry : m_kDestinationMap) destinations += entry.second.size();
    return destinations == m_kEdgeMap.size();
}

} // namespace GameCore::Trade

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Trade {
Graph::~Graph() = default;
}

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf9630
void PathfinderCachingJob::Execute(const uint32 threadID) {
    MovementPathFinder * pkPathfinder = Movement::Edit().AcquirePathFinder();
    if (pkPathfinder) {
        const unsigned int uiCount = m_pkWorkInUseEntries->size();
        for (std::uint64_t i = 0; i < uiCount; ++i) {
            if (Platform::CompareExchange(
                    reinterpret_cast<volatile int *>(&m_pkWorkInUseEntries->at(i)), 1, 0) == 0)
                Execute(pkPathfinder, m_pkWorkEntries->at(i));
        }
        pkPathfinder->ReleaseLock();
    }
    (void)threadID;
}

} // namespace GameCore::Trade

// Trade routes keep their graph in these tables.
template struct Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0>;
template struct Types::HashTable_Base<Types::_HashMapValueType<GameCore::Trade::Vertex, GameCore::Trade::Edge*>>;
template struct Types::HashTableView<Types::_HashMapValueType<GameCore::Trade::Vertex, GameCore::Trade::Edge*>>;
template class Types::ConstHashTableForwardIterator<Types::_HashMapValueType<GameCore::Trade::Vertex, GameCore::Trade::Edge*>>;

template struct Types::HashTable<GameCore::Trade::Edge*, 51, 0>;
template struct Types::HashTable_Base<GameCore::Trade::Edge*>;
template struct Types::HashTableView<GameCore::Trade::Edge*>;
template class Types::HashTableForwardIterator<GameCore::Trade::Edge*>;
template class Types::ConstHashTableForwardIterator<GameCore::Trade::Edge*>;

template struct Types::HashTable<unsigned char, 1, 0>;
template struct Types::HashTable_Base<unsigned char>;

// Script names are looked up in this table.
template class Types::ConstHashTableForwardIterator<unsigned char>;

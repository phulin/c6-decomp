#include "GameCore/Player/ComponentID.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FixedPointT.inl"
#include "Types/BlockAllocator.inl"
#include "Types/HashTable.inl"
#include "GameCore/Trade/Graph.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "FAutoVariableBase.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Trade/CityRouteInfo.hpp"
#include "GameCore/Trade/Edge.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Platform/Job.hpp"
#include "Serialization/IStream.hpp"
#include "VertexToIndex.hpp"

namespace GameCore::Trade {

// Linux XP2 RVA 0x2bf9940
Graph::~Graph() = default;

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

// Linux XP2 RVA 0x2bfb9d0
int Graph::CountRouteToCityStarts(Player::CityID fromCity, Player::CityID toCity) const {
    return CountRouteStarts(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfba60
int Graph::CountRouteToCityCompletions(Player::CityID fromCity, Player::CityID toCity) const {
    return CountRouteCompletions(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfbaf0
void Graph::AddPathToCity(Player::CityID fromCity, Player::CityID toCity, const PlotIndexArray & pathPlots) {
    AddPath(Vertex(fromCity), Vertex(toCity), pathPlots);
}

// Linux XP2 RVA 0x2bfbbe0
const PlotIndexArray * Graph::GetPathToCity(Player::CityID fromCity, Player::CityID toCity) const {
    return GetPath(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfc1d0
const Edge * Graph::GetEdge(Player::CityID fromCity, Player::CityID toCity) const {
    return GetEdge(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfc2d0
Edge * Graph::EditEdge(Player::CityID fromCity, Player::CityID toCity) {
    return EditEdge(Vertex(fromCity), Vertex(toCity));
}

// Linux XP2 RVA 0x2bfc3d0
Edge * Graph::AddEdge(Player::CityID fromCity, Player::CityID toCity) {
    return AddEdge(Vertex(fromCity), Vertex(toCity));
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

// Linux XP2 RVA 0x2bfc5f0
Edge * Graph::EditEdge(int iID) {
    Edge* edge = nullptr;
    m_kEdgeMap.Find(iID, &edge);
    return edge;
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

// Linux XP2 RVA 0x2bfc340
Edge * Graph::EditEdge(Vertex fromVertex, Vertex toVertex) {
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

// Linux XP2 RVA 0x2bfc670
void Graph::WaitForJobs() {
    m_kJobs.Wait(nullptr, 0);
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
    if (!(it != m_kOriginMap.end())) return;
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
        const auto& from = edge->m_kFromVertex.get();
        const auto& to = edge->m_kToVertex.get();
        if (!edge->m_bHasActiveRoute.get() || from.m_eType != Vertex::VertexTypes::VERTEX_CITY ||
            to.m_eType != Vertex::VertexTypes::VERTEX_CITY) continue;
        if (!(from.AsCityID() == city || to.AsCityID() == city)) continue;
        CityRouteInfo removed;
        removed.m_kRoute = edge->m_kMostRecentRoute.get();
        removed.m_kOriginCity = from.AsCityID();
        removed.m_kDestinationCity = to.AsCityID();
        removedRoutes.push_back(removed);
        edge->RemoveCurrentRoute();
    }
}

// Linux XP2 RVA 0x2bfa0c0
void Graph::RemoveRoutesByPlayer(PlayerTypes player, CityRouteInfoArray & removedRoutes) {
    for (auto* edge : m_kEdgeMap) {
        const auto& from = edge->m_kFromVertex.get();
        const auto& to = edge->m_kToVertex.get();
        if (!edge->m_bHasActiveRoute.get() || from.m_eType != Vertex::VertexTypes::VERTEX_CITY ||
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

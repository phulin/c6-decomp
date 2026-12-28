#pragma once
#include "GameCore/Trade/Graph.hpp"
#include "GameCore/Player/CityID.hpp"
namespace GameCore::Trade {
inline int Graph::CountRouteToCityStarts(Player::CityID fromCity, Player::CityID toCity) const {
    return CountRouteStarts(Vertex(fromCity), Vertex(toCity));
}
}
namespace GameCore::Trade {
inline int Graph::CountRouteToCityCompletions(Player::CityID fromCity, Player::CityID toCity) const {
    return CountRouteCompletions(Vertex(fromCity), Vertex(toCity));
}
}
namespace GameCore::Trade {
inline void Graph::WaitForJobs() {
    m_kJobs.Wait(nullptr, 0);
}
}
#include "GameCore/Trade/Edge.hpp"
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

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

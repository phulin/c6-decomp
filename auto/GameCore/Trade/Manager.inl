#pragma once
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Definition/Route.hpp"
namespace GameCore::Trade {
inline size_t Manager::CountTempRoutes() const {
    return m_tempRoutes.size();
}
}
namespace GameCore::Trade {
inline void Manager::IterateRoutes(const std::function<void (const Route &)> & fnCallback) const {
    m_kGraph.IterateRoutes(fnCallback);
}
}
namespace GameCore::Trade {
inline void Manager::IterateIncomingRoutes(Player::CityID city, const std::function<void (const Route &)> & fnCallback) const {
    m_kGraph.IterateIncomingRoutes(city, fnCallback);
}
}
namespace GameCore::Trade {
inline void Manager::IterateOutgoingRoutes(Player::CityID city, const std::function<void (const Route &)> & fnCallback) const {
    m_kGraph.IterateOutgoingRoutes(city, fnCallback);
}
}
namespace GameCore::Trade {
inline bool Manager::HasRouteTo(PlayerTypes firstPlayer, PlayerTypes secondPlayer) const {
    return CountOutgoingRoutesTo(firstPlayer, secondPlayer) > 0;
}
}

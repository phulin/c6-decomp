#pragma once
#include "GameCore/Quests/Logic/SendTradeRoute.hpp"
#include "GameCore/Quests/Logic/SendTradeRoute.inl"
namespace GameCore::Quests::Logic {
inline SendTradeRoute::~SendTradeRoute() {
    m_OnTradeRouteStartedHandle.Unsubscribe();
}
}

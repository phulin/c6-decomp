#pragma once
#include "GameCore/Quests/Logic/SendTradeRoute.hpp"
#include "GameCore/Quests/Logic/SendTradeRoute.inl"
namespace GameCore::Quests::Logic {
inline SendTradeRoute::~SendTradeRoute() {
    m_OnTradeRouteStartedHandle.Unsubscribe();
}
}
#include "GameCore/Quests/QuestData.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/IStream.hpp"
namespace GameCore::Quests::Logic {
inline void SendTradeRoute::StartQuest_Impl(GameCore::Quests::QuestData &, GameCore::PlayerTypes, GameCore::PlayerTypes) {}
}
namespace GameCore::Quests::Logic {
inline void SendTradeRoute::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
namespace GameCore::Quests::Logic {
inline void SendTradeRoute::WriteParameterData(::Serialization::OStream &, const GameCore::Quests::QuestData &) {}
}
namespace GameCore::Quests::Logic {
inline void SendTradeRoute::ReadParameterData(::Serialization::IStream &, GameCore::Quests::QuestData &) {}
}

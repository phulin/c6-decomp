#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_SendTradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_SendTradeRoute.parts/SendTradeRoute.inl"
namespace GameCore::Quests::Logic {
inline SendTradeRoute::~SendTradeRoute() {
    m_OnTradeRouteStartedHandle.Unsubscribe();
}
}
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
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

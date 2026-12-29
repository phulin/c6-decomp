#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
namespace GameCore::AI {
inline TradeKnowledge::TradeKnowledge()
    : m_owner(static_cast<decltype(m_owner)>(-1)) {}
}
namespace GameCore::AI {
inline void TradeKnowledge::Initialize(GameCore::PlayerTypes player) {
    m_owner = player;
}
}
namespace GameCore::AI {
inline void TradeKnowledge::IncrementTurn() {
    CalculateBestTradeRouteValue();
}
}
namespace GameCore::AI {
}
namespace GameCore::AI {
inline void TradeKnowledge::Uninitialize() {
    m_owner = static_cast<PlayerTypes>(-1);
}
}
namespace GameCore::AI {
inline void TradeKnowledge::DoTurnActivate() {
    CalculateBestTradeRouteValue();
}
}
namespace GameCore::AI {
inline void TradeKnowledge::Reset() {
    m_bestTradeCity.Clear();
}
}

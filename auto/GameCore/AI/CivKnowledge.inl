#pragma once
#include "GameCore/AI/CivKnowledge.hpp"
namespace GameCore::AI {
inline const GameCore::AI::WarKnowledge & CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes opponent) const {
    return m_warKnowledge[int(opponent)];
}
}
namespace GameCore::AI {
inline GameCore::AI::WarKnowledge & CivKnowledge::EditWarKnowledge(GameCore::PlayerTypes opponent) {
    return m_warKnowledge[int(opponent)];
}
}
namespace GameCore::AI {
inline uint CivKnowledge::NumKnownCamps() const {
    return m_barbarians.size();
}
}
namespace GameCore::AI {
inline uint CivKnowledge::NumKnownCities() const {
    return unsigned(m_knownCities.size());
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CivKnowledge::GetAverageYield(GameCore::YieldTypes yield) const {
    return m_yieldAverage[int(yield)];
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CivKnowledge::GetYieldError(GameCore::YieldTypes yield) const {
    return m_yieldError[int(yield)];
}
}
namespace GameCore::AI {
inline void CivKnowledge::IntroducePlayer(GameCore::PlayerTypes player) {
    if (player == static_cast<GameCore::PlayerTypes>(-1)) return;
    auto & army = m_playerArmies[int(player)];
    army.Initialize();
    army.Reset();
}
}
namespace GameCore::AI {
inline int CivKnowledge::GetTotalHostileArmiesOfType(GameCore::UnitTypes eUnitType) const {
    return m_totalHostileArmiesOfType[int(eUnitType)];
}
}
namespace GameCore::AI {
inline const GameCore::AI::CivKnowledge::BarbarianKnowledgeList & CivKnowledge::GetKnownBarbCamps() const {
    return m_barbarians;
}
}
namespace GameCore::AI {
inline const GameCore::AI::TradeKnowledge & CivKnowledge::GetTradeKnowledge() const {
    return m_tradeKnowledge;
}
}

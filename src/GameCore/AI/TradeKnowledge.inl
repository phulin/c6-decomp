#pragma once

#include "GameCore/AI/TradeKnowledge.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2004750
inline const GameCore::AI::CityTradeInfo & TradeKnowledge::GetBestTradeCity() const {
    return m_bestTradeCity;
}

} // namespace GameCore::AI

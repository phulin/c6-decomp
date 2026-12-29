#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2004750
inline const GameCore::AI::CityTradeInfo & TradeKnowledge::GetBestTradeCity() const {
    return m_bestTradeCity;
}

} // namespace GameCore::AI

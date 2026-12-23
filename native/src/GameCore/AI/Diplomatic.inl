#pragma once

#include "GameCore/AI/Diplomatic.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x208ea70
inline void Diplomatic::SetTradeWithHuman(bool trade) {
    this->m_tradeWithHuman = trade;
}

} // namespace GameCore::AI

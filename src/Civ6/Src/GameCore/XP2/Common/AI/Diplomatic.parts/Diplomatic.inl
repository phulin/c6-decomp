#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x208ea70
inline void Diplomatic::SetTradeWithHuman(bool trade) {
    this->m_tradeWithHuman = trade;
}

// Linux XP2 RVA 0x2112ed0
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & Diplomatic::EditDiplomaticPreferences() {
    return m_actionPreference.edit();
}

} // namespace GameCore::AI

#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"

namespace GameCore::Analysis {

// Linux XP2 RVA 0x21e3a70
inline const GameCore::Analysis::Economy & Manager::GetEconomy() const {
    return m_Economy;
}

} // namespace GameCore::Analysis

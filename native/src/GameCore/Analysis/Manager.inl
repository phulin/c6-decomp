#pragma once

#include "GameCore/Analysis/Manager.hpp"

namespace GameCore::Analysis {

// Linux XP2 RVA 0x21e3a70
inline const GameCore::Analysis::Economy & Manager::GetEconomy() const {
    return m_Economy;
}

} // namespace GameCore::Analysis

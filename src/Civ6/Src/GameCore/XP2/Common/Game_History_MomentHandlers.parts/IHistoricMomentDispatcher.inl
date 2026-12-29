#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include <utility>

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6040
// Linux XP2 RVA 0x29e5680
// Linux XP2 RVA 0x29e3e20
// Linux XP2 RVA 0x29e5ad0
// Linux XP2 RVA 0x29e66a0
// Linux XP2 RVA 0x29e6f50
// Linux XP2 RVA 0x29e76a0
// Linux XP2 RVA 0x29e6ac0
// Linux XP2 RVA 0x29eb750
// Linux XP2 RVA 0x29eb890
// Linux XP2 RVA 0x29eb980
// Linux XP2 RVA 0x29ebac0
// Linux XP2 RVA 0x29ebbe0
// Linux XP2 RVA 0x29ebd00
// Linux XP2 RVA 0x29ebe40
// Linux XP2 RVA 0x29ebf30
// Linux XP2 RVA 0x29ec020
// Linux XP2 RVA 0x29ec110
// Linux XP2 RVA 0x29ec200
// Linux XP2 RVA 0x29ec300
// Linux XP2 RVA 0x29ec3f0
// Linux XP2 RVA 0x29ec4f0
// Linux XP2 RVA 0x29ec5e0
// Linux XP2 RVA 0x29ec6e0
// Linux XP2 RVA 0x29ec7d0
// Linux XP2 RVA 0x29ec8f0
// Linux XP2 RVA 0x29ec9e0
// Linux XP2 RVA 0x29ecb00
// Linux XP2 RVA 0x29ecc50
// Linux XP2 RVA 0x29ecd50
// Linux XP2 RVA 0x29ece40
// Linux XP2 RVA 0x29ecf40
// Linux XP2 RVA 0x29ed080
// Linux XP2 RVA 0x29ed1c0
// Linux XP2 RVA 0x29ed300
// Linux XP2 RVA 0x29ed3f0
template<class Signal, class Slot>
void IHistoricMomentDispatcher::Listen(Signal& signal, Slot slot) {
    auto handle = signal.Subscribe(slot);
    m_Handles.emplace_back(std::move(handle));
}

} // namespace GameCore::Game::History

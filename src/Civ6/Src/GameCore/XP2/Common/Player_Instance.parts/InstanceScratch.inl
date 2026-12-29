#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x21e3b30
inline bool Instance::IsObserver() const {
    return m_bIsObserver;
}

// Linux XP2 RVA 0x21e3b40
inline bool Instance::IsScratch() const {
    return m_bIsScratch;
}

} // namespace GameCore::Player

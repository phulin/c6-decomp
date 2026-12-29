#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x206f8f0
inline Types::Type Instance::GetType() const {
    return m_eType;
}

// Linux XP2 RVA 0x206f920
inline uint Instance::GetSubType() const {
    return m_eSubType;
}

// Linux XP2 RVA 0x206f930
inline PlayerTypes Instance::GetFromPlayer() const {
    return m_eFromPlayer;
}

// Linux XP2 RVA 0x290e8a0
inline PlayerTypes Instance::GetToPlayer() const {
    return m_eToPlayer;
}

// Linux XP2 RVA 0x29155a0
inline uint Instance::GetFlags() const {
    return m_uiOptionFlags;
}

} // namespace GameCore::Diplomacy::Action

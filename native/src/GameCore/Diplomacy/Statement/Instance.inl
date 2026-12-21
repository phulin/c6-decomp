#pragma once

#include "GameCore/Diplomacy/Statement/Instance.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x29110a0
inline PlayerTypes Instance::GetFromPlayer() const { return m_eFromPlayer; }

// Linux XP2 RVA 0x29110b0
inline PlayerTypes Instance::GetToPlayer() const { return m_eToPlayer; }

// Linux XP2 RVA 0x2915470
inline void Instance::SetFromPlayer(PlayerTypes ePlayer) { m_eFromPlayer = ePlayer; }

// Linux XP2 RVA 0x2915480
inline void Instance::SetToPlayer(PlayerTypes ePlayer) { m_eToPlayer = ePlayer; }

// Linux XP2 RVA 0x2917d10
inline void Instance::SetInitiator(PlayerTypes ePlayer) { m_eInitiator = ePlayer; }

} // namespace GameCore::Diplomacy::Statement
